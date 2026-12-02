// main.cpp - Ortak zamanlama ve sistem entegrasyonu (Görev 2 sahibi)
#include <Arduino.h>

#include "config.h"
#include "measurement.h"
#include "network.h"

namespace {
uint32_t lastSampleMs = 0;
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(F("\n[sys] Pil Takip sistemi baslatiliyor..."));

  beginMeasurement();

  if (!beginNetwork()) {
    Serial.println(F("[sys] HATA: Wi-Fi AP / Web sunucusu baslatilamadi!"));
  }

  // İlk ölçümü açılışta hemen al
  const uint32_t now = millis();
  sampleBattery(now);
  lastSampleMs = now;
}

void loop() {
  const uint32_t now = millis();

  // uint32_t taşma güvenli (rollover-safe) 500 ms periyodik ölçüm
  if (static_cast<uint32_t>(now - lastSampleMs) >= Config::SAMPLE_PERIOD_MS) {
    lastSampleMs = now;
    sampleBattery(now);
  }

  // HTTP isteklerini her döngüde gecikmesiz işle
  handleNetwork();
}
