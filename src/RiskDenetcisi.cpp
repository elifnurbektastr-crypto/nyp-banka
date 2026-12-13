// RiskDenetcisi.cpp
#include "RiskDenetcisi.h"

const int RiskDenetcisi::kSupheEsigi = 50;

bool RiskRaporu::supheliMi() const {
    return puan >= RiskDenetcisi::kSupheEsigi;
}

// Yeni kural eklemek için tek değişecek yer burası.
RiskDenetcisi::RiskDenetcisi() {
    kurallar_.push_back(std::make_unique<OlaganDisiTutarKurali>());
    kurallar_.push_back(std::make_unique<YeniAliciKurali>());
    kurallar_.push_back(std::make_unique<ArtArdaIslemKurali>());
    kurallar_.push_back(std::make_unique<HesabiBosaltmaKurali>());
    kurallar_.push_back(std::make_unique<GeceSaatiKurali>());
    kurallar_.push_back(std::make_unique<GelenParayiCikarmaKurali>());
}

RiskRaporu RiskDenetcisi::degerlendir(const IslemTalebi& talep) const {
    RiskRaporu rapor;
    for (const auto& kural : kurallar_) {
        const RiskBulgusu bulgu = kural->degerlendir(talep);  // sanal çağrı
        if (bulgu.puan > 0) {
            rapor.puan += bulgu.puan;
            rapor.nedenler.push_back(bulgu.neden);
        }
    }
    return rapor;
}
