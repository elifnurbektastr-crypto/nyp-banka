// VadesizHesap.cpp
#include "VadesizHesap.h"
#include "Hatalar.h"
#include "Yardimci.h"

#include <cmath>
#include <sstream>

const double VadesizHesap::kEkHesapAylikFaiz = 0.0425;
const double VadesizHesap::kEnYuksekLimit = 100000.0;

VadesizHesap::VadesizHesap(int hesapNo, const std::string& sahipTc, double ekHesapLimiti,
                           double bakiye, std::time_t acilisTarihi)
    : Hesap(hesapNo, sahipTc, bakiye, acilisTarihi), ekHesapLimiti_(ekHesapLimiti) {
    if (ekHesapLimiti < 0.0 || ekHesapLimiti > kEnYuksekLimit) {
        throw GecersizTutarHatasi(ekHesapLimiti);
    }
    izle("VadesizHesap kurucusu (no " + std::to_string(hesapNo) + ")");
}

VadesizHesap::~VadesizHesap() {
    izle("VadesizHesap yıkıcısı (no " + std::to_string(hesapNo()) + ")");
}

// Bakiye eksiye düşmüş olabilir; limitten o kadar az kullanılabilir.
double VadesizHesap::kullanilabilirBakiye() const {
    const double toplam = bakiye() + ekHesapLimiti_;
    return toplam > 0.0 ? toplam : 0.0;
}

// Eksi bakiyede bir aylık ek hesap faizi kesilir. Bu kesinti limit
// kontrolünden geçmez (banka faizi her durumda tahsil eder), bu yüzden
// paraCek yerine doğrudan bakiyeyiDegistir kullanılır.
double VadesizHesap::donemSonuIsle() {
    if (bakiye() >= 0.0) {
        return 0.0;
    }
    const double faiz = std::round(-bakiye() * kEkHesapAylikFaiz * 100.0) / 100.0;
    if (faiz <= 0.0) {
        return 0.0;
    }
    bakiyeyiDegistir(-faiz, IslemTuru::Ucret, "Ek hesap faizi");
    return -faiz;
}

std::string VadesizHesap::dosyaSatiri() const {
    std::ostringstream os;
    os.setf(std::ios::fixed);
    os.precision(2);
    os << "H|VADESIZ|" << ortakDosyaAlanlari() << '|' << ekHesapLimiti_;
    return os.str();
}

void VadesizHesap::yazdir(std::ostream& os) const {
    Hesap::yazdir(os);
    os << "  ek hesap limiti " << tlYaz(ekHesapLimiti_);
}
