// RiskKurali.h
// Şüpheli işlem kuralları. Her kural ayrı bir sınıftır ve soyut RiskKurali
// sınıfından türer. Yeni bir kural eklemek için yeni bir alt sınıf yazıp
// RiskDenetcisi'nin kurucusunda listeye eklemek yeterlidir; para çekme ve
// havale kodu değişmez.
//
// Kurallar puan verir. Tek başına masum olan durumlar (ör. yeni bir alıcı)
// eşiği geçmez, birkaçı bir araya gelince (yeni alıcı + hesabı boşaltma)
// işlem şüpheli sayılır.
#ifndef RISK_KURALI_H
#define RISK_KURALI_H

#include "Hesap.h"

#include <ctime>
#include <string>

// Henüz yapılmamış, değerlendirilecek işlem. hedef == nullptr ise para çekme.
struct IslemTalebi {
    const Hesap& kaynak;
    const Hesap* hedef;
    double tutar;
    std::time_t zaman;
};

// Bir kuralın sonucu. puan == 0 ise kural bir sorun görmemiştir.
struct RiskBulgusu {
    int puan;
    std::string neden;
};

class RiskKurali {
public:
    virtual ~RiskKurali() = default;
    virtual RiskBulgusu degerlendir(const IslemTalebi& talep) const = 0;
};

// Tutar, hesabın önceki çıkışlarının ortalamasından çok yüksek.
class OlaganDisiTutarKurali : public RiskKurali {
public:
    RiskBulgusu degerlendir(const IslemTalebi& talep) const override;
};

// Başka birine ait bu hesaba daha önce hiç havale yapılmamış.
class YeniAliciKurali : public RiskKurali {
public:
    RiskBulgusu degerlendir(const IslemTalebi& talep) const override;
};

// Kısa süre içinde art arda para çıkışı.
class ArtArdaIslemKurali : public RiskKurali {
public:
    RiskBulgusu degerlendir(const IslemTalebi& talep) const override;
};

// Bakiyenin neredeyse tamamı tek işlemde çıkıyor.
class HesabiBosaltmaKurali : public RiskKurali {
public:
    RiskBulgusu degerlendir(const IslemTalebi& talep) const override;
};

// İşlem gece 00:00 ile 06:00 arasında yapılıyor.
class GeceSaatiKurali : public RiskKurali {
public:
    RiskBulgusu degerlendir(const IslemTalebi& talep) const override;
};

// Hesaba havaleyle gelen para kısa süre içinde geri çıkıyor. Dolandırıcılar
// parayı izini kaybettirmek için başkasının hesabından böyle geçirir.
class GelenParayiCikarmaKurali : public RiskKurali {
public:
    RiskBulgusu degerlendir(const IslemTalebi& talep) const override;
};

#endif
