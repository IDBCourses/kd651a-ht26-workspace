// =====================================================================
//  Example: Servo sweep
//  The servo arm swings slowly from 0 to 180 degrees and back.
//
//  Wiring (servo has 3 wires):
//    brown/black -> GND
//    red         -> power (ask a teacher: the board's own pins are 3.3 V,
//                   many servos want 5 V from a separate supply)
//    orange/yellow (signal) -> pin D9
//
//  To try it: copy this whole file into src/main.cpp and Upload.
// =====================================================================

#include <Arduino.h>
#include <Servo.h>

const int SERVO_PIN = 9;
Servo myServo;          // one servo motor
int angle = 0;          // where the arm is now (0 to 180 degrees)
int step = 1;           // +1 = moving one way, -1 = the other way

void setup() {
  myServo.attach(SERVO_PIN);  // tell the library which pin the servo is on
}

void loop() {
  myServo.write(angle);       // move the arm
  angle = angle + step;       // next position
  if (angle >= 180 || angle <= 0) {
    step = -step;             // reached the end: turn around
  }
  delay(15);                  // smaller number = faster sweep
}
