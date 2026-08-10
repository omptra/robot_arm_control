/*
  Pick and Place Robotic Arm - PCA9685 + Arduino Uno
  ----------------------------------------------------
  Base    (MG996R) - CH0
  Shoulder(MG996R) - CH2
  Elbow   (MG996R) - CH8
  Wrist Roll (SG90) - CH10
  Wrist Pitch(SG90) - CH13
  Gripper    (SG90) - CH15  (limited to 0-75 degrees ONLY)

  Library required: Adafruit PWM Servo Driver Library
  Install via: Sketch > Include Library > Manage Libraries > search "Adafruit PWM Servo Driver"
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// ---- Channel assignments ----
#define BASE_CH    0
#define SHOULDER_CH 2
#define ELBOW_CH   8
#define WRIST_ROLL_CH 10
#define WRIST_PITCH_CH 13
#define GRIPPER_CH 15

// ---- Servo pulse calibration (typical values, tune if needed) ----
#define SERVOMIN 102   // pulse length for 0 degrees (approx 1ms)
#define SERVOMAX 512   // pulse length for 180 degrees (approx 2ms)

// ---- Gripper hard limit ----
#define GRIPPER_MAX_ANGLE 75   // NEVER exceed this

// ---- Convenience: current angle tracking (for smooth moves) ----
int currentAngle[16]; // index = channel number

void setup() {
  Serial.begin(9600);
  pwm.begin();
  pwm.setPWMFreq(50); // Standard servo frequency 50Hz

  delay(10);

  // Initialize all tracked channels to a safe "home" position
  currentAngle[BASE_CH] = 90;
  currentAngle[SHOULDER_CH] = 90;
  currentAngle[ELBOW_CH] = 90;
  currentAngle[WRIST_ROLL_CH] = 90;
  currentAngle[WRIST_PITCH_CH] = 90;
  currentAngle[GRIPPER_CH] = 0; // gripper open = 0 deg

  moveHome();
  delay(1000);
}

void loop() {
  pickAndPlace();
  delay(1000); // brief pause before repeating the whole pick-place-return cycle
}

// ---------------- Core servo function ----------------
int angleToPulse(int angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// Moves a servo smoothly from its current angle to a target angle
void moveServoSmooth(uint8_t channel, int targetAngle, int stepDelay = 15) {
  // Enforce gripper safety limit no matter what is passed in
  if (channel == GRIPPER_CH) {
    targetAngle = constrain(targetAngle, 0, GRIPPER_MAX_ANGLE);
  } else {
    targetAngle = constrain(targetAngle, 0, 180);
  }

  int start = currentAngle[channel];
  int step = (targetAngle > start) ? 1 : -1;

  if (start == targetAngle) return;

  for (int a = start; a != targetAngle; a += step) {
    pwm.setPWM(channel, 0, angleToPulse(a));
    delay(stepDelay);
  }
  pwm.setPWM(channel, 0, angleToPulse(targetAngle));
  currentAngle[channel] = targetAngle;
}

// ---------------- Gripper helpers ----------------
void openGripper() {
  moveServoSmooth(GRIPPER_CH, GRIPPER_MAX_ANGLE, 10);   // fully open
}

void closeGripper() {
  moveServoSmooth(GRIPPER_CH, 0, 10); // closed
}

// ---------------- Pose helpers ----------------
void moveHome() {
  moveServoSmooth(BASE_CH, 90);
  moveServoSmooth(SHOULDER_CH, 90);
  moveServoSmooth(ELBOW_CH, 90);
  moveServoSmooth(WRIST_ROLL_CH, 90);
  moveServoSmooth(WRIST_PITCH_CH, 90);
  openGripper();
}

// ---------------- Main pick and place sequence ----------------
void pickAndPlace() {
  // 1. Start at home / neutral position
  moveHome();
  delay(500);

  // 2. Move arm to hover above the PICK location
  moveServoSmooth(BASE_CH, 45);          // rotate base toward object
  moveServoSmooth(SHOULDER_CH, 60);
  moveServoSmooth(ELBOW_CH, 100);
  moveServoSmooth(WRIST_PITCH_CH, 70);
  delay(500);

  // 3. Lower arm down to the object
  moveServoSmooth(SHOULDER_CH, 40);
  moveServoSmooth(ELBOW_CH, 130);
  delay(500);

  // 4. Close gripper to grab object
  closeGripper();
  delay(500);

  // 5. Lift arm back up
  moveServoSmooth(SHOULDER_CH, 60);
  moveServoSmooth(ELBOW_CH, 100);
  delay(500);

  // 6. Rotate base toward PLACE location
  moveServoSmooth(BASE_CH, 135);
  delay(500);

  // 7. Lower arm to place position
  moveServoSmooth(SHOULDER_CH, 40);
  moveServoSmooth(ELBOW_CH, 130);
  delay(500);

  // 8. Open gripper to release object
  openGripper();
  delay(500);

  // 9. Lift back up after dropping
  moveServoSmooth(SHOULDER_CH, 60);
  moveServoSmooth(ELBOW_CH, 100);
  delay(500);

  // ---- REVERSE LEG: go back, pick the object up again, and return home ----

  // 10. Lower back down onto the PLACE spot to re-grab the object
  moveServoSmooth(SHOULDER_CH, 40);
  moveServoSmooth(ELBOW_CH, 130);
  delay(500);

  // 11. Close gripper to pick it back up
  closeGripper();
  delay(500);

  // 12. Lift back up
  moveServoSmooth(SHOULDER_CH, 60);
  moveServoSmooth(ELBOW_CH, 100);
  delay(500);

  // 13. Rotate base back toward original PICK location
  moveServoSmooth(BASE_CH, 45);
  delay(500);

  // 14. Lower down to original spot to set it back down
  moveServoSmooth(SHOULDER_CH, 40);
  moveServoSmooth(ELBOW_CH, 130);
  delay(500);

  // 15. Open gripper to release object at original position
  openGripper();
  delay(500);

  // 16. Lift up and return to home — cycle complete
  moveServoSmooth(SHOULDER_CH, 60);
  moveServoSmooth(ELBOW_CH, 100);
  delay(500);

  moveHome();
}