// Girdi.h
// Konsoldan güvenli girdi okuma. Program hiçbir zaman "cin >> sayi" ile
// doğrudan okumaz: kullanıcı harf yazarsa cin hata durumuna düşer ve menü
// sonsuz döngüye girer. Bunun yerine satırın tamamı okunur, sonra sayıya
// çevrilir; çevrilemezse istisna fırlatılır ve soru tekrar sorulur.
//
// sayiCevir ve sayiOku şablon (template) fonksiyonlardır: aynı kod int,
// long, double gibi her sayı türü için derleyici tarafından üretilir.
#ifndef GIRDI_H
#define GIRDI_H

#include "Hatalar.h"

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>

// Bir satır okur. Girdi akışı kapanmışsa GirdiSonuHatasi fırlatır.
std::string satirOku(const std::string& soru);

// Metni T türünde bir sayıya çevirir; başarısızsa GecersizGirdiHatasi.
template <typename T>
T sayiCevir(std::string metin) {
    static_assert(std::is_arithmetic<T>::value, "sayiCevir sadece sayı türleriyle kullanılır");
    // Ondalık sayılarda Türkçe alışkanlık olan virgülü de kabul et: 12,50
    if (std::is_floating_point<T>::value) {
        for (char& c : metin) {
            if (c == ',') c = '.';
        }
    }
    std::istringstream akis(metin);
    T deger{};
    akis >> deger;
    // Okuma başarısızsa ya da sayının arkasında başka karakter kaldıysa
    // ("12abc" gibi) girdi geçersizdir.
    if (akis.fail() || !(akis >> std::ws).eof()) {
        throw GecersizGirdiHatasi("'" + metin + "' geçerli bir sayı değil");
    }
    return deger;
}

// Geçerli ve [enAz, enCok] aralığında bir sayı girilene kadar sorar.
// Hatalı girdide hata mesajını yazar ve soruyu tekrarlar; program çökmez.
template <typename T>
T sayiOku(const std::string& soru, T enAz, T enCok) {
    while (true) {
        try {
            const T deger = sayiCevir<T>(satirOku(soru));
            if (deger < enAz || deger > enCok) {
                std::ostringstream mesaj;
                if (std::is_floating_point<T>::value) {
                    mesaj.setf(std::ios::fixed);
                    mesaj.precision(2);
                }
                mesaj << "Değer " << enAz << " ile " << enCok << " arasında olmalı";
                throw GecersizGirdiHatasi(mesaj.str());
            }
            return deger;
        } catch (const GecersizGirdiHatasi& hata) {
            std::cout << "  ! " << hata.what() << ". Tekrar deneyin.\n";
        }
        // GirdiSonuHatasi burada yakalanmaz, çağırana iletilir.
    }
}

// Evet/hayır sorusu (e/h).
bool onayAl(const std::string& soru);

#endif
