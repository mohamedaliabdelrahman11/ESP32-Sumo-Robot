#include <PS4Controller.h>

// BTS7960 motor driver pins
#define LEFT_RPWM 25
#define LEFT_LPWM 26
#define RIGHT_RPWM 27
#define RIGHT_LPWM 14

// PWM settings
#define PWM_FREQ 20000
#define PWM_RES 8

#define CH_LEFT_R 0
#define CH_LEFT_L 1
#define CH_RIGHT_R 2
#define CH_RIGHT_L 3

int speedPercent = 50;

const int DEAD_ZONE = 15;

bool previousR1 = false;
bool previousR2 = false;

// Control one motor side
void setMotor(int chR, int chL, int speedValue) {
  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {
    ledcWrite(chR, speedValue);
    ledcWrite(chL, 0);
  }
  else if (speedValue < 0) {
    ledcWrite(chR, 0);
    ledcWrite(chL, -speedValue);
  }
  else {
    ledcWrite(chR, 0);
    ledcWrite(chL, 0);
  }
}

// Stop all motors
void stopRobot() {
  setMotor(CH_LEFT_R, CH_LEFT_L, 0);
  setMotor(CH_RIGHT_R, CH_RIGHT_L, 0);
}

void setup() {
  Serial.begin(115200);

  // Configure PWM channels
  ledcSetup(CH_LEFT_R, PWM_FREQ, PWM_RES);
  ledcSetup(CH_LEFT_L, PWM_FREQ, PWM_RES);
  ledcSetup(CH_RIGHT_R, PWM_FREQ, PWM_RES);
  ledcSetup(CH_RIGHT_L, PWM_FREQ, PWM_RES);

  ledcAttachPin(LEFT_RPWM, CH_LEFT_R);
  ledcAttachPin(LEFT_LPWM, CH_LEFT_L);
  ledcAttachPin(RIGHT_RPWM, CH_RIGHT_R);
  ledcAttachPin(RIGHT_LPWM, CH_RIGHT_L);

  stopRobot();

  // Start PS4 Bluetooth
  PS4.begin("B0:CB:D8:E9:7A:A2");

  Serial.println("SUMO ROBOT READY");
}

void loop() {

  // Check controller connection
  if (!PS4.isConnected()) {
    stopRobot();
    previousR1 = false;
    previousR2 = false;
    return;
  }

  bool r1Now = PS4.R1();
  bool r2Now = PS4.R2();

  // Increase speed by 25% per press
  if (r1Now && !previousR1) {
    speedPercent = min(speedPercent + 25, 100);
  }

  // Decrease speed by 25% per press
  if (r2Now && !previousR2) {
    speedPercent = max(speedPercent - 25, 50);
  }

  previousR1 = r1Now;
  previousR2 = r2Now;

  // Emergency stop
  if (PS4.L1()) {
    stopRobot();
    return;
  }

  // Read left analog stick
  int rawX = PS4.LStickX();
  int rawY = PS4.LStickY();

  int x = rawX;
  int y = rawY;

  if (abs(x) < DEAD_ZONE) x = 0;
  if (abs(y) < DEAD_ZONE) y = 0;

  // Calculate motor directions
  int leftValue = y + x;
  int rightValue = y - x;

  int maxValue = max(abs(leftValue), abs(rightValue));

  if (maxValue > 127) {
    leftValue = leftValue * 127 / maxValue;
    rightValue = rightValue * 127 / maxValue;
  }

  // Apply selected speed
  int maxPWM = speedPercent * 255 / 100;

  int leftMotor = leftValue * maxPWM / 127;
  int rightMotor = rightValue * maxPWM / 127;

  setMotor(CH_LEFT_R, CH_LEFT_L, leftMotor);
  setMotor(CH_RIGHT_R, CH_RIGHT_L, rightMotor);

  // Print controller values
  static unsigned long lastPrintTime = 0;

  if (millis() - lastPrintTime >= 300) {
    lastPrintTime = millis();

    Serial.print("Speed: ");
    Serial.print(speedPercent);
    Serial.print("% | Raw X: ");
    Serial.print(rawX);
    Serial.print(" | Raw Y: ");
    Serial.print(rawY);
    Serial.print(" | Left: ");
    Serial.print(leftMotor);
    Serial.print(" | Right: ");
    Serial.println(rightMotor);
  }
}
