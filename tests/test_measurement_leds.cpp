#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Arduino.h"
#include "config.h"
#include "measurement.h"
#include "battery_leds.h"
#include "BatteryLeds.h"
#include "BatteryJson.h"

uint32_t fakeMilliVolts[64];
unsigned fakeReadIndex=0;
int fakeMode[40], fakeOutput[40], fakeInput[40], fakeReadPins[40];
int fakeResolution=0, fakeAttenuation=0, fakeAdcPin=-1;

void setMv(uint32_t mv) { for (auto& x : fakeMilliVolts) x=mv; fakeReadIndex=0; }
void assertOutputs(int count) {
  for (int i=0;i<4;++i) assert(fakeOutput[Config::LEVEL_LED_PINS[i]] == (i<count ? HIGH : LOW));
  assert(activeLevelLedCount()==count);
}

int main() {
  memset(fakeMode,-1,sizeof(fakeMode)); memset(fakeOutput,-1,sizeof(fakeOutput));
  beginMeasurement(); beginLevelLeds();
  assert(fakeResolution==12 && fakeAdcPin==34 && fakeAttenuation==ADC_2_5db);
  assertOutputs(0);
  for (int pin:Config::LEVEL_LED_PINS) assert(fakeMode[pin]==OUTPUT);
  assert(!batteryReading().measurementOk && batteryReading().percentage==-1);

  setMv(803); sampleBattery(100); updateLevelLeds(100);
  assert(fakeReadIndex==32);
  assert(batteryReading().measurementOk);
  assert(fabsf(batteryReading().voltage-3.777074f)<0.00002f);
  assert(batteryReading().percentage==47);
  assert(batteryReading().presence==Battery::Presence::Unknown);
  assert(batteryReading().chargeState==Battery::ChargeState::Unknown);
  assertOutputs(2);
  char json[640];
  assert(Battery::toJson(json,sizeof(json),batteryReading(),100,lastAdcMilliVolts(),lastUnfilteredVoltage(),activeLevelLedCount()));
  assert(strstr(json,"\"percentage\":47") && strstr(json,"\"led_count\":2"));
  assert(strstr(json,"\"battery_present\":null"));

  setMv(78); sampleBattery(600); updateLevelLeds(600);
  assert(!batteryReading().measurementOk && batteryReading().percentage==-1); assertOutputs(0);
  assert(Battery::toJson(json,sizeof(json),batteryReading(),600,lastAdcMilliVolts(),lastUnfilteredVoltage(),0));
  assert(strstr(json,"\"voltage\":null") && strstr(json,"\"percentage\":null"));
  assert(strstr(json,"\"error\":\"invalid_adc\"") && strstr(json,"\"led_count\":0"));
  setMv(803); sampleBattery(1100); updateLevelLeds(1100); assertOutputs(2);

  // Örnek yaşı: 3000 ms sınırda geçerli, 3001 ms'de tüm GPIO'lar LOW.
  updateLevelLeds(4100); assertOutputs(2); updateLevelLeds(4101); assertOutputs(0);
  setMv(893); sampleBattery(4600); updateLevelLeds(4600); assertOutputs(4);
  assert(batteryReading().percentage==100);

  // Geçersiz ham giriş, EMA tarafından gizlenmez; üst sınır JSON kodu doğru.
  setMv(915); sampleBattery(5100); updateLevelLeds(5100); assertOutputs(0);
  assert(!batteryReading().measurementOk);
  assert(Battery::toJson(json,sizeof(json),batteryReading(),5100,lastAdcMilliVolts(),lastUnfilteredVoltage(),0));
  assert(strstr(json,"\"error\":\"above_range\""));
  setMv(1201); sampleBattery(5600); assert(batteryReading().error==Battery::MeasureError::AdcFailure);

  // ADC uç değerlerini atma: gerçek measurement.cpp 8 düşük + 16 normal + 8 yüksek okur.
  for (int i=0;i<32;++i) fakeMilliVolts[i]=i<8 ? 0 : i<24 ? 803 : 3000;
  fakeReadIndex=0; sampleBattery(6100); updateLevelLeds(6100);
  assert(lastAdcMilliVolts()==803 && batteryReading().percentage==47); assertOutputs(2);

  // LED sınırları ve uint32 millis taşması.
  auto r=batteryReading();
  for (int pct=0;pct<=100;++pct) {
    r.percentage=pct;
    assert(Battery::levelLedCount(r,6100)==(pct==0 ? 0 : (pct+24)/25));
  }
  r.percentage=50; r.sampledAt=0xfffffff0u;
  assert(Battery::levelLedCount(r,0x20u)==2);
  assert(Battery::levelLedCount(r,0x1000u)==0);
  printf("PASS: real measurement/LED GPIO/JSON, calibrated mV, %%47->2 LEDs, invalid/recovery/stale/trim/rollover.\n");
}
