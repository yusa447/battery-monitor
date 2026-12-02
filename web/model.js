// model.js - API yanıt şema ve kural doğrulayıcısı (Görev 2 sahibi)
// Yükleme sırası (defer): model.js -> ui.js -> app.js
(() => {
  "use strict";

  const VALID_CHARGE_STATES = new Set([
    "unknown",
    "charging",
    "full",
    "not_charging",
    "fault",
  ]);

  const VALID_ERRORS = new Set([
    "none",
    "not_sampled",
    "no_battery",
    "invalid_adc",
    "below_range",
    "above_range",
    "stale",
  ]);

  const MAX_AGE_MS = 3000;

  function isFiniteNumber(v) {
    return typeof v === "number" && Number.isFinite(v);
  }

  function isNonNegativeInt(v) {
    return Number.isInteger(v) && v >= 0;
  }

  /**
   * API'den gelen ham JSON nesnesini docs/API.md sözleşmesine göre doğrular.
   * Geçersizse Error fırlatır, geçerliyse normalize edilmiş nesneyi döndürür.
   */
  function validate(data) {
    if (data === null || typeof data !== "object" || Array.isArray(data)) {
      throw new Error("Geçersiz veri formatı: JSON nesnesi bekleniyor.");
    }

    if (data.schema_version !== 1) {
      throw new Error(`Desteklenmeyen şema sürümü: ${String(data.schema_version)}`);
    }

    if (data.estimated !== true) {
      throw new Error("Geçersiz veri: estimated alanı true olmalıdır.");
    }

    if (typeof data.measurement_ok !== "boolean") {
      throw new Error("Geçersiz veri: measurement_ok boolean olmalıdır.");
    }

    if (typeof data.error !== "string" || !VALID_ERRORS.has(data.error)) {
      throw new Error(`Bilinmeyen hata kodu: ${String(data.error)}`);
    }

    if (
      typeof data.charge_state !== "string" ||
      !VALID_CHARGE_STATES.has(data.charge_state)
    ) {
      throw new Error(`Geçersiz şarj durumu: ${String(data.charge_state)}`);
    }

    if (data.battery_present !== null && typeof data.battery_present !== "boolean") {
      throw new Error("Geçersiz veri: battery_present boolean veya null olmalıdır.");
    }

    if (!isNonNegativeInt(data.sample_id)) {
      throw new Error("Geçersiz veri: sample_id negatif olmayan tam sayı olmalıdır.");
    }

    if (data.age_ms !== null && !isNonNegativeInt(data.age_ms)) {
      throw new Error("Geçersiz veri: age_ms negatif olmayan tam sayı veya null olmalıdır.");
    }

    if (data.adc_mv !== null && !isFiniteNumber(data.adc_mv)) {
      throw new Error("Geçersiz veri: adc_mv sayı veya null olmalıdır.");
    }

    if (data.unfiltered_voltage !== null && !isFiniteNumber(data.unfiltered_voltage)) {
      throw new Error("Geçersiz veri: unfiltered_voltage sayı veya null olmalıdır.");
    }

    const isStale = data.age_ms !== null && data.age_ms > MAX_AGE_MS;
    const hasSample = data.sample_id > 0;

    if (data.measurement_ok) {
      if (!hasSample || isStale || data.age_ms === null) {
        throw new Error("Tutarsız veri: bayat veya örneksiz ölçüm ok olarak işaretlenmiş.");
      }
      if (data.error !== "none") {
        throw new Error("Tutarsız veri: measurement_ok=true iken error 'none' olmalıdır.");
      }
      if (!isFiniteNumber(data.voltage) || data.voltage <= 0 || data.voltage > 6.0) {
        throw new Error(`Geçersiz voltaj değeri: ${String(data.voltage)}`);
      }
      if (!Number.isInteger(data.percentage) || data.percentage < 0 || data.percentage > 100) {
        throw new Error(`Geçersiz yüzde değeri: ${String(data.percentage)}`);
      }
    } else {
      // Geçersiz ölçümde voltage ve percentage kesinlikle null olmalıdır (asla -1 veya sayı değil)
      if (data.voltage !== null || data.percentage !== null) {
        throw new Error("Tutarsız veri: geçersiz ölçümde voltage ve percentage null olmalıdır.");
      }
      if (data.error === "none") {
        throw new Error("Tutarsız veri: measurement_ok=false iken error 'none' olamaz.");
      }
    }

    return data;
  }

  window.BatteryModel = Object.freeze({
    validate,
    MAX_AGE_MS,
  });
})();
