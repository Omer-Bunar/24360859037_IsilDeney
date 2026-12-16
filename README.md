# Malzeme Laboratuvarı Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama** dersi 2026–2027 Güz Dönemi proje ödevi için C dili ile geliştirdiğim konsol tabanlı simülasyon uygulamasıdır.

**Hazırlayan:** Ömer Başbunar\24360859037

## Proje Hakkında

Program açılışında deneyi yapan mühendisin adı soyadı ve sicil numarası alınır. Ardından sekiz farklı malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam) üzerinde dokuz temel ısıl deneyi hesaplayan ana menü gelir. Her deney sonunda sonuçlar SI birimlerinde ekrana yazdırılır, fiziksel yorum eklenir ve en yüksek ile en düşük değeri veren malzemeler listelenir.

## Deneyler

1. **Isı Miktarı Deneyi:** `Q = m * c * dT`
2. **Sıcaklık Değişimi Deneyi:** `dT = Q / (m * c)`
3. **Kütle Ölçüm Deneyi:** `m = ro * V`
4. **Isı Sığası Deneyi:** `C = ro * V * c`
5. **Boyca Uzama Deneyi:** `dL = L0 * alfa * dT`, `L = L0 + dL`
6. **Hacimce Genleşme Deneyi:** `dV = V0 * (3 * alfa) * dT`
7. **Isı İletimi Deneyi:** `P = (k * A * (T1 - T2)) / d`
8. **Isıtıcı Süresi Deneyi:** `t = (m * c * dT) / P`
9. **Isıl Denge (Kalorimetre) Deneyi:** `Tson = (m1 * c * T1 + m2 * c_su * T2) / (m1 * c + m2 * c_su)`

## Teknik Özellikler

* Standart C dili kullandım; harici bir grafik kütüphanesi yer almıyor.
* `struct` kullanmadan malzeme verilerini paralel dizilerde (`N = 8`, `C_SU = 4186.0`) tuttum.
* Dizi erişimlerinin tamamını köşeli parantez (`[]`) olmadan işaretçi aritmetiği (`*(dizi + i)`) ile yazdım.
* Her deney fonksiyonunda sonuç dizisi için `malloc` ile dinamik bellek ayırıp `NULL` kontrolü yaptım ve işlem sonunda `free` ile belleği serbest bıraktım.
* Negatif olamayacak büyüklükleri `mutlakDeger` fonksiyonunda yalnızca ternary operatörü (`?:`) ile pozitife çevirdim.
* Sıfıra bölme (`m = 0`, `d = 0`, `P = 0`, `m1 = m2 = 0`), Deney 8'de negatif `dT` ve geçersiz menü seçimlerinde uyarı verip tekrar giriş istedim.
* Yardımcı fonksiyonlar: `tamponTemizle`, `satirSonuSil`, `mutlakDeger`, `enBuyukEnKucuk`.

## Dosyalar

* `main.c` : Programın kaynak kodu
* `README.md` : Proje tanıtım ve kullanım dosyası

## Derleme ve Çalıştırma

### Komut Satırı (GCC)

```bash
gcc main.c -o simulasyon
./simulasyon
```

*(Windows'ta `simulasyon.exe` komutu ile çalıştırılabilir.)*

### Code::Blocks

`main.c` dosyasını Code::Blocks ile açıp **Build and run (F9)** seçeneğiyle doğrudan derleyip çalıştırabilirsin.
