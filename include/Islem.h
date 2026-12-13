// Islem.h
// Islem: bir hesapta gerçekleşen tek bir para hareketi (yatırma, çekme,
// havale, faiz, ücret). Değer nesnesidir; kopyalanması ucuzdur.
#ifndef ISLEM_H
#define ISLEM_H

#include <ctime>
#include <ostream>
#include <string>

enum class IslemTuru {
    Acilis = 0,
    Yatirma = 1,
    Cekme = 2,
    GelenHavale = 3,
    GidenHavale = 4,
    Faiz = 5,
    Ucret = 6,
    IptalGiris = 7,  // geri alınan bir çıkışın hesaba dönüşü
    IptalCikis = 8   // geri alınan bir girişin hesaptan çıkışı
};

class Islem {
public:
    Islem();  // IslemGecmisi'nin new Islem[n] yapabilmesi için gerekli
    Islem(IslemTuru tur, double tutar, double sonrakiBakiye,
          const std::string& aciklama, std::time_t zaman = std::time(nullptr));

    IslemTuru tur() const { return tur_; }
    double tutar() const { return tutar_; }
    double sonrakiBakiye() const { return sonrakiBakiye_; }
    const std::string& aciklama() const { return aciklama_; }
    std::time_t zaman() const { return zaman_; }

    // Bakiyeyi azaltan işlem mi? (listede eksi işaretiyle gösterilir)
    bool bakiyeyiAzaltirMi() const;

    static std::string turAdi(IslemTuru tur);
    // Giden havale kaydının açıklaması. Risk kuralları alıcıyı bu metinden
    // tanıdığı için tek yerde üretilir.
    static std::string gidenHavaleAciklamasi(int hedefNo);

    // Dosya satırı: tur|tutar|sonrakiBakiye|zaman|aciklama
    std::string dosyaSatiri() const;
    static Islem dosyadanOku(const std::string& satir);

    bool operator==(const Islem& diger) const;
    friend std::ostream& operator<<(std::ostream& os, const Islem& islem);

private:
    IslemTuru tur_;
    double tutar_;
    double sonrakiBakiye_;
    std::string aciklama_;
    std::time_t zaman_;
};

#endif
