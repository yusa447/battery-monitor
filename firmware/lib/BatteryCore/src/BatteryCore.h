#pragma once

#include <stdint.h>

namespace Battery {

enum class ChargeState : uint8_t {
  Unknown = 0,
  Charging,
  Full,
  NotCharging,
  Fault
};

enum class Presence : uint8_t {
  Unknown = 0,
  Present,
  Absent
};

enum class MeasureError : uint8_t {
  None = 0,
  NoSample,
  AdcFailure,
  OutOfRange,
  Stale,
  InvalidValue
};

struct Reading {
  bool measurementOk = false;
  float voltage = 0.0f;
  int percentage = 0;
  ChargeState chargeState = ChargeState::Unknown;
  Presence presence = Presence::Unknown;
  MeasureError error = MeasureError::NoSample;
  uint32_t sampleId = 0;
  uint32_t sampledAt = 0;
};

// Pilin fiziksel olarak takılı olup olmadığını kontrol eder (1.0V altı = pil yok)
bool isBatteryPresent(float voltageV);

// Ham ADC ortalamasını bölücü oranı ve kalibrasyon çarpanı ile pil gerilimine (V) çevirir
float adcToBatteryVoltage(float avgRawAdc, float vref, int adcMax, float dividerRatio, float calFactor);

// Üstel Hareketli Ortalama (EMA) filtresi uygular (ani sıçramalarda filtreyi sıfırlar)
float applyEmaFilter(float currentV, float prevFilteredV, float alpha, float jumpResetV, bool isInitialized);

// Li-ion gerilim (V) değerinden 0-100 arası tam sayı doluluk yüzdesi hesaplar
int voltageToPercentage(float voltageV);

}  // namespace Battery