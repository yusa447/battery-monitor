// BatteryJson.h - Reading -> JSON (Görev 2 sahibi)
#pragma once

#include <stddef.h>
#include <stdint.h>

#include "BatteryCore.h"

namespace Battery {

// Bundan eski örnek geçersizdir (docs/API.md: 3 sn).
constexpr uint32_t kStaleMs = 3000;

// Reading ve teşhis değerlerini buffer'a NUL'lu JSON olarak yazar.
//   out           : Hedef karakter dizisi
//   size          : Buffer boyutu
//   reading       : Son ölçüm yapısı
//   now           : millis(); age_ms = now - sampledAt (uint32 farkı)
//   adcMv         : -1 ise null
//   unfilteredV   : NaN/Inf ise null
// Başarıda true. Buffer yetmezse false (out[0] = '\0').
// Geçersiz/eski/örneksiz durumda voltage ve percentage ikisi de null olur.
bool toJson(char* out, size_t size, const Reading& reading, uint32_t now,
            int32_t adcMv, float unfilteredV, int ledCount = -1);

}  // namespace Battery
