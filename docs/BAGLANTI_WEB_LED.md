# Breadboard bağlantıları — ölçüm + 4 LED

**Tüm adresler aynı 30 satırlık breadboard bölümündedir.** İki parça birleşikse numaraların tekrar başladığı ikinci bölümü kullanma. Kartı 1 üstte, 30 altta; a–e solda, f–j sağda olacak şekilde tut. Aynı numaradaki a–e birbirine; f–j birbirine bağlıdır. Orta kanal iki grubu ayırır. Yan güç rayları bu düzende kullanılmaz.

ESP32 breadboard dışında kalabilir. Dişi–erkek jumper'ın dişi ucu ESP32 header'ına, erkek ucu breadboard'a takılır. Bağlantıları pil yatağı boş ve USB çıkarılmışken yap.

## Mevcut ölçüm devresi — korunuyor

| Parça / uç | İlk delik / kaynak | Diğer delik / hedef |
|---|---|---|
| 100 kΩ üst direnç | a5 | a10 |
| 27 kΩ alt direnç | b10 | b15 |
| 100 nF seramik kondansatör | c10 | c15 |
| Pil yatağının kırmızı (+) kablosu | Pil yatağı + | e5 |
| Pil yatağının siyah (−) kablosu | Pil yatağı − | e15 |
| Ölçüm jumper'ı | ESP32 **D34 / GPIO34** | e10 |
| Ortak eksi jumper'ı | ESP32 **GND** | d15 |

10. satır ölçüm noktası, 15. satır ortak GND'dir. Pil + doğrudan D34, 3V3 veya VIN'e bağlanmaz. ESP32 yalnız kendi USB'sinden beslenir.

## Sağ tarafa dört LED ekle

Her LED'in seri direnci **1 kΩ**, tercihen ¼ W. LED anot (+) genellikle uzun bacak, katot (−) kısa bacak ve gövdedeki düz kenardır; bacaklar kesildiyse multimetrenin diyot moduyla doğrula.

| Eleman | Bağlantı |
|---|---|
| LED1 sinyali | GPIO18 → f3 |
| LED1 seri direnci | j3 ↔ j6 (1 kΩ) |
| LED1 | Anot h6, katot h7 |
| LED1 eksi jumper'ı | j7 → g27 |
| LED2 sinyali | GPIO19 → f9 |
| LED2 seri direnci | j9 ↔ j12 (1 kΩ) |
| LED2 | Anot h12, katot h13 |
| LED2 eksi jumper'ı | j13 → h27 |
| LED3 sinyali | GPIO23 → f15 |
| LED3 seri direnci | j15 ↔ j18 (1 kΩ) |
| LED3 | Anot h18, katot h19 |
| LED3 eksi jumper'ı | j19 → i27 |
| LED4 sinyali | GPIO25 → f21 |
| LED4 seri direnci | j21 ↔ j24 (1 kΩ) |
| LED4 | Anot h24, katot h25 |
| LED4 eksi jumper'ı | j25 → j27 |
| **İki tarafın ortak GND köprüsü** | **a15 → f27** |

**27. satırdaki f27–j27**, dört LED'in ortak eksi bağlantı noktasıdır. Son satırdaki a15→f27 köprüsünü unutma. GPIO'dan gelen yol: GPIO → 1 kΩ → LED anot → LED katot → GND. LED anot/katot bacaklarını aynı bağlı beşli gruba koyma.

1 kΩ dirençler henüz yoksa LED kısmını boş bırak. Web ölçümü çalışır; API'deki LED sayısı yazılımın çıkış durumunu gösterir, bağlanmış LED sayısını algılamaz.

## İlk çalıştırma

1. Multimetreyle, güç kapalı ve pil çıkarılmışken dirençleri ve bağlantıları doğrula.
2. LED'leri bağlamadan önce pil voltajını ve bölücü çıkışını kontrol et; test rehberindeki adımları uygula.
3. Güçleri çıkar; doğrulanmış ölçüm ve LED bağlantılarını tamamla.
4. ESP32 USB'sini tak; ardından pili doğru yönde yerleştir.
5. Web'de yaklaşık %47 görülürse LED1 ve LED2 yanmalı; LED3–4 sönük kalmalı.
6. Pili çıkarınca web değerleri çizgiye dönmeli ve tüm LED'ler sönmeli. Tekrar takınca geri gelmeli.
7. İş bitince önce pili, sonra USB'yi çıkar.

Şarj modülü bu ilk denemeye dahil değildir. GPIO15 kullanılmaz. Şarj/pil algı pinlerini sadece ilgili arayüz ayrıca doğrulandıktan sonra etkinleştir.
