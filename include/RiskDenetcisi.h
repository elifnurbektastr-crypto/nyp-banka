// RiskDenetcisi.h
// RiskDenetcisi: tüm risk kurallarını bir listede tutar, bir işlemi sırayla
// hepsinden geçirir ve puanları toplar. Kuralların ne yaptığını bilmez;
// sadece RiskKurali arayüzünü kullanır (çalışma zamanı polimorfizmi).
#ifndef RISK_DENETCISI_H
#define RISK_DENETCISI_H

#include "RiskKurali.h"

#include <memory>
#include <string>
#include <vector>

struct RiskRaporu {
    int puan = 0;
    std::vector<std::string> nedenler;
    bool supheliMi() const;
};

class RiskDenetcisi {
public:
    RiskDenetcisi();
    RiskRaporu degerlendir(const IslemTalebi& talep) const;

    static const int kSupheEsigi;

private:
    // unique_ptr: denetçi yok edilince kurallar kendiliğinden silinir, elle
    // delete yazmak gerekmez.
    std::vector<std::unique_ptr<RiskKurali>> kurallar_;
};

#endif
