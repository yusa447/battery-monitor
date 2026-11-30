#include "measurement.h"

#include <Arduino.h>
#include <math.h>
#include "config.h"

namespace {

constexpr float kAdcVref = 3.30f;
constexpr int kAdcMaxValue = 4095;

Battery::Reading currentReading{};
int32_t lastAdcMv = -1;
float lastUnfilteredV = NAN;
float filteredV = 0.0f;
bool filterInitialized = false;
uint32_t sampleCounter = 0;

void sortSamples(uint16_t* arr, uint8_t n) {
  for (uint8_t i = 1; i < n; ++i) {
    const uint16_t key = arr[i];
    int j = static_cast<int>(i) - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      --j;
    }
    arr[j + 1] = key;
  }
}

Battery::ChargeState readChargeState() {
  // TP4056 pinleri tanımlı değilse (-1) bilinmiyor döndür
  if (Config::PIN_CHARGING < 0 && Config::PIN_STANDBY < 0) {
    return Battery::ChargeState::Unknown;
  }

  const bool chrgLow = (Config::PIN_CHARGING >= 0) && (digitalRead(Config::PIN_CHARGING) == LOW);
  const bool stdbyLow = (Config::PIN_STANDBY >= 0) && (digitalRead(Config::PIN_STANDBY) == LOW);

  if (chrgLow && !stdbyLow) return Battery::ChargeState::Charging;
  if (stdbyLow && !chrgLow) return Battery::ChargeState::Full;
  if (!chrgLow && !stdbyLow) return Battery::ChargeState::NotCharging;
  return Battery::ChargeState::Fault;
}

}  // namespace

void beginMeasurement() {
  analogReadResolution(12);
  analogSetPinAttenuation(Config::PIN_BATTERY_ADC, ADC_11db);

  if (Config::PIN_CHARGING >= 0) {
    pinMode(Config::PIN_CHARGING, INPUT_PULLUP);
  }
  if (Config::PIN_STANDBY >= 0) {
    pinMode(Config::PIN_STANDBY, INPUT_PULLUP);
  }
  if (Config::PIN_BATTERY_DETECT >= 0) {
    pinMode(Config::PIN_BATTERY_DETECT, INPUT_PULLUP);
  }

  currentReading = Battery::Reading{};
  lastAdcMv = -1;
  lastUnfilteredV = NAN;
  filteredV = 0.0f;
  filterInitialized = false;
  sampleCounter = 0;
}

void sampleBattery(uint32_t now) {
  constexpr uint8_t kMaxSamples = 64;
  const uint8_t count = (Config::ADC_SAMPLES > kMaxSamples) ? kMaxSamples : Config::ADC_SAMPLES;
  uint16_t samples[kMaxSamples];

  for (uint8_t i = 0; i < count; ++i) {
    samples[i] = static_cast<uint16_t>(analogRead(Config::PIN_BATTERY_ADC));
    delayMicroseconds(150);
  }

  // Uç değerleri (en düşük/en yüksek %25) atıp ortadaki örneklerin ortalamasını al
  sortSamples(samples, count);
  const uint8_t trim = count / 4;
  uint32_t sum = 0;
  uint8_t validCount = 0;
  for (uint8_t i = trim; i < count - trim; ++i) {
    sum += samples[i];
    ++validCount;
  }

  const float avgRaw = (validCount > 0) ? (static_cast<float>(sum) / static_cast<float>(validCount)) : 0.0f;
  const float pinV = (avgRaw / static_cast<float>(kAdcMaxValue)) * kAdcVref;
  lastAdcMv = static_cast<int32_t>(lroundf(pinV * 1000.0f));

  const float rawBatV = Battery::adcToBatteryVoltage(
      avgRaw, kAdcVref, kAdcMaxValue, Config::DIVIDER_RATIO, Config::CAL_GAIN) + Config::CAL_OFFSET_V;
  lastUnfilteredV = rawBatV;

  ++sampleCounter;
  currentReading.sampleId = sampleCounter;
  currentReading.sampledAt = now;
  currentReading.chargeState = readChargeState();

  // 1. Pil takılı değil kontrolü (27k alt direnç pini 0V'a çeker)
  if (!Battery::isBatteryPresent(rawBatV)) {
    filteredV = 0.0f;
    filterInitialized = false;
    currentReading.measurementOk = false;
    currentReading.voltage = 0.0f;
    currentReading.percentage = 0;
    currentReading.presence = Battery::Presence::Absent;
    currentReading.error = Battery::MeasureError::NoSample;
    Serial.println(F("[UYARI] Olcum yapilacak bir pil mevcut degildir."));
    return;
  }

  // 2. EMA filtresi uygula
  filteredV = Battery::applyEmaFilter(
      rawBatV, filteredV, Config::EMA_ALPHA, Config::JUMP_RESET_V, filterInitialized);
  filterInitialized = true;

  currentReading.presence = Battery::Presence::Present;
  currentReading.voltage = filteredV;

  // 3. Geçerli gerilim aralığı kontrolü
  if (filteredV < Config::VALID_MIN_V || filteredV > Config::VALID_MAX_V) {
    currentReading.measurementOk = false;
    currentReading.percentage = 0;
    currentReading.error = Battery::MeasureError::OutOfRange;
    return;
  }

  currentReading.measurementOk = true;
  currentReading.percentage = Battery::voltageToPercentage(filteredV);
  currentReading.error = Battery::MeasureError::None;
}

const Battery::Reading& batteryReading() {
  return currentReading;
}

int32_t lastAdcMilliVolts() {
  return lastAdcMv;
}

float lastUnfilteredVoltage() {
  return lastUnfilteredV;
}