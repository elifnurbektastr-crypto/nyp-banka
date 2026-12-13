// Hatalar.h
// Uygulamaya özel istisna sınıfları. Hepsi BankaHatasi'ndan türer; böylece
// menü döngüsü tek bir catch (const BankaHatasi&) ile hepsini yakalayabilir,
// gerektiğinde özel türler ayrı ayrı da ele alınabilir.
#ifndef HATALAR_H
#define HATALAR_H

#include <stdexcept>
#include <string>

// Tüm banka hatalarının taban sınıfı.
class BankaHatasi : public std::runtime_error {
public:
    explicit BankaHatasi(const std::string& mesaj) : std::runtime_error(mesaj) {}
};

// Çekilmek istenen tutar kullanılabilir bakiyeyi aşınca fırlatılır.
class YetersizBakiyeHatasi : public BankaHatasi {
public:
    YetersizBakiyeHatasi(double istenen, double kullanilabilir);
    double istenen() const { return istenen_; }
    double kullanilabilir() const { return kullanilabilir_; }
private:
    double istenen_;
    double kullanilabilir_;
};

// Sıfır, negatif ya da makul olmayan bir tutar girildiğinde fırlatılır.
class GecersizTutarHatasi : public BankaHatasi {
public:
    explicit GecersizTutarHatasi(double tutar);
};

// Hesap ya da müşteri kayıtlarda yoksa fırlatılır.
class KayitBulunamadiHatasi : public BankaHatasi {
public:
    explicit KayitBulunamadiHatasi(const std::string& mesaj) : BankaHatasi(mesaj) {}
};

// Vadeli hesaptan vade dolmadan para çekilmek istenirse fırlatılır.
class VadeDolmadiHatasi : public BankaHatasi {
public:
    explicit VadeDolmadiHatasi(int kalanGun);
};

// Kullanıcı sayı beklenen bir alana başka bir şey yazarsa fırlatılır.
class GecersizGirdiHatasi : public BankaHatasi {
public:
    explicit GecersizGirdiHatasi(const std::string& mesaj) : BankaHatasi(mesaj) {}
};

// Girdi akışı kapandığında (Ctrl+Z / dosya sonu) fırlatılır; program verileri
// kaydedip düzgünce kapanır.
class GirdiSonuHatasi : public BankaHatasi {
public:
    GirdiSonuHatasi() : BankaHatasi("Girdi akışı kapandı") {}
};

// Veri dosyası açılamazsa ya da bir satırı bozuksa fırlatılır.
class DosyaHatasi : public BankaHatasi {
public:
    explicit DosyaHatasi(const std::string& mesaj) : BankaHatasi(mesaj) {}
};

#endif
