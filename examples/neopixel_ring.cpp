// =====================================================================
//  Example: NeoPixel ring
//  A single coloured light walks slowly around the ring.
//
//  Wiring: ring DIN (data in) -> pin D6, 5V/VCC -> 3.3V, GND -> GND.
//
//  To try it: copy this whole file into src/main.cpp and Upload.
// =====================================================================

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

const int RING_PIN = 6;       // data pin
const int NUM_PIXELS = 12;    // change this to match your ring (12, 16, 24...)
const int BRIGHTNESS = 50;    // 0 to 255. Keep at 50 or below: brighter can
                              // draw too much power and is hard on the eyes.

Adafruit_NeoPixel ring(NUM_PIXELS, RING_PIN, NEO_GRB + NEO_KHZ800);
int position = 0;             // which pixel is lit right now

void setup() {
  ring.begin();                     // get the ring ready
  ring.setBrightness(BRIGHTNESS);   // cap the brightness
}

void loop() {
  ring.clear();                                         // all pixels off
  ring.setPixelColor(position, ring.Color(255, 80, 0)); // one warm orange pixel
  ring.show();                                          // send it to the ring

  position = (position + 1) % NUM_PIXELS;  // move on, wrap round at the end
  delay(80);                               // speed of the walk
}
