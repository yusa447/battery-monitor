// main.cpp - Ortak zamanlama ve sistem entegrasyonu (Görev 2 sahibi)
#include <Arduino.h>

#include "config.h"
#include "measurement.h"
#include "network.h"
#include "battery_leds.h"
#include "BatteryLeds.h"

namespace {
uint32_t lastSampleMs = 0;
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.printf("\n[sys] Pil Takip %s\n", Config::FIRMWARE_VERSION);
  Serial.println(F("ADC: GPIO34, 100k/27k, kalibre edilmis mV | Wi-Fi: Pil-Takip"));
  Serial.println(F("LED: GPIO18/19/23/25; her LED'e AYRI 1 kOhm seri direnc"));

  beginLevelLeds();
  beginMeasurement();

  if (!beginNetwork()) {
    Serial.println(F("[sys] HATA: Wi-Fi AP / Web sunucusu baslatilamadi!"));
  }

  // İlk ölçümü açılışta hemen al
  const uint32_t now = millis();
  sampleBattery(now);
  updateLevelLeds(now);
  lastSampleMs = now;
}

void loop() {
  const uint32_t now = millis();

  // uint32_t taşma güvenli (rollover-safe) 500 ms periyodik ölçüm
  if (static_cast<uint32_t>(now - lastSampleMs) >= Config::SAMPLE_PERIOD_MS) {
    lastSampleMs = now;
    sampleBattery(now);
    const Battery::Reading& r = batteryReading();
    Serial.printf("ADC=%ld mV ham=%.3f V filtreli=%.3f V yuzde=%d LED=%u/4 olcum=%s\n",
        static_cast<long>(lastAdcMilliVolts()), lastUnfilteredVoltage(), r.voltage,
        r.percentage, static_cast<unsigned>(Config::LEVEL_LEDS_ENABLED ? Battery::levelLedCount(r, now) : 0),
        r.measurementOk ? "gecerli" : "gecersiz");
  }

  updateLevelLeds(now);  // Ölçüm bayatlarsa eski LED seviyesi de söner.
  // HTTP isteklerini her döngüde gecikmesiz işle
  handleNetwork();
}
