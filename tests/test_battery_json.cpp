// tests/test_battery_json.cpp - BatteryJson otomatik birim testleri (Görev 2)
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../firmware/lib/BatteryCore/src/BatteryCore.h"
#include "../firmware/lib/BatteryCore/src/BatteryJson.h"

using namespace Battery;

void test_initial_not_sampled() {
  char buf[512];
  Reading r;  // Varsayılan sampleId = 0
  assert(toJson(buf, sizeof(buf), r, 1000, -1, NAN));
  assert(strstr(buf, "\"measurement_ok\":false") != nullptr);
  assert(strstr(buf, "\"error\":\"not_sampled\"") != nullptr);
  assert(strstr(buf, "\"voltage\":null") != nullptr);
  assert(strstr(buf, "\"percentage\":null") != nullptr);
  assert(strstr(buf, "\"age_ms\":null") != nullptr);
}

void test_valid_reading() {
  char buf[512];
  Reading r;
  r.measurementOk = true;
  r.voltage = 3.852f;
  r.percentage = 68;
  r.chargeState = ChargeState::Charging;
  r.presence = Presence::Present;
  r.error = MeasureError::None;
  r.sampleId = 14;
  r.sampledAt = 5000;

  assert(toJson(buf, sizeof(buf), r, 5450, 812, 3.860f));
  assert(strstr(buf, "\"schema_version\":1") != nullptr);
  assert(strstr(buf, "\"estimated\":true") != nullptr);
  assert(strstr(buf, "\"measurement_ok\":true") != nullptr);
  assert(strstr(buf, "\"error\":\"none\"") != nullptr);
  assert(strstr(buf, "\"voltage\":3.852") != nullptr);
  assert(strstr(buf, "\"percentage\":68") != nullptr);
  assert(strstr(buf, "\"charge_state\":\"charging\"") != nullptr);
  assert(strstr(buf, "\"battery_present\":true") != nullptr);
  assert(strstr(buf, "\"sample_id\":14") != nullptr);
  assert(strstr(buf, "\"age_ms\":450") != nullptr);
  assert(strstr(buf, "\"adc_mv\":812") != nullptr);
}

void test_stale_reading_over_3000ms() {
  char buf[512];
  Reading r;
  r.measurementOk = true;
  r.voltage = 4.10f;
  r.percentage = 92;
  r.chargeState = ChargeState::Full;
  r.presence = Presence::Present;
  r.sampleId = 20;
  r.sampledAt = 1000;

  // 4200 - 1000 = 3200 ms > 3000 ms (bayat veri)
  assert(toJson(buf, sizeof(buf), r, 4200, 865, 4.10f));
  assert(strstr(buf, "\"measurement_ok\":false") != nullptr);
  assert(strstr(buf, "\"error\":\"stale\"") != nullptr);
  assert(strstr(buf, "\"voltage\":null") != nullptr);
  assert(strstr(buf, "\"percentage\":null") != nullptr);
  assert(strstr(buf, "\"charge_state\":\"unknown\"") != nullptr);
  assert(strstr(buf, "\"battery_present\":null") != nullptr);
}

void test_nan_and_buffer_overflow() {
  char buf[512];
  Reading r;
  r.measurementOk = true;
  r.voltage = NAN;
  r.percentage = 50;
  r.sampleId = 5;
  r.sampledAt = 200;

  assert(toJson(buf, sizeof(buf), r, 300, -1, INFINITY));
  assert(strstr(buf, "NaN") == nullptr);
  assert(strstr(buf, "Inf") == nullptr);
  assert(strstr(buf, "\"measurement_ok\":false") != nullptr);

  // Küçük buffer koruması
  char tiny[16];
  assert(!toJson(tiny, sizeof(tiny), r, 300, 500, 3.7f));
  assert(tiny[0] == '\0');
}

int main() {
  test_initial_not_sampled();
  test_valid_reading();
  test_stale_reading_over_3000ms();
  test_nan_and_buffer_overflow();
  printf("Tum C++ BatteryJson testleri basariyla gecti.\n");
  return 0;
}
