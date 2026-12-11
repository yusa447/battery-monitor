// network.cpp - Wi-Fi AP, HTTP sunucusu, statik ve API yolları (Görev 2 sahibi)
//
// Sınır: burada ADC okunmaz ve yüzde hesaplanmaz. Son Reading, measurement.h
// üzerinden alınır ve BatteryJson ile serileştirilir.
//
// web_assets.h (firmware/scripts/embed_web.py üretir, elle düzenlenmez) sembolleri:
//   WEB_INDEX, WEB_STYLE, WEB_MODEL, WEB_UI, WEB_APP (const uint8_t[] PROGMEM)
//   WEB_INDEX_LEN, WEB_STYLE_LEN, WEB_MODEL_LEN, WEB_UI_LEN, WEB_APP_LEN (size_t)
#include "network.h"

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#include "BatteryJson.h"
#include "config.h"
#include "measurement.h"
#include "battery_leds.h"
#include "web_assets.h"

#if __has_include("network_config.h")
#include "network_config.h"
#else
#include "network_config.example.h"
#endif

namespace {

constexpr uint16_t HTTP_PORT = 80;
constexpr char BOARD_NAME[] = "esp32dev";

WebServer server(HTTP_PORT);
char jsonBuf[640];

void noStore() { server.sendHeader("Cache-Control", "no-store"); }

void sendJson(int code, const char* body) {
  noStore();
  server.send(code, "application/json", body);
}

void sendAsset(const char* mime, const uint8_t* data, size_t len) {
  noStore();
  server.send_P(200, mime, reinterpret_cast<PGM_P>(data), len);
}

void handleRoot() { sendAsset("text/html; charset=utf-8", WEB_INDEX, WEB_INDEX_LEN); }
void handleCss() { sendAsset("text/css; charset=utf-8", WEB_STYLE, WEB_STYLE_LEN); }
void handleModelJs() {
  sendAsset("application/javascript; charset=utf-8", WEB_MODEL, WEB_MODEL_LEN);
}
void handleUiJs() {
  sendAsset("application/javascript; charset=utf-8", WEB_UI, WEB_UI_LEN);
}
void handleAppJs() {
  sendAsset("application/javascript; charset=utf-8", WEB_APP, WEB_APP_LEN);
}

// Ölçüm geçersiz olsa da HTTP 200 + measurement_ok=false döner (ağ hatası değildir).
// Yalnız serileştirme başarısızsa 500.
void handleBattery() {
  const bool ok = Battery::toJson(jsonBuf, sizeof(jsonBuf), batteryReading(), millis(),
                                  lastAdcMilliVolts(), lastUnfilteredVoltage(),
                                  Config::LEVEL_LEDS_ENABLED ? activeLevelLedCount() : -1);
  if (!ok) {
    sendJson(500, "{\"error\":\"serialization_failed\"}");
    return;
  }
  sendJson(200, jsonBuf);
}

// docs/API.md: sürüm, kart ve etkin girişler; şifre veya hassas bilgi içermez.
void handleInfo() {
  char buf[512];
  const String ip = WiFi.softAPIP().toString();
  const int n = snprintf(
      buf, sizeof(buf),
      "{\"name\":\"pil-takip\",\"firmware_version\":\"%s\",\"schema_version\":1,"
      "\"board\":\"%s\",\"uptime_ms\":%lu,\"ap_ssid\":\"%s\",\"ap_ip\":\"%s\","
      "\"clients\":%d,\"active_inputs\":{\"adc_gpio\":%d,\"charging_gpio\":%d,"
      "\"standby_gpio\":%d,\"battery_detect_gpio\":%d},"
      "\"leds_enabled\":%s,\"led_gpio\":[%u,%u,%u,%u]}",
      Config::FIRMWARE_VERSION, BOARD_NAME, static_cast<unsigned long>(millis()),
      NetConfig::AP_SSID, ip.c_str(), static_cast<int>(WiFi.softAPgetStationNum()),
      static_cast<int>(Config::PIN_BATTERY_ADC), static_cast<int>(Config::PIN_CHARGING),
      static_cast<int>(Config::PIN_STANDBY), static_cast<int>(Config::PIN_BATTERY_DETECT),
      Config::LEVEL_LEDS_ENABLED ? "true" : "false",
      static_cast<unsigned>(Config::LEVEL_LED_PINS[0]), static_cast<unsigned>(Config::LEVEL_LED_PINS[1]),
      static_cast<unsigned>(Config::LEVEL_LED_PINS[2]), static_cast<unsigned>(Config::LEVEL_LED_PINS[3]));

  if (n < 0 || static_cast<size_t>(n) >= sizeof(buf)) {
    sendJson(500, "{\"error\":\"serialization_failed\"}");
    return;
  }
  sendJson(200, buf);
}

void handleHealth() { sendJson(200, "{\"status\":\"ok\"}"); }

void handleNotFound() { sendJson(404, "{\"error\":\"not_found\"}"); }

}  // namespace

bool beginNetwork() {
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1),
                         IPAddress(255, 255, 255, 0))) {
    Serial.println(F("[net] softAPConfig basarisiz"));
    return false;
  }
  if (!WiFi.softAP(NetConfig::AP_SSID, NetConfig::AP_PASSWORD)) {
    Serial.println(F("[net] softAP baslatilamadi"));
    return false;
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/style.css", HTTP_GET, handleCss);
  server.on("/model.js", HTTP_GET, handleModelJs);
  server.on("/ui.js", HTTP_GET, handleUiJs);
  server.on("/app.js", HTTP_GET, handleAppJs);
  server.on("/api/battery", HTTP_GET, handleBattery);
  server.on("/api/info", HTTP_GET, handleInfo);
  server.on("/health", HTTP_GET, handleHealth);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.print(F("[net] AP hazir: "));
  Serial.println(WiFi.softAPIP());
  return true;
}

void handleNetwork() { server.handleClient(); }
