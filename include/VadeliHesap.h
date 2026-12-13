// VadeliHesap.h
// VadeliHesap: para belirli bir süre (vade) için yatırılır, vade dolmadan
// çekilemez. Vade sonunda dönem sonu işlemi faizi bakiyeye ekler ve aynı
// süreyle yeni bir vade başlatır. Vade içinde ek para yatırılabilir.
#ifndef VADELI_HESAP_H
#define VADELI_HESAP_H

#include "Hesap.h"

class VadeliHesap : public Hesap {
public:
    VadeliHesap(int hesapNo, const std::string& sahipTc, double yillikFaizOrani, int vadeGun,
                double bakiye = 0.0, std::time_t acilisTarihi = std::time(nullptr),
                std::time_t vadeBaslangici = std::time(nullptr));
    ~VadeliHesap() override;

    double yillikFaizOrani() const { return yillikFaizOrani_; }
    int vadeGun() const { return vadeGun_; }
    std::time_t vadeSonu() const;
    bool vadeDolduMu() const;
    int kalanGun() const;
    // Mevcut bakiyeyle vade sonunda eklenecek brüt faiz.
    double beklenenFaiz() const;

    void cekimKontrol(double tutar) const override;
    std::string hesapTuru() const override { return "Vadeli"; }
    double donemSonuIsle() override;
    std::string dosyaSatiri() const override;
    void yazdir(std::ostream& os) const override;

    // Basit faiz: anapara * yıllık oran * gün / 365, kuruşa yuvarlanmış.
    static double basitFaiz(double anapara, double yillikOran, int gun);

    // Bankanın sunduğu vade seçenekleri ve yıllık faiz oranları.
    static double faizOraniBul(int vadeGun);

private:
    double yillikFaizOrani_;
    int vadeGun_;
    std::time_t vadeBaslangici_;
};

#endif
