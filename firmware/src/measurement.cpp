#include "measurement.h"

#include <Arduino.h>
#include <math.h>
#include "config.h"

namespace {

Battery::Reading currentReading{};
int32_t lastAdcMv = -1;
float lastUnfilteredV = NAN;
float filteredV = 0.0f;
bool filterInitialized = false;
uint32_t sampleCounter = 0;
Battery::ChargeState stableCharge = Battery::ChargeState::Unknown;
Battery::ChargeState pendingCharge = Battery::ChargeState::Unknown;
uint32_t pendingSince = 0;

void sortSamples(uint32_t* arr, uint8_t n) {
  for (uint8_t i = 1; i < n; ++i) {
    const uint32_t key = arr[i];
    int j = static_cast<int>(i) - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      --j;
    }
    arr[j + 1] = key;
  }
}

Battery::ChargeState readChargeState() {
  // İki arayüz de doğrulanıp etkinleştirilmeden şarj iddiası yapılmaz.
  if (Config::PIN_CHARGING < 0 || Config::PIN_STANDBY < 0) {
    return Battery::ChargeState::Unknown;
  }
  const bool chrgLow = digitalRead(Config::PIN_CHARGING) == LOW;
  const bool stdbyLow = digitalRead(Config::PIN_STANDBY) == LOW;
  if (chrgLow && stdbyLow) return Battery::ChargeState::Fault;
  if (chrgLow) return Battery::ChargeState::Charging;
  if (stdbyLow) return Battery::ChargeState::Full;
  // USB algısı yok: iki pasif sinyal şarj olmuyor/boşalıyor kanıtı değildir.
  return Battery::ChargeState::Unknown;
}

Battery::ChargeState debounceCharge(Battery::ChargeState next, uint32_t now) {
  // Çelişki ve belirsizlik anında gösterilir, eski 'charging/full' tutulmaz.
  if (next == Battery::ChargeState::Fault || next == Battery::ChargeState::Unknown) {
    stableCharge = pendingCharge = next;
    pendingSince = now;
    return stableCharge;
  }
  if (next != pendingCharge) {
    pendingCharge = next;
    pendingSince = now;
  }
  if (static_cast<uint32_t>(now - pendingSince) >= Config::CHARGE_DEBOUNCE_MS) {
    stableCharge = pendingCharge;
  }
  return stableCharge;
}

void invalidate(Battery::MeasureError error) {
  filteredV = 0.0f;
  filterInitialized = false;
  currentReading.measurementOk = false;
  currentReading.voltage = 0.0f;
  currentReading.percentage = -1;
  currentReading.error = error;
}

}  // namespace

void beginMeasurement() {
  pinMode(Config::PIN_BATTERY_ADC, INPUT);
  analogReadResolution(12);
  analogSetPinAttenuation(Config::PIN_BATTERY_ADC, ADC_2_5db);
  if (Config::PIN_CHARGING >= 0) pinMode(Config::PIN_CHARGING, INPUT_PULLUP);
  if (Config::PIN_STANDBY >= 0) pinMode(Config::PIN_STANDBY, INPUT_PULLUP);
  if (Config::PIN_BATTERY_DETECT >= 0) pinMode(Config::PIN_BATTERY_DETECT, INPUT_PULLUP);
  currentReading = Battery::Reading{};
  lastAdcMv = -1;
  lastUnfilteredV = NAN;
  filteredV = 0.0f;
  filterInitialized = false;
  sampleCounter = 0;
  stableCharge = pendingCharge = Battery::ChargeState::Unknown;
  pendingSince = 0;
}

void sampleBattery(uint32_t now) {
  uint32_t samples[Config::ADC_SAMPLES];
  for (uint8_t i = 0; i < Config::ADC_SAMPLES; ++i) {
    samples[i] = analogReadMilliVolts(Config::PIN_BATTERY_ADC);
    delayMicroseconds(150);
  }
  sortSamples(samples, Config::ADC_SAMPLES);
  const uint8_t trim = Config::ADC_SAMPLES / 4;
  uint64_t sum = 0;
  for (uint8_t i = trim; i < Config::ADC_SAMPLES - trim; ++i) sum += samples[i];
  const float adcMv = static_cast<float>(sum) / (Config::ADC_SAMPLES - 2 * trim);
  lastAdcMv = static_cast<int32_t>(lroundf(adcMv));
  lastUnfilteredV = Battery::milliVoltsToBatteryVoltage(
      adcMv, Config::DIVIDER_RATIO, Config::CAL_GAIN, Config::CAL_OFFSET_V);

  if (++sampleCounter == 0) ++sampleCounter;  // 0 yalnızca örneksiz açılışa ayrılır
  currentReading.sampleId = sampleCounter;
  currentReading.sampledAt = now;
  currentReading.chargeState = debounceCharge(readChargeState(), now);
  currentReading.presence = Battery::Presence::Unknown;
  if (Config::PIN_BATTERY_DETECT >= 0) {
    currentReading.presence = digitalRead(Config::PIN_BATTERY_DETECT) == LOW
        ? Battery::Presence::Present : Battery::Presence::Absent;
  }
  if (currentReading.presence == Battery::Presence::Absent) {
    currentReading.chargeState = Battery::ChargeState::Unknown;
    stableCharge = pendingCharge = Battery::ChargeState::Unknown;
    pendingSince = now;
    invalidate(Battery::MeasureError::NoBattery);
    return;
  }
  if (adcMv < Config::ADC_MIN_MV || adcMv > Config::ADC_MAX_MV || !isfinite(lastUnfilteredV)) {
    invalidate(Battery::MeasureError::AdcFailure);
    return;
  }
  // Geçerlilik EMA'dan ÖNCE denetlenir; filtre aralık dışı girişi gizleyemez.
  if (lastUnfilteredV < Config::VALID_MIN_V || lastUnfilteredV > Config::VALID_MAX_V) {
    invalidate(Battery::MeasureError::OutOfRange);
    return;
  }
  filteredV = Battery::applyEmaFilter(lastUnfilteredV, filteredV,
      Config::EMA_ALPHA, Config::JUMP_RESET_V, filterInitialized);
  filterInitialized = true;
  currentReading.voltage = filteredV;
  currentReading.percentage = Battery::voltageToPercentage(filteredV);
  currentReading.measurementOk = currentReading.percentage >= 0;
  currentReading.error = currentReading.measurementOk
      ? Battery::MeasureError::None : Battery::MeasureError::InvalidValue;
}

const Battery::Reading& batteryReading() { return currentReading; }
int32_t lastAdcMilliVolts() { return lastAdcMv; }
float lastUnfilteredVoltage() { return lastUnfilteredV; }
