#include <assert.h>
#include <stdio.h>
#include "Arduino.h"
#include "config.h"
#include "measurement.h"

uint32_t fakeMilliVolts[64]; unsigned fakeReadIndex=0;
int fakeMode[40],fakeOutput[40],fakeInput[40],fakeReadPins[40];
int fakeResolution=0,fakeAttenuation=0,fakeAdcPin=0;

int main() {
  for(auto& x:fakeMilliVolts)x=803;
  for(auto& x:fakeInput)x=HIGH;
  fakeInput[Config::PIN_BATTERY_DETECT]=LOW;
  beginMeasurement(); sampleBattery(0);
  assert(batteryReading().presence==Battery::Presence::Present);
  assert(batteryReading().chargeState==Battery::ChargeState::Unknown);
  fakeInput[Config::PIN_CHARGING]=LOW; sampleBattery(10);
  assert(batteryReading().chargeState==Battery::ChargeState::Unknown);
  sampleBattery(1509); assert(batteryReading().chargeState==Battery::ChargeState::Unknown);
  sampleBattery(1510); assert(batteryReading().chargeState==Battery::ChargeState::Charging);
  fakeInput[Config::PIN_CHARGING]=HIGH; sampleBattery(1600);
  assert(batteryReading().chargeState==Battery::ChargeState::Unknown);
  fakeInput[Config::PIN_STANDBY]=LOW; sampleBattery(1700); sampleBattery(3200);
  assert(batteryReading().chargeState==Battery::ChargeState::Full);
  fakeInput[Config::PIN_CHARGING]=LOW; sampleBattery(3201);
  assert(batteryReading().chargeState==Battery::ChargeState::Fault);
  fakeInput[Config::PIN_BATTERY_DETECT]=HIGH; sampleBattery(3700);
  assert(!batteryReading().measurementOk);
  assert(batteryReading().presence==Battery::Presence::Absent);
  assert(batteryReading().chargeState==Battery::ChargeState::Unknown);
  assert(fakeReadPins[Config::PIN_BATTERY_DETECT]>0);
  printf("PASS: optional inputs simulated: 1500ms debounce, ambiguous=unknown, fault, real presence input.\n");
}
