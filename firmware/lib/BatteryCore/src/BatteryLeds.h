#pragma once

#include <math.h>
#include "BatteryCore.h"

namespace Battery {

constexpr uint32_t LEVEL_LED_STALE_MS = 3000;

// Web'e giden aynı filtreli yüzdeyi kullanır; yeni bir yüzde hesabı yapmaz.
inline uint8_t levelLedCount(const Reading& r, uint32_t now) {
  if (!r.measurementOk || r.sampleId == 0 || r.error != MeasureError::None ||
      !isfinite(r.voltage) || r.presence == Presence::Absent ||
      static_cast<uint32_t>(now - r.sampledAt) > LEVEL_LED_STALE_MS ||
      r.percentage <= 0 || r.percentage > 100) return 0;
  return static_cast<uint8_t>((r.percentage + 24) / 25);
}

}  // namespace Battery
