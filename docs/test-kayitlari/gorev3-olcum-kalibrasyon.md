# Görev 03 — ölçüm ve kalibrasyon kaydı

Önceki görev dalının kayıtları entegrasyonda yeniden değerlendirilmiştir. Güncel otomatik sonuçlar verification/TEST_SONUCLARI.md içindedir.

- Kalibre edilmiş ADC mV ve 100k/27k dönüşümü yazılımda sınandı.
- Geçersiz örnek, yeniden takma, filtre sıfırlama, GPIO LED çıkışları ve 1500 ms durum kararlılığı taklit girişlerle sınandı.
- 11 Aralık 2026: gerçek ESP32 yükleme, web ölçümü ve pil çıkarma/yeniden takma denemesi kullanıcı tarafından yapıldı. Multimetre 3,75–3,76 V / eşzamanlı web 3,77–3,78 V; kazanç/ofset değiştirilmedi.
- Bu tek gerilim noktasındaki karşılaştırmadır; tüm aralık doğruluğu, gerçek kapasite, fiziksel LED ve şarj testi yapılmış sayılmaz.
- Ayrıntılı güncel kayıt: `2026-12-11-esp32-web.md`. Bağlantı ve ek kabul adımları `docs/MULTIMETRE_VE_TEST.md` içindedir.
