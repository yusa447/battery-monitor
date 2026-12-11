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
  InvalidValue,
  NoBattery
};

struct Reading {
  bool measurementOk = false;
  float voltage = 0.0f;
  int percentage = -1;
  ChargeState chargeState = ChargeState::Unknown;
  Presence presence = Presence::Unknown;
  MeasureError error = MeasureError::NoSample;
  uint32_t sampleId = 0;
  uint32_t sampledAt = 0;
};

// Yalnız gerilim eşiği yardımcısıdır; fiziksel pil varlığı kanıtı değildir.
bool isBatteryPresent(float voltageV);

// Eski ham ADC yardımcısı (gerçek ölçüm kalibre edilmiş mV kullanır).
float adcToBatteryVoltage(float avgRawAdc, float vref, int adcMax, float dividerRatio, float calFactor);

// Üstel Hareketli Ortalama (EMA) filtresi uygular (ani sıçramalarda filtreyi sıfırlar)
float applyEmaFilter(float currentV, float prevFilteredV, float alpha, float jumpResetV, bool isInitialized);

// Li-ion gerilim (V) değerinden 0-100 arası tam sayı doluluk yüzdesi hesaplar
int voltageToPercentage(float voltageV);

// Kalibre edilmiş ADC mV -> bölücü -> gain/offset ile pil voltajı.
float milliVoltsToBatteryVoltage(float adcMv, float dividerRatio, float gain, float offsetV);

}  // namespace Battery
