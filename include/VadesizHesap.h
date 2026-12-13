// VadesizHesap.h
// VadesizHesap: istenildiği an para yatırılıp çekilebilen hesap. İsteğe bağlı
// ek hesap (kredili mevduat) limiti vardır: bakiye bu limit kadar eksiye
// düşebilir. Dönem sonunda eksi bakiye için ek hesap faizi kesilir.
#ifndef VADESIZ_HESAP_H
#define VADESIZ_HESAP_H

#include "Hesap.h"

class VadesizHesap : public Hesap {
public:
    VadesizHesap(int hesapNo, const std::string& sahipTc, double ekHesapLimiti,
                 double bakiye = 0.0, std::time_t acilisTarihi = std::time(nullptr));
    ~VadesizHesap() override;

    double ekHesapLimiti() const { return ekHesapLimiti_; }

    double kullanilabilirBakiye() const override;
    std::string hesapTuru() const override { return "Vadesiz"; }
    double donemSonuIsle() override;
    std::string dosyaSatiri() const override;
    void yazdir(std::ostream& os) const override;

    // Eksi bakiyeye uygulanan aylık ek hesap faizi.
    static const double kEkHesapAylikFaiz;
    static const double kEnYuksekLimit;

private:
    double ekHesapLimiti_;
};

#endif
