#include "BatteryCore.h"

#include <math.h>

namespace Battery {

bool isBatteryPresent(float voltageV) {
  if (!isfinite(voltageV)) return false;
  // Sadece voltaj eşiği; şarj modülü bağlıyken pil varlığı çıkarsanamaz.
  return voltageV >= 1.00f;
}

float adcToBatteryVoltage(float avgRawAdc, float vref, int adcMax, float dividerRatio, float calFactor) {
  if (!isfinite(avgRawAdc) || avgRawAdc <= 0.0f || adcMax <= 0) {
    return 0.0f;
  }
  const float pinVoltage = (avgRawAdc / static_cast<float>(adcMax)) * vref;
  return pinVoltage * dividerRatio * calFactor;
}

float applyEmaFilter(float currentV, float prevFilteredV, float alpha, float jumpResetV, bool isInitialized) {
  if (!isInitialized || !isfinite(prevFilteredV)) {
    return currentV;
  }
  if (fabsf(currentV - prevFilteredV) >= jumpResetV) {
    return currentV;
  }
  return (alpha * currentV) + ((1.0f - alpha) * prevFilteredV);
}

int voltageToPercentage(float voltageV) {
  if (!isfinite(voltageV) || voltageV < 2.5f || voltageV > 4.3f) return -1;
  if (voltageV >= 4.20f) return 100;
  if (voltageV <= 3.00f) return 0;

  // 1S Li-ion (3.0V - 4.2V) deşarj eğrisi kırılım noktaları
  constexpr int kNumPoints = 10;
  constexpr float kVoltages[kNumPoints] = {
    3.00f, 3.30f, 3.50f, 3.60f, 3.70f, 3.80f, 3.90f, 4.00f, 4.10f, 4.20f
  };
  constexpr float kPercentages[kNumPoints] = {
    0.0f,  5.0f,  10.0f, 20.0f, 35.0f, 50.0f, 65.0f, 80.0f, 90.0f, 100.0f
  };

  for (int i = 0; i < kNumPoints - 1; ++i) {
    if (voltageV >= kVoltages[i] && voltageV <= kVoltages[i + 1]) {
      const float t = (voltageV - kVoltages[i]) / (kVoltages[i + 1] - kVoltages[i]);
      const float pct = kPercentages[i] + t * (kPercentages[i + 1] - kPercentages[i]);
      return static_cast<int>(floorf(pct + 0.5001f));
    }
  }
  return 0;
}

float milliVoltsToBatteryVoltage(float adcMv, float dividerRatio, float gain, float offsetV) {
  if (!isfinite(adcMv) || adcMv < 0.0f || !isfinite(dividerRatio) || dividerRatio <= 0.0f ||
      !isfinite(gain) || gain <= 0.0f || !isfinite(offsetV)) return NAN;
  return adcMv * 0.001f * dividerRatio * gain + offsetV;
}

}  // namespace Battery
