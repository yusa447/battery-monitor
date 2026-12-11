#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "../firmware/lib/BatteryCore/src/BatteryCore.h"

using namespace Battery;

int main() {
  // 1. Gerilim eşiği yardımcısı (fiziksel varlık iddiası değildir)
  assert(!isBatteryPresent(0.0f));
  assert(!isBatteryPresent(0.45f));
  assert(isBatteryPresent(3.70f));

  // 2. ADC -> Gerilim dönüşüm testi (127/27 bölücü oranı)
  const float ratio = 127.0f / 27.0f;
  const float v = adcToBatteryVoltage(1000.0f, 3.30f, 4095, ratio, 1.0f);
  assert(fabsf(v - 3.7907f) < 0.01f);

  // 3. EMA filtresi ve sıçrama sıfırlama testi
  const float f1 = applyEmaFilter(3.80f, 0.0f, 0.25f, 0.30f, false);
  assert(fabsf(f1 - 3.80f) < 0.001f);
  const float f2 = applyEmaFilter(3.84f, f1, 0.25f, 0.30f, true);
  assert(fabsf(f2 - 3.81f) < 0.001f);
  const float fJump = applyEmaFilter(4.20f, f2, 0.25f, 0.30f, true);
  assert(fabsf(fJump - 4.20f) < 0.001f);

  // 4. Li-ion yüzde hesabı testleri
  assert(voltageToPercentage(0.0f) == -1);
  assert(voltageToPercentage(NAN) == -1);
  assert(voltageToPercentage(INFINITY) == -1);
  assert(voltageToPercentage(4.5f) == -1);
  assert(voltageToPercentage(3.00f) == 0);
  assert(voltageToPercentage(3.75f) == 43);
  assert(voltageToPercentage(3.78f) == 47);
  assert(voltageToPercentage(3.80f) == 50);
  assert(voltageToPercentage(4.20f) == 100);

  assert(fabsf(milliVoltsToBatteryVoltage(808.0f, ratio, 1, 0) - 3.800593f) < 0.00001f);
  assert(fabsf(milliVoltsToBatteryVoltage(808.0f, ratio, 1.02f, -0.01f) - 3.866605f) < 0.00002f);
  assert(isnan(milliVoltsToBatteryVoltage(NAN, ratio, 1, 0)));

  printf("Tum BatteryCore birim testleri basariyla gecti.\n");
  return 0;
}
