// Hatalar.cpp
// Mesajında sayı geçen istisnaların kurucuları. Mesaj metni burada bir kez
// oluşturulur, catch bloğu sadece what() ile yazdırır.
#include "Hatalar.h"
#include "Yardimci.h"

YetersizBakiyeHatasi::YetersizBakiyeHatasi(double istenen, double kullanilabilir)
    : BankaHatasi("Yetersiz bakiye: istenen " + tlYaz(istenen) +
                  ", kullanılabilir " + tlYaz(kullanilabilir)),
      istenen_(istenen),
      kullanilabilir_(kullanilabilir) {}

GecersizTutarHatasi::GecersizTutarHatasi(double tutar)
    : BankaHatasi("Geçersiz tutar: " + tlYaz(tutar) +
                  " (tutar 0'dan büyük ve 10.000.000 TL'den küçük olmalı)") {}

VadeDolmadiHatasi::VadeDolmadiHatasi(int kalanGun)
    : BankaHatasi("Vade henüz dolmadı, " + std::to_string(kalanGun) +
                  " gün kaldı. Vadeli hesaptan vade sonunda para çekilebilir.") {}
