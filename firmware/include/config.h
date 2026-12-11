#pragma once

#include <stdint.h>

namespace Config {

constexpr char FIRMWARE_VERSION[] = "1.2.0-entegre-led";

// --- GPIO (-1 = kullanılmıyor, okunmaz) ---
constexpr int8_t PIN_BATTERY_ADC = 34;     // ADC1 (Wi-Fi açıkken de çalışır)
constexpr int8_t PIN_CHARGING = -1;        // TP4056 CHRG: EE onayına kadar -1
constexpr int8_t PIN_STANDBY = -1;         // TP4056 STDBY: EE onayına kadar -1
constexpr int8_t PIN_BATTERY_DETECT = -1;  // Ayrı pil algısı yoksa -1

// --- Gerilim bölücü: Vpil = Vadc * (R_TOP + R_BOTTOM) / R_BOTTOM ---
constexpr float DIVIDER_R_TOP_OHM = 100000.0f;
constexpr float DIVIDER_R_BOTTOM_OHM = 27000.0f;
constexpr float DIVIDER_RATIO =
    (DIVIDER_R_TOP_OHM + DIVIDER_R_BOTTOM_OHM) / DIVIDER_R_BOTTOM_OHM;  // 127/27

// --- Kalibrasyon: Vcal = Vbolucu * CAL_GAIN + CAL_OFFSET_V ---
constexpr float CAL_GAIN = 1.0f;
constexpr float CAL_OFFSET_V = 0.0f;

// --- Ölçüm ---
constexpr uint8_t ADC_SAMPLES = 32;  // uç değerler atılıp ortalama alınır
constexpr uint32_t SAMPLE_PERIOD_MS = 500;

// --- Filtre ve geçerlilik ---
constexpr float EMA_ALPHA = 0.25f;     // 0 < alpha <= 1
constexpr float JUMP_RESET_V = 0.30f;  // bu farktan büyük sıçramada filtre sıfırlanır
constexpr float VALID_MIN_V = 2.5f;    // Yazılım teşhis aralığı, pil koruması değildir
constexpr float VALID_MAX_V = 4.3f;
constexpr float ADC_MIN_MV = 100.0f;
constexpr float ADC_MAX_MV = 1200.0f;

// --- Şarj durumu kararlılığı ---
constexpr uint32_t CHARGE_DEBOUNCE_MS = 1500;

// Her LED için AYRI 1 kOhm seri direnç. LED -> GND; aktif HIGH.
constexpr bool LEVEL_LEDS_ENABLED = true;
constexpr uint8_t LEVEL_LED_PINS[4] = {18, 19, 23, 25};

static_assert(ADC_SAMPLES >= 4 && ADC_SAMPLES <= 64, "ADC_SAMPLES: 4..64");
static_assert(EMA_ALPHA > 0.0f && EMA_ALPHA <= 1.0f, "EMA_ALPHA: (0,1]");
static_assert(DIVIDER_R_BOTTOM_OHM > 0.0f, "Alt direnc pozitif olmali");

}  // namespace Config
