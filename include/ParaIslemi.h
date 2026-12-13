// ParaIslemi.h
// Geri alınabilen para işlemleri. Yapılan her işlem bir nesne olarak
// saklanır; nesne hem işlemi uygulamayı hem de tersini yapmayı bilir
// (tasarım kalıbı olarak adı "Command"). Banka son nesneye geriAl() der,
// işlemin türünü bilmesi gerekmez.
//
// Geri alma geçmişten kayıt silmez, ters kayıt ekler. Gerçek bankacılıkta da
// hareketler silinmez, iptal kaydıyla düzeltilir.
#ifndef PARA_ISLEMI_H
#define PARA_ISLEMI_H

#include "Hesap.h"

#include <string>

class ParaIslemi {
public:
    virtual ~ParaIslemi() = default;
    virtual void uygula() = 0;
    virtual void geriAl() = 0;
    virtual std::string ozet() const = 0;
};

class YatirmaIslemi : public ParaIslemi {
public:
    YatirmaIslemi(Hesap& hesap, double tutar) : hesap_(hesap), tutar_(tutar) {}
    void uygula() override;
    void geriAl() override;
    std::string ozet() const override;

private:
    Hesap& hesap_;  // sahibi Banka; hesap kapanınca Banka bu nesneleri de siler
    double tutar_;
};

class CekmeIslemi : public ParaIslemi {
public:
    CekmeIslemi(Hesap& hesap, double tutar) : hesap_(hesap), tutar_(tutar) {}
    void uygula() override;
    void geriAl() override;
    std::string ozet() const override;

private:
    Hesap& hesap_;
    double tutar_;
};

class HavaleIslemi : public ParaIslemi {
public:
    HavaleIslemi(Hesap& kaynak, Hesap& hedef, double tutar)
        : kaynak_(kaynak), hedef_(hedef), tutar_(tutar) {}
    void uygula() override;
    void geriAl() override;
    std::string ozet() const override;

private:
    std::string gelenAciklamasi() const;

    Hesap& kaynak_;
    Hesap& hedef_;
    double tutar_;
};

#endif
