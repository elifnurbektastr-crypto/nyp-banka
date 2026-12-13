// IslemGecmisi.cpp
#include "IslemGecmisi.h"

#include <stdexcept>
#include <string>

IslemGecmisi::IslemGecmisi(std::size_t baslangicKapasitesi)
    : dizi_(nullptr), adet_(0), kapasite_(baslangicKapasitesi > 0 ? baslangicKapasitesi : 1) {
    dizi_ = new Islem[kapasite_];
}

// Kopya kurucu: yeni bir dizi ayrılır ve elemanlar tek tek kopyalanır.
// Varsayılan (yüzeysel) kopya sadece dizi_ işaretçisini kopyalardı; iki nesne
// aynı belleği gösterir, ikisinin yıkıcısı da delete[] çağırırdı (çift silme).
IslemGecmisi::IslemGecmisi(const IslemGecmisi& diger)
    : dizi_(new Islem[diger.kapasite_]), adet_(diger.adet_), kapasite_(diger.kapasite_) {
    for (std::size_t i = 0; i < adet_; ++i) {
        dizi_[i] = diger.dizi_[i];
    }
}

// Atama operatörü:
//  1) kendine atama (a = a) kontrolü,
//  2) önce yeni bellek ayrılır ve doldurulur; new hata verirse nesne bozulmaz,
//  3) sonra eski bellek bırakılır,
//  4) zincirleme atama (a = b = c) için *this döndürülür.
IslemGecmisi& IslemGecmisi::operator=(const IslemGecmisi& diger) {
    if (this == &diger) {
        return *this;
    }
    Islem* yeniDizi = new Islem[diger.kapasite_];
    for (std::size_t i = 0; i < diger.adet_; ++i) {
        yeniDizi[i] = diger.dizi_[i];
    }
    delete[] dizi_;
    dizi_ = yeniDizi;
    adet_ = diger.adet_;
    kapasite_ = diger.kapasite_;
    return *this;
}

IslemGecmisi::~IslemGecmisi() {
    delete[] dizi_;
}

void IslemGecmisi::ekle(const Islem& islem) {
    if (adet_ == kapasite_) {
        kapasiteyiArtir();
    }
    dizi_[adet_++] = islem;
}

const Islem& IslemGecmisi::operator[](std::size_t indeks) const {
    if (indeks >= adet_) {
        throw std::out_of_range("İşlem indeksi geçersiz: " + std::to_string(indeks));
    }
    return dizi_[indeks];
}

// Dizi dolunca kapasite iki katına çıkarılır (vector'ün yaptığı gibi), böylece
// n ekleme toplamda O(n) kopya maliyetiyle yapılır.
void IslemGecmisi::kapasiteyiArtir() {
    const std::size_t yeniKapasite = kapasite_ * 2;
    Islem* yeniDizi = new Islem[yeniKapasite];
    for (std::size_t i = 0; i < adet_; ++i) {
        yeniDizi[i] = dizi_[i];
    }
    delete[] dizi_;
    dizi_ = yeniDizi;
    kapasite_ = yeniKapasite;
}
