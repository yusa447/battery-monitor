# Yazılım doğrulaması — 1.2.0-entegre-led

İlk yazılım kontrolleri: 10 Aralık 2026, test edilen ZIP'in kaynakları üzerinde. GitHub entegrasyonu için güncel tekrar kontrolü ve kullanıcı cihazı sonuçları: 11 Aralık 2026.

| Kontrol | Sonuç |
|---|---|
| Üç görev dalının yerel birleştirilmesi | Çakışma yok; kaynak commitler docs/ENTEGRASYON.md içinde |
| C++ BatteryCore (voltage, filtre, geçersiz değerler) | Geçti |
| C++ JSON (null, stale, NaN/Inf, küçük buffer) | Geçti |
| Gerçek measurement.cpp + battery_leds.cpp (taklit ADC/GPIO) | Geçti |
| 803 mV → 3,777 V → %47 → GPIO18 ve 19 HIGH | Geçti |
| 78 mV / aralık dışı giriş → null ölçüm ve tüm LED'ler LOW | Geçti |
| Yeniden takma, 32 örnekten aykırı değer eleme, millis taşması | Geçti |
| 0–100 tüm LED eşikleri ve 3000/3001 ms eski ölçüm sınırı | Geçti |
| İsteğe bağlı şarj/presence girişleri, 1500 ms kararlılık | Taklit girişlerle geçti; pakette girişler -1 |
| LED kapalı yapılandırma: çıkış pinlerine dokunulmaması | Geçti |
| JavaScript şema/LED-yüzde tutarlılık kontrolleri | Geçti |
| Gerçek model/app/UI, taklit DOM ve 17 istek senaryosu | Geçti |
| Web dosyalarının firmware'e gömülmesi | Geçti |
| ESP32 gerçek hedef derlemesi, espressif32@6.9.0 | SUCCESS; RAM 45.968 B / Flash 838.985 B |
| 11 Aralık yeni ortamda hedef derlemesini tekrarlama | PlatformIO espressif32@6.9.0 indirme aşamasında ilerlemedi; deneme durduruldu. Yeni başarılı derleme olarak raporlanmaz; başarılı önceki kayıt ve aynı kaynakla kullanıcı yüklemesi ayrı kanıttır |
| Gerçek tarayıcıyla otomatik görsel/mobil yerleşim testi | Chromium indirmesi HTTP 403; bu ortamda tekrarlanamadı. DOM testleri görsel test sayılmaz |
| Özgün tasarımın korunması | 11 Aralık: web/style.css, gorev/web-arayuzu@58b72d9 ile bayt düzeyinde aynı; index.html yalnız LED satırı ekler |
| Fiziksel ESP32 ve telefon web testi | 11 Aralık: kullanıcı COM17 üzerinden SUCCESS yükleme, canlı web, pil çıkarma ve yeniden takmayı doğruladı |
| Multimetre karşılaştırması | Kullanıcı: multimetre 3,75–3,76 V / web 3,77–3,78 V; tek gerilim noktasında yakınlık, tüm aralık kalibrasyonu değil |
| Fiziksel dört LED | Bekliyor: ayrı 1 kΩ dirençler henüz yok; 2/4 yalnız yazılım çıkış seviyesi |
| Şarj denemesi | Bu paketin ilk testine dahil değil |

host-tests.txt, 11 Aralık tekrar çalıştırılan C++ ve JavaScript kontrollerinin çıktısıdır. esp32-build.txt, ilk ZIP hazırlanırken alınan başarılı hedef derlemesi kaydıdır. Bu incelemede firmware ve web kaynakları kullanıcı cihazında test edilen ZIP ile aynıdır; belge ve test kayıtları güncellenmiştir. Testler gerçek pil kapasitesinin veya tüm aralık kalibrasyonunun kanıtı değildir. Fiziksel sonuçların ayrıntıları docs/test-kayitlari/2026-12-11-esp32-web.md içindedir. Eski tests/web_ui_test.html tarayıcıda manuel açılabilecek görev testi olarak korunmuştur.
