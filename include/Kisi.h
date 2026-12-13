// Kisi.h
// Kisi: adı, soyadı ve T.C. kimlik numarası olan herhangi bir gerçek kişi.
// Musteri bu sınıftan tek seviyeli kalıtımla türer. İleride Personel gibi
// başka bir sınıf da aynı tabanı kullanabilir.
#ifndef KISI_H
#define KISI_H

#include <ostream>
#include <string>

class Kisi {
public:
    Kisi(const std::string& tcNo, const std::string& ad, const std::string& soyad);
    // Türeyen sınıflar Kisi* üzerinden silinebileceği için sanal yıkıcı.
    virtual ~Kisi();

    const std::string& tcNo() const { return tcNo_; }
    const std::string& ad() const { return ad_; }
    const std::string& soyad() const { return soyad_; }
    std::string tamAd() const;

    void adSoyadGuncelle(const std::string& ad, const std::string& soyad);

    // Türeyen sınıf kendi bilgilerini ekleyerek ezer.
    virtual void yazdir(std::ostream& os) const;

    // T.C. kimlik numarası doğrulaması: 11 hane, ilk hane 0 değil ve resmi
    // algoritmadaki iki kontrol hanesi tutmalı.
    static bool tcGecerliMi(const std::string& tcNo);

    bool operator==(const Kisi& diger) const { return tcNo_ == diger.tcNo_; }

private:
    std::string tcNo_;
    std::string ad_;
    std::string soyad_;
};

std::ostream& operator<<(std::ostream& os, const Kisi& kisi);

#endif
