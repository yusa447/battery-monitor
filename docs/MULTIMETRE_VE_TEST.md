# Multimetreyle ilk cihaz testi

Bu adımlar standart tek hücre 4,2 V Li-ion pil ve README'deki 100 kΩ / 27 kΩ devresi içindir. Multimetre modelinin üzerindeki giriş ve kademe etiketlerini kontrol et; gerekirse ön yüz fotoğrafıyla kademe seçimini netleştir.

## 1. Problar ve dirençler

- Siyah prob **COM**, kırmızı prob **V/Ω** girişine takılır. Bu ölçümlerde A/mA/10A akım girişleri kullanılmaz.
- Direnç ölçerken pil çıkarılmış, USB ayrılmış olsun. Ölçülecek direncin en az bir bacağını devreden çıkar; paralel bağlı kondansatör sonucu etkilemesin.
- Ω modunda 100 kΩ ve 27 kΩ'u doğrula. Elle kademeliyse 100 kΩ için 200 kΩ veya üstü; 27 kΩ için de 200 kΩ aralığı uygundur. 100 Ω ile 100 kΩ aynı değildir.
- Dört LED'in her biri için ayrı 1 kΩ direnci de Ω modunda doğrula. Direnç ölçümü bitince pil bağlamadan önce **DC V** moduna geç.

## 2. Pil voltajı

Multimetre DC V (V⎓) konumunda; elle kademeliyse tek hücre için 20 V aralığında olsun. Pil, şarj kaynağına bağlı olmasın. Siyah prob eksi, kırmızı prob artıya dokunur. Probların çıplak uçlarını birbirine değdirme.

Tek hücre için örneğin 3,78 V okunabilir; gerçek değeri kaydet. Ekranda eksi işareti varsa prob yönünü kontrol et. Ölçü aletini **akım modunda pilin iki ucuna bağlama**.

## 3. Bölücü çıkışı — ESP32 bağlı değilken

1. ESP32 USB'sini çıkar; GPIO34 ve ESP32 GND jumper'larının ESP32 uçlarını ayır. Şarj modülü ve LED sinyalleri bağlı olmasın.
2. Direnç/kondansatör ve pil yatağı bağlantıları tabloda gösterildiği gibi kalsın. Pili yerleştir.
3. Siyah probu 15. satırdaki boş bir a–e deliğine, kırmızı probu 10. satırdaki boş bir a–e deliğine temas ettir.
4. Beklenen: **Völçüm = Vpil × 27 / 127**. Pil 3,78 V ise yaklaşık **0,804 V**; 4,20 V ise yaklaşık **0,893 V**.
5. Sonuç bu orana uymuyorsa bağlantı ve dirençleri yeniden kontrol et. Kod, yanlış bağlantıyı düzeltemez.
6. Pili çıkar. Doğruladıktan sonra ESP32 GND→d15 ve D34→e10 bağlantılarını yeniden yap; ardından LED tablosunu tamamla.

## 4. ESP32 ve web karşılaştırması

Önce USB, sonra pil. Telefonu Pil-Takip ağına bağla; http://192.168.4.1 aç. Birkaç saniye ölçümün oturmasını bekle. Aynı anda multimetreyle pil yatağının artı/eksi uçları arasını DC V modunda ölç.

| Koşul | Multimetre pil V | ADC noktası V | Web filtreli V | Web % | Fiziksel LED sayısı |
|---|---|---|---|---|---|
| İlk takış | | | | | |
| 10 sn sonra | | | | | |
| Pil çıkarıldı | — | | çizgi | çizgi | 0 |
| Tekrar takıldı | | | | | |

Yüzdeyi multimetre doğrudan ölçmez. Önce voltajı karşılaştırıyoruz. Örneğin multimetre 3,78 V, web 3,77–3,78 V ise bu noktada yakınlık gözlenmiş olur; tüm aralık için kesin doğruluk iddiası yapılmaz.

## 5. Gerekirse kalibrasyon

Dosya: `firmware/include/config.h`. Başlangıçta `CAL_GAIN=1.0`, `CAL_OFFSET_V=0.0`.

Tek noktada yaklaşık çarpan düzeltmesi: yeni gain = eski gain × Vmultimetre / Vweb (offset sıfırken). Rastgele sayı girme; ölçümleri kaydet. En az iki farklı, kararlı pil voltajında doğrulama daha anlamlıdır. Kontrollü test kaynağı kullanımı ayrıca planlanır; sırf test için pili aşırı boşaltma veya kısa devre etme.

Kalibrasyon değişikliğinden sonra kod yeniden yüklenir; test tekrarlanır. Aynı pil voltajı için yüzde, genel Li-ion eğrisine dayalı tahmindir; pile özgü ölçülmüş mAh veya kesin şarj miktarı değildir.

## 6. LED kabul kontrolü

- Web %1–25 → 1; %26–50 → 2; %51–75 → 3; %76–100 → 4 LED.
- Mevcut yaklaşık %47 seviyesinde ilk iki LED yanmalı.
- Pil çıkarılınca web çizgi, fiziksel LED'ler sönük; yeniden takılınca değerler ve LED'ler geri gelmeli.
- LED yanmıyorsa USB ve pili çıkar; LED yönü, 1 kΩ seri direnci ve GND köprüsünü kontrol et. Yazılımın LED sayısı, LED'in gerçekten yandığının ölçümü değildir.
- Tek bir pil seviyesiyle tüm LED eşikleri fiziksel olarak denenmiş sayılmaz; yazılım eşikleri otomatik testte sınanır.

## Sonraki aşama

Şarj denemesinden önce pilin modeli/izin verilen akımı ve TP4056 kartının şarj akımı, koruma uçları ve ortak toprak düzeni ayrıca doğrulanır. Bu pakette şarj durum pinleri kapalıdır; web'de “Bilinmiyor” kalır.
