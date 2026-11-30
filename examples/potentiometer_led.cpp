// =====================================================================
//  Example: Potentiometer -> LED brightness
//  Turn the knob to make an LED brighter or dimmer.
//
//  Wiring:
//    Potentiometer: outer legs to 3.3V and GND, middle leg to A0.
//    LED: long leg -> 220 ohm resistor -> pin D9. Short leg to GND.
//
//  To try it: copy this whole file into src/main.cpp and Upload.
// =====================================================================

#include <Arduino.h>

const int KNOB_PIN = A0;  // middle leg of the potentiometer
const int LED_PIN = 9;    // the LED (through its resistor)

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int knob = analogRead(KNOB_PIN);               // 0 to 1023
  int brightness = map(knob, 0, 1023, 0, 255);   // squeeze into 0 to 255
  analogWrite(LED_PIN, brightness);              // set the LED brightness

  Serial.println(brightness);  // watch the number in the Serial Monitor
  delay(20);                   // tiny pause
}
