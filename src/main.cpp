// =====================================================================
//  Tiny Rituals - "Tilt to colour"
//
//  Tilt the board and the small RGB light on it changes colour:
//    tilt left/right (X axis)  ->  red
//    tilt forward/back (Y axis) ->  green
//    lying flat (Z axis)        ->  blue
//  Once a second it also prints the temperature to the Serial Monitor.
// =====================================================================

#include <Arduino.h>

// ---- Pick the right sensor libraries for your board -----------------
// You don't need to change this. Choosing env:rev1 or env:rev2 in the
// PlatformIO toolbar decides which half is used.
#if defined(SENSE_REV1)
  #include <Arduino_LSM9DS1.h>        // motion sensor (Rev1)
  #include <Arduino_HTS221.h>         // temperature sensor (Rev1)
  #define TEMPERATURE_SENSOR HTS
#elif defined(SENSE_REV2)
  #include <Arduino_BMI270_BMM150.h>  // motion sensor (Rev2)
  #include <Arduino_HS300x.h>         // temperature sensor (Rev2)
  #define TEMPERATURE_SENSOR HS300x
#else
  #error "No board revision chosen. Choose env:rev1 or env:rev2 in the PlatformIO toolbar (upload env:boardcheck first if you are not sure which)."
#endif

// =====================================================================
//  THE KNOBS - safe to change! Change a number, then Upload again.
// =====================================================================
const int BRIGHTNESS = 255;           // brightest the light gets: 0 (off) to 255 (full)
const unsigned long PRINT_EVERY = 1000;  // how often to print, in milliseconds (1000 = 1 second)
// =====================================================================

unsigned long lastPrint = 0;  // the time (in ms) we last printed

// Set the onboard RGB light. Each colour goes from 0 (off) to 255 (full).
// The onboard light is "active LOW": it turns ON when its pin is LOW,
// so we flip each number with 255 - value.
void setColour(int red, int green, int blue) {
  analogWrite(LEDR, 255 - red);
  analogWrite(LEDG, 255 - green);
  analogWrite(LEDB, 255 - blue);
}

// Turn a tilt reading (in g, where 1.0 = full gravity) into a brightness.
// Tilting either way counts, so we ignore the minus sign with fabs().
int tiltToBrightness(float tilt) {
  float amount = constrain(fabs(tilt), 0.0, 1.0);  // keep it between 0 and 1
  return amount * BRIGHTNESS;
}

// If a sensor won't start, stay here forever and keep saying so.
void stopWithMessage(const char* message) {
  unsigned long lastSaid = 0;
  while (true) {
    if (millis() - lastSaid >= 2000) {  // repeat every 2 seconds
      lastSaid = millis();
      Serial.println(message);
    }
  }
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) { }  // wait up to 3 s for the Serial Monitor

  setColour(0, 0, 0);  // start with the light off

  if (!IMU.begin()) {
    stopWithMessage("Could not start the motion sensor. Is the right env chosen? Try env:boardcheck.");
  }
  if (!TEMPERATURE_SENSOR.begin()) {
    stopWithMessage("Could not start the temperature sensor. Is the right env chosen? Try env:boardcheck.");
  }
  Serial.println("Ready! Tilt the board.");
}

void loop() {
  // ---- 1. Read the tilt and set the colour ----
  if (IMU.accelerationAvailable()) {
    float x, y, z;
    IMU.readAcceleration(x, y, z);  // how much gravity pulls along each axis

    // >>> TRY THIS 3: print the tilt values. Remove the // from the next line.
    // Serial.print(x); Serial.print("  "); Serial.print(y); Serial.print("  "); Serial.println(z);

    // >>> TRY THIS 2: swap which axis drives which colour (e.g. red from y).
    int red   = tiltToBrightness(x);
    int green = tiltToBrightness(y);
    int blue  = tiltToBrightness(z);

    // >>> TRY THIS 1: only light up past a tilt threshold.
    // Hint: if (fabs(x) < 0.5) { red = 0; }

    setColour(red, green, blue);
  }

  // ---- 2. Print the temperature once every PRINT_EVERY milliseconds ----
  // millis() counts milliseconds since the board started. We don't use
  // delay() here, so the light keeps reacting while we wait.
  if (millis() - lastPrint >= PRINT_EVERY) {
    lastPrint = millis();
    Serial.print("Temperature: ");
    Serial.print(TEMPERATURE_SENSOR.readTemperature());
    Serial.println(" C");
  }

  delay(10);  // a tiny pause (10 ms) so we don't run flat out
}
