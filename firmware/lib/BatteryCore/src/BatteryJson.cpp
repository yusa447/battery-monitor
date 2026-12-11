// BatteryJson.cpp - Reading -> JSON (Görev 2 sahibi)
// Alan sözleşmesi: docs/API.md ve docs/FONKSIYON_SOZLESMESI.md.
// Yüzde hesabı burada YAPILMAZ; yalnız serileştirme.
#include "BatteryJson.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>

namespace Battery {
namespace {

class Writer {
 public:
  Writer(char* buf, size_t size) : buf_(buf), size_(size) {}

  bool ok() const { return ok_; }

  void print(const char* fmt, ...) __attribute__((format(printf, 2, 3))) {
    if (!ok_) return;
    va_list ap;
    va_start(ap, fmt);
    const int n = vsnprintf(buf_ + len_, size_ - len_, fmt, ap);
    va_end(ap);
    if (n < 0 || static_cast<size_t>(n) >= size_ - len_) {
      ok_ = false;
      return;
    }
    len_ += static_cast<size_t>(n);
  }

  void addBool(const char* key, bool v) {
    sep();
    print("\"%s\":%s", key, v ? "true" : "false");
  }
  void addNull(const char* key) {
    sep();
    print("\"%s\":null", key);
  }
  void addUint(const char* key, uint32_t v) {
    sep();
    print("\"%s\":%lu", key, static_cast<unsigned long>(v));
  }
  void addInt(const char* key, long v) {
    sep();
    print("\"%s\":%ld", key, v);
  }
  void addString(const char* key, const char* s) {
    sep();
    print("\"%s\":\"%s\"", key, s);
  }
  void addFloatOrNull(const char* key, float v, int decimals) {
    if (!isfinite(v)) {
      addNull(key);
      return;
    }
    sep();
    print("\"%s\":%.*f", key, decimals, static_cast<double>(v));
  }

 private:
  void sep() {
    if (!first_) print(",");
    first_ = false;
  }

  char* buf_;
  size_t size_;
  size_t len_ = 0;
  bool ok_ = true;
  bool first_ = true;
};

// docs/API.md sözleşmesi:
// none / not_sampled / no_battery / invalid_adc / below_range / above_range / stale
const char* mapErrorCode(const Reading& r, bool hasSample, bool stale, float unfilteredV) {
  if (!hasSample) return "not_sampled";
  if (stale) return "stale";
  if (r.presence == Presence::Absent) return "no_battery";

  switch (r.error) {
    case MeasureError::NoSample:
      return "not_sampled";
    case MeasureError::AdcFailure:
      return "invalid_adc";
    case MeasureError::OutOfRange:
      if (isfinite(unfilteredV) && unfilteredV < 2.5f) return "below_range";
      if (isfinite(unfilteredV) && unfilteredV > 4.3f) return "above_range";
      return "invalid_adc";
    case MeasureError::NoBattery:
      return "no_battery";
    case MeasureError::Stale:
      return "stale";
    case MeasureError::InvalidValue:
      return "invalid_adc";
    case MeasureError::None:
      break;
  }
  return "invalid_adc";
}

const char* chargeStateName(ChargeState s) {
  switch (s) {
    case ChargeState::Charging:
      return "charging";
    case ChargeState::Full:
      return "full";
    case ChargeState::NotCharging:
      return "not_charging";
    case ChargeState::Fault:
      return "fault";
    case ChargeState::Unknown:
      break;
  }
  return "unknown";
}

}  // namespace

bool toJson(char* out, size_t size, const Reading& r, uint32_t now,
            int32_t adcMv, float unfilteredV, int ledCount) {
  if (out == nullptr || size == 0) return false;
  out[0] = '\0';

  const bool hasSample = r.sampleId != 0;
  const uint32_t ageMs = hasSample ? static_cast<uint32_t>(now - r.sampledAt) : 0;
  const bool stale = hasSample && ageMs > kStaleMs;
  const bool usable = hasSample && !stale && r.measurementOk && isfinite(r.voltage) &&
                      r.voltage >= 2.5f && r.voltage <= 4.3f &&
                      r.error == MeasureError::None && r.presence != Presence::Absent &&
                      r.percentage >= 0 && r.percentage <= 100;

  // Örnek yok veya eskiyse durum/varlık bilgisi de bilinmiyor sayılır.
  const bool stateKnown = hasSample && !stale;
  const ChargeState state = stateKnown ? r.chargeState : ChargeState::Unknown;
  const Presence presence = stateKnown ? r.presence : Presence::Unknown;

  Writer w(out, size);
  w.print("{");
  w.addInt("schema_version", 1);
  w.addBool("estimated", true);
  w.addBool("measurement_ok", usable);

  if (usable) {
    w.addString("error", "none");
    w.addFloatOrNull("voltage", r.voltage, 3);
    w.addInt("percentage", r.percentage);
  } else {
    w.addString("error", mapErrorCode(r, hasSample, stale, unfilteredV));
    w.addNull("voltage");
    w.addNull("percentage");
  }

  w.addString("charge_state", chargeStateName(state));

  if (presence == Presence::Present) {
    w.addBool("battery_present", true);
  } else if (presence == Presence::Absent) {
    w.addBool("battery_present", false);
  } else {
    w.addNull("battery_present");
  }

  w.addUint("sample_id", r.sampleId);
  if (hasSample) {
    w.addUint("age_ms", ageMs);
  } else {
    w.addNull("age_ms");
  }

  if (adcMv >= 0) {
    w.addInt("adc_mv", adcMv);
  } else {
    w.addNull("adc_mv");
  }
  w.addFloatOrNull("unfiltered_voltage", unfilteredV, 3);
  const bool ledsEnabled = ledCount >= 0 && ledCount <= 4;
  w.addBool("leds_enabled", ledsEnabled);
  if (ledsEnabled) w.addInt("led_count", usable ? ledCount : 0);
  else w.addNull("led_count");
  w.print("}");

  if (!w.ok()) {
    out[0] = '\0';
    return false;
  }
  return true;
}

}  // namespace Battery
