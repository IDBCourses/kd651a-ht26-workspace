// =====================================================================
//  Example: Piezo buzzer
//  Plays a little three-note "ritual" chime, then rests, then repeats.
//
//  Wiring: piezo + leg (often the red wire) to pin D8, the other to GND.
//
//  To try it: copy this whole file into src/main.cpp and Upload.
// =====================================================================

#include <Arduino.h>

const int PIEZO_PIN = 8;

// The notes (in Hz, how high the sound is) and how long each one lasts.
const int NOTES[] = {523, 659, 784};   // C, E, G
const int NOTE_LENGTH = 200;           // milliseconds per note

void setup() {
  pinMode(PIEZO_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    tone(PIEZO_PIN, NOTES[i]);  // start the note
    delay(NOTE_LENGTH);         // let it sound
    noTone(PIEZO_PIN);          // silence
    delay(50);                  // short gap between notes
  }
  delay(2000);  // rest for 2 seconds before playing again
}
