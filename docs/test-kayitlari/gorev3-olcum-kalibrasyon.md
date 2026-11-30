# Görev 03 - Pil Ölçümü ve Kalibrasyon Kaydı

- **Branch:** `gorev/pil-olcumu`
- **Durum:** Yazılım modülleri ve birim testleri tamamlandı. Gerçek devre üzerinde multimetre karşılaştırması bekleniyor.

## Tamamlanan Kontroller
- [x] 1S 4.2V Li-ion yüzde eğrisi ve enterpolasyon sınır testleri (`tests/test_battery_core.cpp`)
- [x] Geçersiz giriş (`NaN`, aralık dışı voltaj) sonrası eski yüzdeyi sıfırlama kontrolü
- [x] EMA filtresi ve ani sıçrama sonrası filtre sıfırlama kontrolü
- [x] Şarj pinleri `-1` iken `Unknown` kalma ve 1.5 sn kararlılık kontrolü