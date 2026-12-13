// VadeliHesap.cpp
#include "VadeliHesap.h"
#include "Hatalar.h"
#include "Yardimci.h"

#include <cmath>
#include <sstream>

namespace {
const long long kGunSaniye = 24LL * 60 * 60;
}

VadeliHesap::VadeliHesap(int hesapNo, const std::string& sahipTc, double yillikFaizOrani,
                         int vadeGun, double bakiye, std::time_t acilisTarihi,
                         std::time_t vadeBaslangici)
    : Hesap(hesapNo, sahipTc, bakiye, acilisTarihi),
      yillikFaizOrani_(yillikFaizOrani),
      vadeGun_(vadeGun),
      vadeBaslangici_(vadeBaslangici) {
    if (vadeGun <= 0 || vadeGun > 3650 || yillikFaizOrani < 0.0 || yillikFaizOrani > 2.0) {
        throw GecersizGirdiHatasi("Vadeli hesap için vade süresi veya faiz oranı geçersiz");
    }
    izle("VadeliHesap kurucusu (no " + std::to_string(hesapNo) + ")");
}

VadeliHesap::~VadeliHesap() {
    izle("VadeliHesap yıkıcısı (no " + std::to_string(hesapNo()) + ")");
}

double VadeliHesap::faizOraniBul(int vadeGun) {
    switch (vadeGun) {
        case 32:  return 0.40;
        case 92:  return 0.42;
        case 181: return 0.44;
        case 365: return 0.45;
        default:
            throw GecersizGirdiHatasi("Bu vade süresi sunulmuyor: " + std::to_string(vadeGun) +
                                      " gün (32, 92, 181 veya 365 seçilebilir)");
    }
}

std::time_t VadeliHesap::vadeSonu() const {
    return vadeBaslangici_ + static_cast<std::time_t>(vadeGun_ * kGunSaniye);
}

bool VadeliHesap::vadeDolduMu() const {
    return std::time(nullptr) >= vadeSonu();
}

int VadeliHesap::kalanGun() const {
    const long long kalanSaniye = static_cast<long long>(vadeSonu() - std::time(nullptr));
    if (kalanSaniye <= 0) return 0;
    return static_cast<int>((kalanSaniye + kGunSaniye - 1) / kGunSaniye);  // yukarı yuvarla
}

double VadeliHesap::basitFaiz(double anapara, double yillikOran, int gun) {
    return std::round(anapara * yillikOran * gun / 365.0 * 100.0) / 100.0;
}

double VadeliHesap::beklenenFaiz() const {
    if (bakiye() <= 0.0) return 0.0;
    return basitFaiz(bakiye(), yillikFaizOrani_, vadeGun_);
}

void VadeliHesap::cekimKontrol(double) const {
    if (!vadeDolduMu()) {
        throw VadeDolmadiHatasi(kalanGun());
    }
}

// Vade dolduysa faizi ekler ve yeni vadeyi başlatır. Uzun süre işlem
// yapılmadıysa birden fazla vade dolmuş olabilir; her biri için faiz ayrı
// ayrı (bileşik olarak) eklenir.
double VadeliHesap::donemSonuIsle() {
    double toplam = 0.0;
    while (vadeDolduMu()) {
        const double faiz = beklenenFaiz();
        if (faiz > 0.0) {
            bakiyeyiDegistir(faiz, IslemTuru::Faiz,
                             std::to_string(vadeGun_) + " günlük vade faizi");
            toplam += faiz;
        }
        vadeBaslangici_ = vadeSonu();
    }
    return toplam;
}

std::string VadeliHesap::dosyaSatiri() const {
    std::ostringstream os;
    os << "H|VADELI|" << ortakDosyaAlanlari() << '|' << yillikFaizOrani_ << '|' << vadeGun_
       << '|' << static_cast<long long>(vadeBaslangici_);
    return os.str();
}

void VadeliHesap::yazdir(std::ostream& os) const {
    Hesap::yazdir(os);
    os << "  %" << yillikFaizOrani_ * 100 << " " << vadeGun_ << " gün, vade sonu "
       << tarihYaz(vadeSonu());
    if (vadeDolduMu()) {
        os << " (doldu)";
    } else {
        os << " (" << kalanGun() << " gün kaldı)";
    }
}
