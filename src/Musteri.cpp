// Musteri.cpp
#include "Musteri.h"
#include "Hatalar.h"
#include "Yardimci.h"

#include <cctype>

// Önce taban sınıf (Kisi) kurulur, sonra Musteri'nin kendi alanları.
// Yıkımda sıra terstir: önce ~Musteri, sonra ~Kisi.
Musteri::Musteri(const std::string& tcNo, const std::string& ad, const std::string& soyad,
                 const std::string& telefon, std::time_t kayitTarihi)
    : Kisi(tcNo, ad, soyad), kayitTarihi_(kayitTarihi) {
    telefonGuncelle(telefon);
    izle("Musteri kurucusu (" + tamAd() + ")");
}

Musteri::~Musteri() {
    izle("Musteri yıkıcısı (" + tamAd() + ")");
}

// Telefon isteğe bağlıdır; girildiyse sadece rakam, boşluk ve + içerebilir
// ve en az 10 rakam olmalıdır.
void Musteri::telefonGuncelle(const std::string& telefon) {
    const std::string temiz = metinTemizle(telefon);
    int rakam = 0;
    for (char c : temiz) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            ++rakam;
        } else if (c != ' ' && c != '+') {
            throw GecersizGirdiHatasi("Telefon numarasında geçersiz karakter: " + temiz);
        }
    }
    if (!temiz.empty() && rakam < 10) {
        throw GecersizGirdiHatasi("Telefon numarası en az 10 haneli olmalı");
    }
    this->telefon_ = temiz;
}

void Musteri::yazdir(std::ostream& os) const {
    Kisi::yazdir(os);  // taban sınıfın çıktısını tekrar yazmadan kullan
    os << "  tel: " << (telefon_.empty() ? "-" : telefon_)
       << "  kayıt: " << tarihYaz(kayitTarihi_);
}

std::string Musteri::dosyaSatiri() const {
    return "M|" + tcNo() + "|" + ad() + "|" + soyad() + "|" + telefon_ + "|" +
           std::to_string(static_cast<long long>(kayitTarihi_));
}

Musteri Musteri::dosyadanOku(const std::string& satir) {
    const auto alan = satirBol(satir);
    if (alan.size() != 6 || alan[0] != "M") {
        throw DosyaHatasi("müşteri satırı hatalı: " + satir);
    }
    return Musteri(alan[1], alan[2], alan[3], alan[4],
                   static_cast<std::time_t>(dosyadanTamsayi(alan[5])));
}
