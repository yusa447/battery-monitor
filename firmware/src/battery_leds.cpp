#include <Arduino.h>
#include "battery_leds.h"
#include "BatteryLeds.h"
#include "config.h"
#include "measurement.h"

namespace { uint8_t activeCount = 0; }

void beginLevelLeds() {
  activeCount = 0;
  if (!Config::LEVEL_LEDS_ENABLED) return;
  for (uint8_t pin : Config::LEVEL_LED_PINS) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
  }
}

void updateLevelLeds(uint32_t now) {
  const uint8_t next = Config::LEVEL_LEDS_ENABLED ? Battery::levelLedCount(batteryReading(), now) : 0;
  if (next == activeCount) return;
  activeCount = next;
  if (!Config::LEVEL_LEDS_ENABLED) return;
  for (uint8_t i = 0; i < 4; ++i) {
    digitalWrite(Config::LEVEL_LED_PINS[i], i < activeCount ? HIGH : LOW);
  }
}

uint8_t activeLevelLedCount() { return activeCount; }
