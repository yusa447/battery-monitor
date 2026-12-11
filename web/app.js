// app.js - Veri çekme, zaman aşımı, bayat veri denetimi ve döngü yönetimi (Görev 2 sahibi)
// Yükleme sırası (defer): model.js -> ui.js -> app.js
(() => {
  "use strict";

  const API_URL = "/api/battery";
  const POLL_INTERVAL_MS = 1000;
  const FETCH_TIMEOUT_MS = 3000;
  const STUCK_SAMPLE_TIMEOUT_MS = 4000;

  let inFlight = false;
  let pollTimerId = null;

  let lastSampleId = null;
  let lastSampleAdvanceAt = 0;

  function scheduleNext() {
    if (pollTimerId !== null) {
      clearTimeout(pollTimerId);
    }
    pollTimerId = window.setTimeout(pollBattery, POLL_INTERVAL_MS);
  }

  function resetSampleTracker() {
    lastSampleId = null;
    lastSampleAdvanceAt = 0;
  }

  async function pollBattery() {
    if (inFlight) {
      return;
    }

    inFlight = true;
    const controller = new AbortController();
    const timeoutId = window.setTimeout(() => controller.abort(), FETCH_TIMEOUT_MS);

    try {
      const response = await fetch(API_URL, {
        method: "GET",
        cache: "no-store",
        headers: { Accept: "application/json" },
        signal: controller.signal,
      });

      if (!response.ok) {
        throw new Error(`Sunucu HTTP ${response.status} hatası döndürdü.`);
      }

      const rawData = await response.json();
      const data = window.BatteryModel.validate(rawData);
      const now = Date.now();

      // Sunucu tarafı age_ms > 3000 kontrolü
      if (data.age_ms !== null && data.age_ms > window.BatteryModel.MAX_AGE_MS) {
        resetSampleTracker();
        window.BatteryUI.offline("Ölçüm verisi 3 saniyeden eski (bayat veri).");
        return;
      }

      // sample_id sayacı 4 saniyeden uzun süredir ilerlemiyorsa veriyi reddet
      if (data.sample_id > 0) {
        if (lastSampleId === null || data.sample_id !== lastSampleId) {
          lastSampleId = data.sample_id;
          lastSampleAdvanceAt = now;
        } else if (now - lastSampleAdvanceAt > STUCK_SAMPLE_TIMEOUT_MS) {
          window.BatteryUI.offline("Ölçüm sayacı 4 saniyedir ilerlemiyor.");
          return;
        }
      } else {
        resetSampleTracker();
      }

      // HTTP 200 + measurement_ok=false durumu ağ hatası değildir; UI kendi içinde çizer
      window.BatteryUI.render(data);
    } catch (err) {
      resetSampleTracker();
      const message =
        err && err.name === "AbortError"
          ? "Cihaz yanıt vermedi (3 sn zaman aşımı)."
          : err instanceof Error
          ? err.message
          : "Cihazla bağlantı kurulamadı.";

      if (window.BatteryUI && typeof window.BatteryUI.offline === "function") {
        window.BatteryUI.offline(message);
      }
    } finally {
      window.clearTimeout(timeoutId);
      inFlight = false;
      scheduleNext();
    }
  }

  function startApp() {
    const refreshBtn = document.getElementById("refresh");
    if (refreshBtn) {
      refreshBtn.addEventListener("click", () => {
        if (!inFlight) {
          if (pollTimerId !== null) {
            clearTimeout(pollTimerId);
            pollTimerId = null;
          }
          pollBattery();
        }
      });
    }

    pollBattery();
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", startApp);
  } else {
    startApp();
  }

  window.pollBattery = pollBattery;
  window.startApp = startApp;
})();
