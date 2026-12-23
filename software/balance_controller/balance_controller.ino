/*
 * DIY Floatwheel — Standalone Balance Controller (Prototype)
 *
 * Target hardware:
 *   - MCU: ESP32 (or Arduino Nano/Uno with pin adjustments)
 *   - IMU: MPU6050 (I2C: SDA=21, SCL=22 on ESP32; A4/A5 on Uno)
 *   - Motor: 350W brushless hub motor + ESC/controller (PWM/DIR or PPM)
 *   - Footpad: Dual-zone pressure/hall sensor (active HIGH or LOW)
 *
 * Features:
 *   - Startup gyro bias calibration (keep board flat & still at boot)
 *   - Complementary filter fusing accelerometer + gyroscope for pitch angle
 *   - PID stabilization loop with integral anti-windup
 *   - Footpad occupancy safety interlock & level-start gate
 *   - Tilt-out safety cutoff (disarms if |pitch| > MAX_TILT_DEG)
 *   - Simple speed/current tiltback warning (conceptual pushback)
 *   - Serial Plotter telemetry at 20 Hz
 *
 * SAFETY: Bench-test with the wheel off the ground first!
 *         For real riding, consider migrating to VESC + ReFloat
 *         (see ../vesc_refloat_config.md).
 */

#include <Arduino.h>
#include <Wire.h>
#include <math.h>

// ------------------------- Pin Configuration (ESP32) -------------------------
constexpr int PIN_SDA            = 21;
constexpr int PIN_SCL            = 22;
constexpr int PIN_MOTOR_PWM      = 25;   // Throttle / speed PWM output (0..255)
constexpr int PIN_MOTOR_DIR      = 26;   // Direction pin (HIGH = forward)
constexpr int PIN_MOTOR_ENABLE   = 27;   // Enable / brake release pin
constexpr int PIN_FOOTPAD_LEFT   = 32;   // Left half of front footpad sensor
constexpr int PIN_FOOTPAD_RIGHT  = 33;   // Right half of front footpad sensor
constexpr int PIN_STATUS_LED     = 2;

// ------------------------- MPU6050 Registers ---------------------------------
constexpr uint8_t MPU6050_ADDR       = 0x68;
constexpr uint8_t REG_PWR_MGMT_1     = 0x6B;
constexpr uint8_t REG_CONFIG         = 0x1A;
constexpr uint8_t REG_GYRO_CONFIG    = 0x1B;
constexpr uint8_t REG_ACCEL_CONFIG   = 0x1C;
constexpr uint8_t REG_ACCEL_XOUT_H   = 0x3B;

// Full-scale factors for default +/-2g accel and +/-250 deg/s gyro
constexpr float ACCEL_LSB_PER_G      = 16384.0f;
constexpr float GYRO_LSB_PER_DPS     = 131.0f;

// ------------------------- Control & Safety Parameters -----------------------
constexpr float LOOP_HZ              = 200.0f;
constexpr float LOOP_DT              = 1.0f / LOOP_HZ;
constexpr unsigned long LOOP_US      = static_cast<unsigned long>(LOOP_DT * 1e6f);

constexpr float COMP_FILTER_ALPHA    = 0.98f;  // Weight on integrated gyro

// Initial conservative bench-test PID gains (tune gradually!)
constexpr float KP                   = 12.0f;  // Proportional (output per deg)
constexpr float KI                   = 0.8f;   // Integral (output per deg*s)
constexpr float KD                   = 0.45f;  // Derivative (output per deg/s)
constexpr float INTEGRAL_LIMIT       = 40.0f;  // Anti-windup clamp
constexpr float OUTPUT_DEADBAND      = 2.0f;   // Small deadband to avoid buzz

// Safety thresholds
constexpr float START_LEVEL_DEG      = 3.0f;   // Must be within +/-3 deg to engage
constexpr float MAX_TILT_DEG         = 35.0f;  // Hard cutoff beyond +/-35 deg
constexpr float PUSHBACK_DUTY_START  = 0.75f;  // Start nose-up warning at 75% duty
constexpr float PUSHBACK_MAX_DEG     = 4.0f;   // Max tiltback angle added
constexpr unsigned long DISARM_MS    = 500;    // Delay off footpad before disarm

// Adjust to match your IMU mounting orientation on the rails
constexpr bool INVERT_PITCH          = false;

// ------------------------- Runtime State -------------------------------------
enum class BoardState {
  CALIBRATING,
  IDLE,
  ACTIVE,
  FAULT_TILT
};

BoardState state = BoardState::CALIBRATING;

float gyroBiasY    = 0.0f;
float pitchDeg     = 0.0f;
float pitchRateDps = 0.0f;
float integralErr  = 0.0f;
float motorCmdNorm = 0.0f;  // Normalized [-1.0, +1.0]
float setpointDeg  = 0.0f;

unsigned long lastLoopUs        = 0;
unsigned long lastTelemetryMs   = 0;
unsigned long footpadReleasedMs = 0;

// ------------------------- Low-level I2C Helpers -----------------------------
void mpuWrite(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission(true);
}

bool mpuReadRaw(int16_t &ax, int16_t &ay, int16_t &az,
                int16_t &gx, int16_t &gy, int16_t &gz) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(REG_ACCEL_XOUT_H);
  if (Wire.endTransmission(false) != 0) {
    return false;
  }
  if (Wire.requestFrom(MPU6050_ADDR, static_cast<uint8_t>(14), true) != 14) {
    return false;
  }
  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // Skip temperature bytes
  gx = (Wire.read() << 8) | Wire.read();
  gy = (Wire.read() << 8) | Wire.read();
  gz = (Wire.read() << 8) | Wire.read();
  return true;
}

bool mpuInit() {
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  mpuWrite(REG_PWR_MGMT_1, 0x00); // Wake up MPU6050
  delay(50);
  mpuWrite(REG_CONFIG, 0x03);     // ~44 Hz DLPF to suppress frame vibration
  mpuWrite(REG_GYRO_CONFIG, 0x00);  // +/- 250 deg/s
  mpuWrite(REG_ACCEL_CONFIG, 0x00); // +/- 2g
  delay(20);

  int16_t ax, ay, az, gx, gy, gz;
  return mpuReadRaw(ax, ay, az, gx, gy, gz);
}

void calibrateGyro(int samples = 400) {
  long sumGy = 0;
  int valid  = 0;
  int16_t ax, ay, az, gx, gy, gz;

  for (int i = 0; i < samples; ++i) {
    if (mpuReadRaw(ax, ay, az, gx, gy, gz)) {
      sumGy += gy;
      ++valid;
    }
    delay(3);
  }
  if (valid > 0) {
    gyroBiasY = (static_cast<float>(sumGy) / valid) / GYRO_LSB_PER_DPS;
  }
}

// ------------------------- Motor Output Stage --------------------------------
void applyMotorCommand(float cmdNorm) {
  // Clamp to [-1.0, 1.0]
  cmdNorm = constrain(cmdNorm, -1.0f, 1.0f);

  const bool active = (state == BoardState::ACTIVE);
  if (!active || fabsf(cmdNorm) < 0.005f) {
    analogWrite(PIN_MOTOR_PWM, 0);
    digitalWrite(PIN_MOTOR_ENABLE, active ? HIGH : LOW);
    return;
  }

  digitalWrite(PIN_MOTOR_ENABLE, HIGH);
  digitalWrite(PIN_MOTOR_DIR, cmdNorm >= 0.0f ? HIGH : LOW);
  int pwm = static_cast<int>(fabsf(cmdNorm) * 255.0f);
  analogWrite(PIN_MOTOR_PWM, constrain(pwm, 0, 255));
}

bool footpadEngaged() {
  // Change to HIGH if your sensors are active-high instead of INPUT_PULLUP
  bool leftPressed  = (digitalRead(PIN_FOOTPAD_LEFT) == LOW);
  bool rightPressed = (digitalRead(PIN_FOOTPAD_RIGHT) == LOW);
  return leftPressed && rightPressed;
}

// ------------------------- Arduino Lifecycle ---------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(PIN_MOTOR_PWM, OUTPUT);
  pinMode(PIN_MOTOR_DIR, OUTPUT);
  pinMode(PIN_MOTOR_ENABLE, OUTPUT);
  pinMode(PIN_FOOTPAD_LEFT, INPUT_PULLUP);
  pinMode(PIN_FOOTPAD_RIGHT, INPUT_PULLUP);
  pinMode(PIN_STATUS_LED, OUTPUT);

  applyMotorCommand(0.0f);

  Serial.println("# Floatwheel DIY Balance Controller booting...");
  if (!mpuInit()) {
    Serial.println("# ERROR: MPU6050 not detected on I2C!");
    state = BoardState::FAULT_TILT;
    return;
  }

  Serial.println("# Calibrating gyro — keep board flat and still...");
  calibrateGyro();
  Serial.print("# Gyro Y bias (deg/s): ");
  Serial.println(gyroBiasY, 4);
  Serial.println("time_ms,state,pitch_deg,setpoint_deg,rate_dps,motor_pct");

  state      = BoardState::IDLE;
  lastLoopUs = micros();
}

void loop() {
  unsigned long nowUs = micros();
  if (nowUs - lastLoopUs < LOOP_US) {
    return;
  }
  float dt   = (nowUs - lastLoopUs) * 1e-6f;
  lastLoopUs = nowUs;

  int16_t ax, ay, az, gx, gy, gz;
  if (!mpuReadRaw(ax, ay, az, gx, gy, gz)) {
    state        = BoardState::FAULT_TILT;
    motorCmdNorm = 0.0f;
    applyMotorCommand(0.0f);
    return;
  }

  // Convert raw readings to physical units
  float accX = static_cast<float>(ax) / ACCEL_LSB_PER_G;
  float accZ = static_cast<float>(az) / ACCEL_LSB_PER_G;
  float accelPitch = atan2f(-accX, accZ) * (180.0f / PI);
  float gyroRate   = (static_cast<float>(gy) / GYRO_LSB_PER_DPS) - gyroBiasY;

  if (INVERT_PITCH) {
    accelPitch = -accelPitch;
    gyroRate   = -gyroRate;
  }

  // Complementary filter
  pitchRateDps = gyroRate;
  pitchDeg     = COMP_FILTER_ALPHA * (pitchDeg + pitchRateDps * dt)
               + (1.0f - COMP_FILTER_ALPHA) * accelPitch;

  // Safety & state machine
  unsigned long nowMs = millis();
  bool engaged        = footpadEngaged();

  switch (state) {
    case BoardState::IDLE:
      integralErr  = 0.0f;
      setpointDeg  = 0.0f;
      motorCmdNorm = 0.0f;
      digitalWrite(PIN_STATUS_LED, LOW);

      if (engaged && fabsf(pitchDeg) <= START_LEVEL_DEG) {
        state             = BoardState::ACTIVE;
        footpadReleasedMs = 0;
      }
      break;

    case BoardState::ACTIVE: {
      digitalWrite(PIN_STATUS_LED, HIGH);

      // Hard tilt-out safety cutoff
      if (fabsf(pitchDeg) > MAX_TILT_DEG) {
        state        = BoardState::FAULT_TILT;
        integralErr  = 0.0f;
        motorCmdNorm = 0.0f;
        break;
      }

      // Footpad release timer
      if (!engaged) {
        if (footpadReleasedMs == 0) {
          footpadReleasedMs = nowMs;
        } else if (nowMs - footpadReleasedMs > DISARM_MS) {
          state        = BoardState::IDLE;
          integralErr  = 0.0f;
          motorCmdNorm = 0.0f;
          break;
        }
      } else {
        footpadReleasedMs = 0;
      }

      // Simple pushback: gently raise nose target at high duty cycle
      float absDuty = fabsf(motorCmdNorm);
      float targetPushback = 0.0f;
      if (absDuty > PUSHBACK_DUTY_START) {
        float ratio = (absDuty - PUSHBACK_DUTY_START) / (1.0f - PUSHBACK_DUTY_START);
        float sign  = (motorCmdNorm >= 0.0f) ? -1.0f : 1.0f; // tilt back against lean
        targetPushback = sign * ratio * PUSHBACK_MAX_DEG;
      }
      setpointDeg += (targetPushback - setpointDeg) * 0.05f;

      // PID control loop (derivative-on-rate reduces setpoint kick)
      float error = pitchDeg - setpointDeg;
      integralErr = constrain(integralErr + error * dt, -INTEGRAL_LIMIT, INTEGRAL_LIMIT);

      float rawOut = (KP * error) + (KI * integralErr) + (KD * pitchRateDps);
      if (fabsf(rawOut) < OUTPUT_DEADBAND) {
        rawOut = 0.0f;
      }
      motorCmdNorm = constrain(rawOut / 100.0f, -1.0f, 1.0f);
      break;
    }

    case BoardState::FAULT_TILT:
      integralErr  = 0.0f;
      motorCmdNorm = 0.0f;
      digitalWrite(PIN_STATUS_LED, (nowMs / 150) % 2); // Blink fault indicator
      // Clear fault once board is returned near level with footpad released
      if (!engaged && fabsf(pitchDeg) < START_LEVEL_DEG) {
        state = BoardState::IDLE;
      }
      break;

    case BoardState::CALIBRATING:
    default:
      motorCmdNorm = 0.0f;
      break;
  }

  applyMotorCommand(motorCmdNorm);

  // Telemetry output at ~20 Hz for Serial Plotter
  if (nowMs - lastTelemetryMs >= 50) {
    lastTelemetryMs = nowMs;
    Serial.print(nowMs);
    Serial.print(',');
    Serial.print(static_cast<int>(state));
    Serial.print(',');
    Serial.print(pitchDeg, 2);
    Serial.print(',');
    Serial.print(setpointDeg, 2);
    Serial.print(',');
    Serial.print(pitchRateDps, 2);
    Serial.print(',');
    Serial.println(motorCmdNorm * 100.0f, 1);
  }
}
