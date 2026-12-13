// Islem.cpp
#include "Islem.h"
#include "Hatalar.h"
#include "Yardimci.h"

#include <iomanip>
#include <sstream>

Islem::Islem()
    : tur_(IslemTuru::Acilis), tutar_(0.0), sonrakiBakiye_(0.0), zaman_(0) {}

Islem::Islem(IslemTuru tur, double tutar, double sonrakiBakiye,
             const std::string& aciklama, std::time_t zaman)
    : tur_(tur),
      tutar_(tutar),
      sonrakiBakiye_(sonrakiBakiye),
      aciklama_(metinTemizle(aciklama)),
      zaman_(zaman) {}

bool Islem::bakiyeyiAzaltirMi() const {
    return tur_ == IslemTuru::Cekme || tur_ == IslemTuru::GidenHavale ||
           tur_ == IslemTuru::Ucret || tur_ == IslemTuru::IptalCikis;
}

std::string Islem::gidenHavaleAciklamasi(int hedefNo) {
    return "Hesap " + std::to_string(hedefNo) + "'e havale";
}

std::string Islem::turAdi(IslemTuru tur) {
    switch (tur) {
        case IslemTuru::Acilis:      return "Açılış";
        case IslemTuru::Yatirma:     return "Yatırma";
        case IslemTuru::Cekme:       return "Çekme";
        case IslemTuru::GelenHavale: return "Gelen havale";
        case IslemTuru::GidenHavale: return "Giden havale";
        case IslemTuru::Faiz:        return "Faiz";
        case IslemTuru::Ucret:       return "Ücret/Faiz kesintisi";
        case IslemTuru::IptalGiris:
        case IslemTuru::IptalCikis:  return "Geri alma";
    }
    return "?";
}

std::string Islem::dosyaSatiri() const {
    std::ostringstream os;
    os << static_cast<int>(tur_) << '|' << std::fixed << std::setprecision(2)
       << tutar_ << '|' << sonrakiBakiye_ << '|'
       << static_cast<long long>(zaman_) << '|' << aciklama_;
    return os.str();
}

Islem Islem::dosyadanOku(const std::string& satir) {
    const auto alan = satirBol(satir);
    if (alan.size() != 5) {
        throw DosyaHatasi("işlem satırında 5 alan bekleniyordu: " + satir);
    }
    const long long turKodu = dosyadanTamsayi(alan[0]);
    if (turKodu < 0 || turKodu > static_cast<int>(IslemTuru::IptalCikis)) {
        throw DosyaHatasi("bilinmeyen işlem türü: " + alan[0]);
    }
    return Islem(static_cast<IslemTuru>(turKodu), dosyadanDouble(alan[1]),
                 dosyadanDouble(alan[2]), alan[4],
                 static_cast<std::time_t>(dosyadanTamsayi(alan[3])));
}

bool Islem::operator==(const Islem& diger) const {
    return tur_ == diger.tur_ && zaman_ == diger.zaman_ &&
           tutar_ == diger.tutar_ && aciklama_ == diger.aciklama_;
}

// Örnek çıktı:
// 10.12.2026 14:05  Çekme                 -250.00 TL  bakiye 750.00 TL  ATM
std::ostream& operator<<(std::ostream& os, const Islem& islem) {
    std::string tutarMetni = (islem.bakiyeyiAzaltirMi() ? "-" : "+") +
                             tlYaz(islem.tutar_);
    os << tarihYaz(islem.zaman_) << "  " << sola(Islem::turAdi(islem.tur_), 21)
       << saga(tutarMetni, 16) << "  bakiye " << tlYaz(islem.sonrakiBakiye_);
    if (!islem.aciklama_.empty()) os << "  " << islem.aciklama_;
    return os;
}
