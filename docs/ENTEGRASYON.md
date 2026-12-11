# Entegrasyon kaydı

Kaynak depo: https://github.com/yusa447/battery-monitor

| Kaynak dal | İncelenen commit | Katkı |
|---|---|---|
| main | 124203549e73eff406f34b5e7a2be62e79f2a6cd | Ortak iskelet ve görev belgeleri |
| gorev/pil-olcumu | 58c841e8b898ec7ea280579a275f7e9fe14bd5f8 | Ölçüm çekirdeği, config ve ADC modülü |
| gorev/web-arayuzu | 58b72d9ec7cc758752bbe1a891df2a0b43282ef5 | Mobil web tasarımı ve UI |
| gorev/wifi-ve-web-sunucusu | 63d4a4a257d8b4e96ea782846aa6043c238303b5 | AP/HTTP, JSON, web model ve istemci |

Bu entegrasyon üç görev dalının birleştirilip düzeltilmesiyle hazırlanmıştır. `entegrasyon/web-led` dalından `main` için incelemeye sunulur; görev dallarının geçmişi commit ebeveynlerinde korunur. Main'e birleştirme ayrı inceleme adımıdır.

Düzeltmeler:

- main.cpp ve network.cpp, scripts altından src altına taşındı; PlatformIO sürümü espressif32@6.9.0 olarak sabitlendi.
- GPIO34 ADC1, ADC_2_5db ve analogReadMilliVolts ile kalibre edilmiş okuma; 32 örneğin ortasındaki %50 alınır. 100k/27k bölücü ve gain/offset dönüşümü uygulanır.
- Geçersizlik EMA'dan önce denetlenir; eski yüzdeyi tutma yok. Tekrar geçerli ölçüm geldiğinde filtre yeniden başlar.
- Önceki pil-yüzdesi paketinin genel Li-ion tahmin eğrisi korundu (3,78 V yaklaşık %47). Yeni görev dalındaki farklı eğri kullanılmadı. Bu eğri gerçek pil kapasitesi testi değildir.
- Ayrı giriş olmadan battery_present=null. Varsayılan CHRG/STDBY kapalı; belirsiz sinyal unknown. İsteğe bağlı durumlarda 1500 ms kararlılık uygulanır; çelişki fault olarak hemen bildirilir. PIN_BATTERY_DETECT etkinse gerçek giriş okunur.
- Aynı Reading üzerinden dört aktif-HIGH LED; invalid, stale, %0 ve açılışta hepsi kapalı. Çıkışlar GPIO18/19/23/25.
- API v1'e isteğe bağlı leds_enabled ve led_count eklendi. Web bu alanı gösterir ve yüzdeyle tutarlılığını doğrular.
- Web tasarımının sahibi olan dalın `web/style.css` dosyası birebir korunmuştur. `prefers-color-scheme: dark` cihaz tercihini izler; entegrasyon ayrı tema dayatmaz. LED satırı mevcut `status-row`, `status-desc` ve `mono` sınıflarını kullanır. Ölçüm/kalibrasyon ayrıntıları korunur.
- Mevcut görev testleri korundu/güncellendi; gerçek measurement.cpp ve GPIO modülünü taklit ADC ile sınayan regresyon testleri eklendi.

Bu sürümün kullanıcı cihazında yüklenmesi, canlı web ölçümü ve pil çıkarma/yeniden takma denemesi 11 Aralık 2026'da doğrulandı. Multimetre karşılaştırması tek gerilim noktasıyla sınırlıdır; fiziksel LED ve şarj testleri bekler. Sonuçlar `docs/test-kayitlari/2026-12-11-esp32-web.md` içinde ayrı kaydedilmiştir. Eski görev belgelerindeki tamamlandı ifadeleri, bu entegrasyonun fiziksel test kanıtı değildir.
