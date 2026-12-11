#pragma once

#include <stdint.h>
#include "BatteryCore.h"

// ADC ve şarj durum pinlerini yapılandırır
void beginMeasurement();

// Periyodik örnekleme yapar, filtreler ve son Reading yapısını günceller
void sampleBattery(uint32_t now);

// Son alınan ölçüm yapısını döndürür
const Battery::Reading& batteryReading();

// Son ölçümdeki ADC pin gerilimini milivolt (mV) cinsinden döndürür (yoksa -1)
int32_t lastAdcMilliVolts();

// Son ölçümdeki filtrelenmemiş ham pil gerilimini (V) döndürür
float lastUnfilteredVoltage();