# Güncel modül sözleşmesi — 1.2.0-entegre-led

Tarayıcı yükleme sırası: model.js → ui.js → app.js (defer). BatteryModel.validate şemayı doğrular; BatteryUI.render doğrulanmış veriyi çizer; BatteryUI.offline eski değerleri gizler. app.js her saniye çakışmadan fetch yapar, 3 sn istek zaman aşımı ve 4 sn duran sayaç kontrolü uygular.

| Fonksiyon / yapı | Sahibi / dosya | Görev |
|---|---|---|
| beginMeasurement / sampleBattery / batteryReading | src/measurement.cpp | Kalibre ADC, geçerlilik, filtre ve ortak Reading |
| lastAdcMilliVolts / lastUnfilteredVoltage | src/measurement.cpp | Teşhis değerleri |
| milliVoltsToBatteryVoltage / voltageToPercentage / applyEmaFilter | BatteryCore.cpp | Arduino bağımsız dönüşüm ve yaklaşık yüzde |
| Battery::levelLedCount | BatteryLeds.h | Reading'den 0–4; eski/geçersiz örnekte 0 |
| beginLevelLeds / updateLevelLeds / activeLevelLedCount | src/battery_leds.cpp | Dört GPIO çıkışını yönetir |
| beginNetwork / handleNetwork | src/network.cpp | AP, statik yollar, API |
| Battery::toJson | BatteryJson.cpp | Reading/teşhis/LED sayısını JSON'a çevirir; buffer yetersizse false |
| setup / loop | src/main.cpp | Ölçüm 500 ms, ağ ve LED kontrolü her döngü |

Reading alanları: measurementOk, voltage, percentage, chargeState, presence, error, sampleId, sampledAt. Geçersiz C++ yüzde=-1, API'de voltage/percentage=null. sampleId=0 örnek yoktur. sampledAt millis sayacıdır; gerçek tarih/saat değildir. Sayısal pin eşlemesi config.h içindedir.

Sistem her ölçümde tek Reading üretir. Web ve LED için ayrı bir yüzde hesabı yapılmaz. Fiziksel pil algılayıcısı kapalıysa presence=Unknown. Şarj çıkışlarının arayüzü doğrulanmadan etkinleştirilmez. Güncel breadboard kurulumu için BAGLANTI_WEB_LED.md, test için MULTIMETRE_VE_TEST.md esas alınır.
