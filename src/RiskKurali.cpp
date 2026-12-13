// RiskKurali.cpp
// Puanlar ve sınırlar aşağıdaki sabitlerdedir; kuralların hassasiyeti
// buradan ayarlanır.
#include "RiskKurali.h"
#include "Yardimci.h"

#include <cmath>
#include <vector>

namespace {
const std::size_t kEnAzOrnek = 3;       // ortalama için gereken işlem sayısı
const double kOlaganDisiKat = 5.0;      // ortalamanın kaç katı olağan dışı
const int kArtArdaSayi = 3;             // bu kadar çıkıştan sonra yenisi şüpheli
const int kArtArdaDakika = 10;
const double kBosaltmaOrani = 0.90;
const double kBosaltmaEnAzTutar = 1000.0;  // küçük bakiyelerde uyarma
const int kGeceBitisSaati = 6;
const int kGelenParaDakika = 30;           // gelen para bu süre "yeni" sayılır
const double kGelenParaOrani = 0.80;       // gelenin bu kadarı çıkarsa şüpheli
const double kGelenParaEnAzTutar = 1000.0;  // küçük havalelerde uyarma

const RiskBulgusu kSorunYok{0, ""};

// Müşterinin kendi yaptığı, sonradan geri alınmamış para çıkışları. Banka
// kesintileri (Ucret) müşterinin davranışı olmadığı için sayılmaz.
// Geri alma her zaman en son işlemden başladığı için bir çıkışın iptali,
// listedeki son çıkışın iptalidir.
std::vector<Islem> gecerliCikislar(const IslemGecmisi& gecmis) {
    std::vector<Islem> cikislar;
    for (std::size_t i = 0; i < gecmis.boyut(); ++i) {
        const Islem& islem = gecmis[i];
        if (islem.tur() == IslemTuru::Cekme || islem.tur() == IslemTuru::GidenHavale) {
            cikislar.push_back(islem);
        } else if (islem.tur() == IslemTuru::IptalGiris && !cikislar.empty()) {
            cikislar.pop_back();
        }
    }
    return cikislar;
}
}

RiskBulgusu OlaganDisiTutarKurali::degerlendir(const IslemTalebi& talep) const {
    const auto cikislar = gecerliCikislar(talep.kaynak.gecmis());
    if (cikislar.size() < kEnAzOrnek) return kSorunYok;  // karşılaştıracak veri yok

    double toplam = 0.0;
    for (const Islem& islem : cikislar) toplam += islem.tutar();
    const double ortalama = toplam / static_cast<double>(cikislar.size());
    const double kat = talep.tutar / ortalama;
    if (kat < kOlaganDisiKat) return kSorunYok;
    return {50, "Tutar, bu hesabın ortalama işleminin (" + tlYaz(ortalama) + ") yaklaşık " +
                    std::to_string(std::llround(kat)) + " katı"};
}

RiskBulgusu YeniAliciKurali::degerlendir(const IslemTalebi& talep) const {
    if (talep.hedef == nullptr) return kSorunYok;
    // Kişinin kendi hesapları arasındaki aktarım riskli değildir.
    if (talep.hedef->sahipTc() == talep.kaynak.sahipTc()) return kSorunYok;

    const std::string aranan = Islem::gidenHavaleAciklamasi(talep.hedef->hesapNo());
    for (const Islem& islem : gecerliCikislar(talep.kaynak.gecmis())) {
        if (islem.tur() == IslemTuru::GidenHavale && islem.aciklama() == aranan) {
            return kSorunYok;
        }
    }
    return {10, "Bu alıcıya ilk kez para gönderiliyor"};
}

RiskBulgusu ArtArdaIslemKurali::degerlendir(const IslemTalebi& talep) const {
    int adet = 0;
    for (const Islem& islem : gecerliCikislar(talep.kaynak.gecmis())) {
        if (std::difftime(talep.zaman, islem.zaman()) <= kArtArdaDakika * 60.0) ++adet;
    }
    if (adet < kArtArdaSayi) return kSorunYok;
    return {50, "Son " + std::to_string(kArtArdaDakika) + " dakikada bu hesaptan zaten " +
                    std::to_string(adet) + " kez para çıktı"};
}

RiskBulgusu HesabiBosaltmaKurali::degerlendir(const IslemTalebi& talep) const {
    const double bakiye = talep.kaynak.bakiye();
    if (talep.tutar < kBosaltmaEnAzTutar || talep.tutar < bakiye * kBosaltmaOrani) {
        return kSorunYok;
    }
    return {40, "İşlem hesaptaki paranın neredeyse tamamını ya da fazlasını çıkarıyor"};
}

RiskBulgusu GeceSaatiKurali::degerlendir(const IslemTalebi& talep) const {
    if (saatBul(talep.zaman) >= kGeceBitisSaati) return kSorunYok;
    return {15, "İşlem gece saatinde yapılıyor (" + tarihYaz(talep.zaman) + ")"};
}

RiskBulgusu GelenParayiCikarmaKurali::degerlendir(const IslemTalebi& talep) const {
    // 1) Hesaba giren paraları topla; geri alınan girişi listeden çıkar.
    std::vector<Islem> girisler;
    const IslemGecmisi& gecmis = talep.kaynak.gecmis();
    for (std::size_t i = 0; i < gecmis.boyut(); ++i) {
        const Islem& islem = gecmis[i];
        if (islem.tur() == IslemTuru::GelenHavale || islem.tur() == IslemTuru::Yatirma) {
            girisler.push_back(islem);
        } else if (islem.tur() == IslemTuru::IptalCikis && !girisler.empty()) {
            girisler.pop_back();
        }
    }

    // 2) Son dakikalarda havaleyle gelenlerin toplamını bul. Kişinin kendi
    //    yatırdığı para şüpheli değildir, sayılmaz.
    double yeniGelen = 0.0;
    for (const Islem& islem : girisler) {
        const double gecenSaniye = std::difftime(talep.zaman, islem.zaman());
        if (islem.tur() == IslemTuru::GelenHavale && gecenSaniye <= kGelenParaDakika * 60.0) {
            yeniGelen += islem.tutar();
        }
    }

    // 3) Gelen para büyükse ve çoğu hemen çıkıyorsa puan ver.
    if (yeniGelen < kGelenParaEnAzTutar || talep.tutar < yeniGelen * kGelenParaOrani) {
        return kSorunYok;
    }
    return {40, "Son " + std::to_string(kGelenParaDakika) + " dakikada havaleyle gelen " +
                    tlYaz(yeniGelen) + " hemen çıkarılıyor"};
}
