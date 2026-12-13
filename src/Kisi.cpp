// Kisi.cpp
#include "Kisi.h"
#include "Hatalar.h"
#include "Yardimci.h"

#include <cctype>

Kisi::Kisi(const std::string& tcNo, const std::string& ad, const std::string& soyad)
    : tcNo_(tcNo) {
    if (!tcGecerliMi(tcNo)) {
        throw GecersizGirdiHatasi("Geçersiz T.C. kimlik numarası: " + tcNo);
    }
    adSoyadGuncelle(ad, soyad);
    izle("Kisi kurucusu (" + tamAd() + ")");
}

Kisi::~Kisi() {
    izle("Kisi yıkıcısı (" + tamAd() + ")");
}

std::string Kisi::tamAd() const {
    return ad_ + " " + soyad_;
}

void Kisi::adSoyadGuncelle(const std::string& ad, const std::string& soyad) {
    const std::string temizAd = metinTemizle(ad);
    const std::string temizSoyad = metinTemizle(soyad);
    if (temizAd.empty() || temizSoyad.empty()) {
        throw GecersizGirdiHatasi("Ad ve soyad boş bırakılamaz");
    }
    // this, fonksiyonun çağrıldığı nesnenin adresidir. this->ad_ yazmak
    // "bu nesnenin ad_ alanı" demektir (ad_ tek başına da aynı anlama gelir).
    this->ad_ = temizAd;
    this->soyad_ = temizSoyad;
}

void Kisi::yazdir(std::ostream& os) const {
    os << tcNo_ << "  " << tamAd();
}

bool Kisi::tcGecerliMi(const std::string& tcNo) {
    if (tcNo.size() != 11 || tcNo[0] == '0') return false;
    int h[11];
    for (int i = 0; i < 11; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(tcNo[i]))) return false;
        h[i] = tcNo[i] - '0';
    }
    // 10. hane: (tek sıradakilerin toplamı * 7 - çift sıradakilerin toplamı) mod 10
    const int tekler = h[0] + h[2] + h[4] + h[6] + h[8];
    const int ciftler = h[1] + h[3] + h[5] + h[7];
    const int onuncu = ((tekler * 7 - ciftler) % 10 + 10) % 10;
    if (onuncu != h[9]) return false;
    // 11. hane: ilk 10 hanenin toplamı mod 10
    int toplam = 0;
    for (int i = 0; i < 10; ++i) toplam += h[i];
    return toplam % 10 == h[10];
}

// operator<< sanal yazdir() fonksiyonunu çağırır; böylece Kisi& olarak
// verilen bir Musteri de kendi bilgileriyle yazdırılır.
std::ostream& operator<<(std::ostream& os, const Kisi& kisi) {
    kisi.yazdir(os);
    return os;
}
