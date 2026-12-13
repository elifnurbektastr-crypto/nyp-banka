# Banka Hesap Yönetimi (NYP Dönem Projesi)

Konsol tabanlı bir banka hesap yönetim uygulaması, C++17. Müşteri kaydı, vadesiz
ve vadeli hesap açma, para yatırma/çekme, havale, işlem geçmişi ve dönem sonu
faiz işlemleri yapılabilir. Veriler `banka_veri.txt` dosyasında tutulur.

## Derleme ve çalıştırma

**Visual Studio 2022 (önerilen):** Dosya > Aç > Klasör ile bu klasörü açın.
`CMakeLists.txt` otomatik tanınır. Üstteki başlangıç öğesi listesinden
`banka.exe` seçip F5 ile çalıştırın.

**Komut satırı (Visual Studio kurulu olmalı):**

```
derle.bat
build\banka.exe
```

**g++ ile:**

```
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o banka
./banka
```

Farklı bir veri dosyası kullanmak için: `banka.exe deneme.txt`

Türkçe karakterler için konsol UTF-8'e ayarlanır (`main.cpp`). Eski Windows
konsolunda Türkçe harfli girdi bozulursa Windows Terminal kullanın.

## Klasör yapısı

```
include/   sınıf bildirimleri (.h)
src/       sınıf tanımları (.cpp) ve main.cpp
```

| Dosya | İçerik |
|---|---|
| `Kisi`, `Musteri` | Kişi bilgileri, T.C. no doğrulama; Musteri, Kisi'den türer |
| `Hesap` | Soyut taban sınıf: bakiye, yatırma/çekme akışı, saf sanal fonksiyonlar |
| `VadesizHesap`, `VadeliHesap` | Hesap'tan türeyen iki somut hesap türü |
| `Islem`, `IslemGecmisi` | Tek bir işlem ve işlemleri tutan dinamik dizi (Rule of Three) |
| `Banka` | Müşteri ve hesapların yönetimi, havale, dosyaya kaydet/yükle |
| `RiskKurali`, `RiskDenetcisi` | Şüpheli işlem kuralları (soyut sınıf + altı kural) ve puanları toplayan denetçi |
| `ParaIslemi` | Geri alınabilen yatırma, çekme ve havale işlemleri |
| `EnflasyonHesabi` | Faizin enflasyondan arındırılmış gerçek kazancı |
| `Uygulama` | Konsol menüsü |
| `Hatalar` | İstisna sınıfları |
| `Girdi` | Şablon fonksiyonlarla güvenli sayı okuma |
| `Yardimci` | Para/tarih biçimleme, dosya satırı ayırma |

## Menü

```
 MÜŞTERİ                 HESAP                      İŞLEM
  1  Müşteri ekle         5  Hesap aç                10  Para yatır
  2  Müşterileri listele  6  Hesapları listele       11  Para çek
  3  Müşteri ara          7  Hesap ara               12  Havale
  4  Müşteri sil          8  Hesap hareketleri       13  Son işlemi geri al
                          9  Hesap kapat             14  Dönem sonu (faiz)
                                                     15  Gerçek kazanç (enflasyon)

 16  Kaydet   17  Kurucu/yıkıcı zinciri gösterimi   0  Kaydet ve çık
```

17 numaralı seçenek sunum içindir: kurucu/yıkıcı sırasını, taban sınıf işaretçisiyle
silmeyi (sanal yıkıcı) ve derin kopyayı ekranda gösterir.

## Kurallar

- Vadesiz hesap ek hesap limiti kadar eksiye düşebilir. Dönem sonunda eksi bakiyeden
  aylık %4,25 ek hesap faizi kesilir.
- Vadeli hesaptan vade dolmadan para çekilemez. Vadeler: 32 gün %40, 92 gün %42,
  181 gün %44, 365 gün %45 (yıllık, basit faiz). Vade dolunca dönem sonu işlemi
  faizi ekler ve yeni vade başlatır.
- Bakiyesi sıfır olmayan hesap, hesabı olan müşteri silinemez.
- Para çekme ve havale risk kurallarından geçer. Puan toplamı 50 ve üzeriyse nedenler
  gösterilip onay istenir: olağan dışı tutar (ortalamanın en az 5 katı, 50 puan), yeni
  alıcı (10), 10 dakikada üçten fazla çıkış (50), hesabı boşaltma (40), gece 00-06 arası (15),
  son 30 dakikada havaleyle gelen paranın en az %80'ini çıkarma (40).
  Puan ve sınırlar `src/RiskKurali.cpp` içindedir.
- Geri alma en son işlemden başlar ve geçmişe iptal kaydı ekler. Program kapanınca, dönem
  sonu faizi işlenince ya da hesap kapatılınca eski işlemler artık geri alınamaz.

Deneme için geçerli T.C. kimlik numaraları: `12345678950`, `23456789060`, `34567890170`.

## Veri dosyası

Her satır bir kayıttır, alanlar `|` ile ayrılır:

```
M|tc|ad|soyad|telefon|kayitTarihi
H|VADESIZ|no|tc|bakiye|acilis|ekHesapLimiti
H|VADELI|no|tc|bakiye|acilis|faizOrani|vadeGun|vadeBaslangici
I|hesapNo|tur|tutar|sonrakiBakiye|zaman|aciklama
```

Bozuk satırlar yüklemede atlanır ve ekranda uyarı olarak gösterilir. Kayıt önce
`.tmp` dosyasına yazılır, sonra asıl dosyanın yerine konur.

## Yapay zekâ kullanımı

Bu projenin geliştirilmesinde yapay zekâ aracından (Claude) yardım alınmıştır.
Ayrıntılar proje raporundadır.
