// Hesap.cpp
#include "Hesap.h"
#include "Hatalar.h"
#include "Yardimci.h"

#include <cmath>
#include <sstream>

const double Hesap::kEnYuksekTutar = 10000000.0;

Hesap::Hesap(int hesapNo, const std::string& sahipTc, double bakiye, std::time_t acilisTarihi)
    : hesapNo_(hesapNo), sahipTc_(sahipTc), bakiye_(bakiye), acilisTarihi_(acilisTarihi) {
    // Üye nesne gecmis_ bu gövdeden önce kurulmuştur (kendi kurucusuyla).
    izle("Hesap kurucusu (no " + std::to_string(hesapNo_) + ")");
}

Hesap::~Hesap() {
    // Bu satırdan sonra üye nesne gecmis_ yok edilir ve belleğini bırakır.
    izle("Hesap yıkıcısı (no " + std::to_string(hesapNo_) + ")");
}

void Hesap::tutarDogrula(double tutar) {
    // NaN karşılaştırmaları hep false döndüğü için ayrıca kontrol edilir.
    if (std::isnan(tutar) || tutar <= 0.0 || tutar > kEnYuksekTutar) {
        throw GecersizTutarHatasi(tutar);
    }
}

void Hesap::paraYatir(double tutar, const std::string& aciklama, IslemTuru tur) {
    tutarDogrula(tutar);
    bakiyeyiDegistir(tutar, tur, aciklama);
}

// Çekim akışı tüm hesaplar için aynıdır; değişen kısımlar sanal çağrılarla
// alt sınıftan sorulur (çalışma zamanı polimorfizmi).
void Hesap::cekimDogrula(double tutar) const {
    tutarDogrula(tutar);
    cekimKontrol(tutar);  // VadeliHesap'ta vade kontrolü
    const double kullanilabilir = kullanilabilirBakiye();  // VadesizHesap'ta limit dahil
    // Kuruş altı yuvarlama farkları yüzünden geçerli bir çekim reddedilmesin.
    if (tutar > kullanilabilir + 0.004) {
        throw YetersizBakiyeHatasi(tutar, kullanilabilir);
    }
}

void Hesap::paraCek(double tutar, const std::string& aciklama, IslemTuru tur) {
    cekimDogrula(tutar);
    bakiyeyiDegistir(-tutar, tur, aciklama);
}

void Hesap::iptalGirisi(double tutar, const std::string& asilAciklama) {
    bakiyeyiDegistir(tutar, IslemTuru::IptalGiris, "İptal: " + asilAciklama);
}

void Hesap::iptalCikisi(double tutar, const std::string& asilAciklama) {
    const double kullanilabilir = kullanilabilirBakiye();
    if (tutar > kullanilabilir + 0.004) {
        throw YetersizBakiyeHatasi(tutar, kullanilabilir);
    }
    bakiyeyiDegistir(-tutar, IslemTuru::IptalCikis, "İptal: " + asilAciklama);
}

double Hesap::kullanilabilirBakiye() const {
    return bakiye_ > 0.0 ? bakiye_ : 0.0;
}

void Hesap::cekimKontrol(double) const {
    // Varsayılan: ek bir kısıt yok.
}

void Hesap::bakiyeyiDegistir(double fark, IslemTuru tur, const std::string& aciklama) {
    // Kuruşa yuvarla ki 0.1 + 0.2 gibi kayan nokta artıkları birikmesin.
    bakiye_ = std::round((bakiye_ + fark) * 100.0) / 100.0;
    gecmis_.ekle(Islem(tur, std::fabs(fark), bakiye_, aciklama));
}

void Hesap::kayitliIslemEkle(const Islem& islem) {
    gecmis_.ekle(islem);
}

void Hesap::yazdir(std::ostream& os) const {
    std::ostringstream no;
    no << hesapNo_;
    os << sola(no.str(), 6) << sola(hesapTuru(), 9) << sola(sahipTc_, 13)
       << saga(tlYaz(bakiye_), 16);
}

std::string Hesap::ortakDosyaAlanlari() const {
    std::ostringstream os;
    os.setf(std::ios::fixed);
    os.precision(2);
    os << hesapNo_ << '|' << sahipTc_ << '|' << bakiye_ << '|'
       << static_cast<long long>(acilisTarihi_);
    return os.str();
}

std::ostream& operator<<(std::ostream& os, const Hesap& hesap) {
    hesap.yazdir(os);
    return os;
}
