/*
  Light-Triggered Rainbow Sequence
  --------------------------------
  Reads a photoresistor (LDR). When ambient light drops below a
  threshold, 7 NeoPixels light up one at a time in rainbow order
  (red -> violet), hold, then clear and repeat. When it gets bright
  again, the pixels turn off.

  Wiring:
    LDR voltage divider:  5V --- LDR ---+--- 10k resistor --- GND
                                        |
                                        +--- A0
    NeoPixel strip:       DIN -> D6 (through a ~330 ohm resistor)
                          5V  -> 5V   (add a 470 uF cap across 5V/GND)
                          GND -> GND  (shared with the Arduino)

  Library: Adafruit NeoPixel (Sketch > Include Library > Manage Libraries)
*/

#include <Adafruit_NeoPixel.h>

const uint8_t  LED_PIN      = 6;
const uint16_t NUM_LEDS     = 7;
const uint8_t  LDR_PIN      = A0;

// With the divider above: brighter light = HIGHER reading.
// Open the Serial Monitor to see your readings and tune these.
const int DARK_BELOW   = 400;   // lights turn ON below this
const int BRIGHT_ABOVE = 450;   // lights turn OFF above this (hysteresis)

const uint8_t  BRIGHTNESS   = 80;    // 0-255
const uint16_t STEP_DELAY   = 150;   // ms between each pixel lighting
const uint16_t HOLD_TIME    = 600;   // ms all 7 stay lit
const uint16_t GAP_TIME     = 300;   // ms dark between cycles

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// ROYGBIV
const uint32_t RAINBOW[NUM_LEDS] = {
  0xFF0000,  // red
  0xFF4500,  // orange
  0xFFD000,  // yellow
  0x00FF00,  // green
  0x0000FF,  // blue
  0x4B0082,  // indigo
  0x9400D3   // violet
};

bool active = false;

void setup() {
  Serial.begin(115200);
  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.clear();
  strip.show();
}

// Reads the light level and updates 'active' with hysteresis
void updateLightState() {
  int light = analogRead(LDR_PIN);
  if (!active && light < DARK_BELOW)    active = true;
  if (active  && light > BRIGHT_ABOVE)  active = false;

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 500) {
    Serial.print("Light: ");
    Serial.print(light);
    Serial.println(active ? "  (rainbow ON)" : "  (off)");
    lastPrint = millis();
  }
}

// Waits while still watching the sensor; returns false if it got bright
bool wait(uint16_t ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    updateLightState();
    if (!active) return false;
    delay(5);
  }
  return true;
}

void runRainbow() {
  strip.clear();
  strip.show();

  for (uint16_t i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, RAINBOW[i]);
    strip.show();
    if (!wait(STEP_DELAY)) return;
  }

  if (!wait(HOLD_TIME)) return;

  strip.clear();
  strip.show();
  wait(GAP_TIME);
}

void loop() {
  updateLightState();

  if (active) {
    runRainbow();
  } else {
    strip.clear();
    strip.show();
    delay(20);
  }
}
