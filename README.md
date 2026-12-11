# Pil Takip — Web + 4 LED entegrasyonu

**Sürüm: 1.2.0-entegre-led.** ESP32, tek hücreli standart 4,2 V Li-ion pilin gerilimini ölçer; gerilimden tahmini doluluk yüzdesi hesaplar. Aynı yüzde hem web'de hem dört harici LED'de gösterilir. ESP32 kendi USB girişinden beslenir.

Bu paket GitHub'daki `gorev/pil-olcumu`, `gorev/web-arayuzu` ve `gorev/wifi-ve-web-sunucusu` dallarının birleştirilmiş ve düzeltilmiş sürümüdür. Kaynak commitler ve değişiklikler: [docs/ENTEGRASYON.md](docs/ENTEGRASYON.md).

## Önce bunları oku

- **Bağlantılar:** [docs/BAGLANTI_WEB_LED.md](docs/BAGLANTI_WEB_LED.md) — önceki ölçüm devresini koruyan delik tablosu.
- **Multimetre ve cihaz testi:** [docs/MULTIMETRE_VE_TEST.md](docs/MULTIMETRE_VE_TEST.md).
- **İlk denemede şarj modülü bağlanmaz.** Bu sürüm şarj akımını yönetmez; doluluğu ölçer. Şarj ve bağımsız pil algısı pinleri varsayılan olarak `-1`, şarj durumu `Bilinmiyor`dur.
- Dört LED'in **her birine ayrı 1 kΩ seri direnç** gerekir. Eldeki 100 kΩ ve 27 kΩ ölçüm bölücüsüne aittir. 1 kΩ dirençler yoksa LED'leri bağlamadan web ölçümünü test et.
- Yüzde, voltajdan hesaplanan yaklaşık doluluktur; gerçek mAh kapasite ölçümü değildir. Önceki pil-yüzdesi sürümündeki eğri korunmuştur: 3,78 V yaklaşık %47.

## Yükleme — Windows / VS Code

ZIP'i çıkar, bu kök klasörü aç. VS Code'da PlatformIO > Quick Access > Miscellaneous > **PlatformIO Core CLI** terminalini aç. ESP32'yi veri taşıyan USB kablosuyla bağla. Bağlantıları değiştirirken USB'yi çıkar ve pil yatağını boş bırak.

```powershell
pio device list
pio run -d firmware -t upload --upload-port COM17
pio device monitor --port COM17 --baud 115200
```

`COM17` yerine listede görünen portu yaz. Farklı USB girişinde numara değişebilir. `SUCCESS` yüklemeyi doğrular. Seri monitör açıkken **EN** düğmesine bir kez basıp sürümü kontrol et. `Ctrl+C` yalnız seri monitörü kapatır. Her USB takışında yeniden kod yüklemek gerekmez.

PlatformIO görev düğmelerini kullanmak için ayrıca `firmware` klasörünü açabilirsin; bu durumda komutlarda `-d firmware` kullanma. Tekrarlanabilir derleme için `espressif32@6.9.0` sabitlenmiştir.

## Telefonda açma

1. Wi-Fi ağı: **Pil-Takip**
2. Şifre: **pilproje2026**
3. Tarayıcı: **http://192.168.4.1**

“İnternet yok” uyarısı yerel bağlantıda normaldir. Yeni arayüz görünmüyorsa sayfayı yenile. Özel AP şifresi için `firmware/include/network_config.example.h` dosyasını `network_config.h` adıyla kopyalayıp düzenle; bu yerel dosya Git'e eklenmez.

## Gösterim

Görsel tasarım `gorev/web-arayuzu` dalından korunur: `web/style.css` dosyası `58b72d9` commit'indeki dosyayla birebir aynıdır. Açık/koyu renkler cihazın `prefers-color-scheme` tercihine göre seçilir; koyu temada lacivert/siyaha yakın arka plan, açık temada açık arka plan görünür. Entegrasyonda eklenen LED seviyesi mevcut durum kartının stillerini kullanır; ölçüm ve kalibrasyon ayrıntıları korunur.

| Web yüzdesi | Yanan LED sayısı | GPIO'lar |
|---|---:|---|
| %0 | 0 | Hepsi sönük |
| %1–25 | 1 | 18 |
| %26–50 | 2 | 18, 19 |
| %51–75 | 3 | 18, 19, 23 |
| %76–100 | 4 | 18, 19, 23, 25 |
| Geçersiz / ölçüm yok / ölçüm 3 sn'den eski | 0 | Hepsi sönük; web sayıları çizgi |

LED'ler kümülatif yanar. Web'deki “Breadboard LED seviyesi” API'nin bildirdiği çıkış sayısıdır; fiziksel LED arızasını algılayan sensör değildir. Telefon bağlantısı kesilse de ESP32 ölçmeye ve LED'leri güncellemeye devam eder. Web bağlantısı yokken eski değerleri temizler.

## Kalibrasyon ve kod

| Ayar / görev | Dosya |
|---|---|
| GPIO, dirençler, gain/offset, LED aç/kapat | `firmware/include/config.h` |
| Kalibre edilmiş ADC mV, 32 örnek, aykırı değer eleme, EMA | `firmware/src/measurement.cpp` |
| Voltajdan yaklaşık yüzde eğrisi | `firmware/lib/BatteryCore/src/BatteryCore.cpp` |
| Ortak LED eşikleri ve bayat ölçüm kontrolü | `firmware/lib/BatteryCore/src/BatteryLeds.h` |
| Fiziksel GPIO çıkışları | `firmware/src/battery_leds.cpp` |
| Açılış ve 500 ms ölçüm döngüsü | `firmware/src/main.cpp` |
| Wi-Fi ve HTTP/API | `firmware/src/network.cpp` |
| Web tasarımı / çizim / veri alma | `web/index.html`, `style.css`, `ui.js`, `model.js`, `app.js` |

`LEVEL_LEDS_ENABLED=false` yapılırsa LED GPIO'ları çıkış olarak kurulmaz. Pinler standart ESP32 DevKit içindir; GPIO numarası kartın fiziksel bacak sırası değildir. `web_assets.h` derleme sırasında üretilir; elle değiştirilmez. `/api/info` sürüm ve etkin pinleri, `/api/battery` ölçüm ve LED sayısını döndürür.

## Yazılım kontrolleri

Geliştirme ortamında Python 3, Node.js ve g++/clang++ ile:

```bash
python3 scripts/check.py
pio run -d firmware
```

İlki bilgisayarda C++ çekirdek, gerçek ölçüm/LED kodu ve JSON akışını taklit ADC/GPIO ile, web katmanını taklit DOM ile test eder. Gerçek kart testi değildir. İkincisi ESP32 firmware'ini derler. `verification/` yazılım kontrollerini içerir.

11 Aralık 2026'da kullanıcı ESP32'ye `1.2.0-entegre-led` sürümünü COM17 üzerinden yükledi; telefonda canlı ölçüm ve pil çıkarma/yeniden takma denemesi çalıştı. Aynı ölçümde multimetre 3,75–3,76 V, web 3,77–3,78 V gösterdi. Bu tek gerilim noktasındaki karşılaştırmadır; tüm aralık kalibrasyonu veya gerçek kapasite testi değildir. Fiziksel LED ve şarj denemeleri bekliyor. Ayrıntılar: [donanım test kaydı](docs/test-kayitlari/2026-12-11-esp32-web.md).
