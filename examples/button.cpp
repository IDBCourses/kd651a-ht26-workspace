// =====================================================================
//  Example: Button
//  Press the button and the orange light on the board turns on.
//
//  Wiring: one leg of the button to pin D2, the other leg to GND.
//  No resistor needed: INPUT_PULLUP uses one built into the board.
//
//  To try it: copy this whole file into src/main.cpp and Upload.
// =====================================================================

#include <Arduino.h>

const int BUTTON_PIN = 2;  // the pin the button is connected to

void setup() {
  // INPUT_PULLUP: the pin reads HIGH when the button is NOT pressed,
  // and LOW when it IS pressed (the button connects it to GND).
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);  // LOW means pressed

  if (pressed) {
    digitalWrite(LED_BUILTIN, HIGH);  // light on
  } else {
    digitalWrite(LED_BUILTIN, LOW);   // light off
  }

  delay(10);  // tiny pause
}
