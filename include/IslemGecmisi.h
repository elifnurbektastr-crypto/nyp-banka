// IslemGecmisi.h
// Bir hesabın işlem kayıtlarını heap üzerinde, büyüyebilen bir dizide tutar.
// Ham işaretçiyle dinamik bellek tuttuğu için Rule of Three uygulanır:
// kopya kurucu, kopya atama operatörü ve yıkıcı birlikte yazılmıştır;
// böylece iki hesap aynı diziyi paylaşmaz (derin kopya).
//
// Not: std::vector<Islem> aynı işi kendisi yapardı. Burada dizi bilerek elle
// yönetiliyor çünkü ödevde derin kopyalamanın gösterilmesi isteniyor.
#ifndef ISLEM_GECMISI_H
#define ISLEM_GECMISI_H

#include "Islem.h"

#include <cstddef>

class IslemGecmisi {
public:
    explicit IslemGecmisi(std::size_t baslangicKapasitesi = 4);
    IslemGecmisi(const IslemGecmisi& diger);             // derin kopya
    IslemGecmisi& operator=(const IslemGecmisi& diger);  // derin kopya ile atama
    ~IslemGecmisi();

    void ekle(const Islem& islem);
    std::size_t boyut() const { return adet_; }
    bool bosMu() const { return adet_ == 0; }

    // Sınır denetimli erişim; geçersiz indekste std::out_of_range fırlatır.
    const Islem& operator[](std::size_t indeks) const;

private:
    void kapasiteyiArtir();

    Islem* dizi_;
    std::size_t adet_;
    std::size_t kapasite_;
};

#endif
