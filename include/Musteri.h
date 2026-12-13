// Musteri.h
// Musteri: bankada kaydı olan kişi. Kisi'den tek seviyeli kalıtımla türer,
// telefon ve kayıt tarihi bilgisini ekler. Hesaplar müşteriye T.C. numarası
// ile bağlanır (Banka sınıfı ilişkiyi kurar).
#ifndef MUSTERI_H
#define MUSTERI_H

#include "Kisi.h"

#include <ctime>
#include <string>

class Musteri : public Kisi {
public:
    Musteri(const std::string& tcNo, const std::string& ad, const std::string& soyad,
            const std::string& telefon, std::time_t kayitTarihi = std::time(nullptr));
    ~Musteri() override;

    const std::string& telefon() const { return telefon_; }
    std::time_t kayitTarihi() const { return kayitTarihi_; }
    void telefonGuncelle(const std::string& telefon);

    void yazdir(std::ostream& os) const override;

    // Dosya satırı: M|tc|ad|soyad|telefon|kayitTarihi
    std::string dosyaSatiri() const;
    static Musteri dosyadanOku(const std::string& satir);

private:
    std::string telefon_;
    std::time_t kayitTarihi_;
};

#endif
