// Yardimci.cpp
#include "Yardimci.h"
#include "Hatalar.h"

#include <iomanip>
#include <iostream>
#include <sstream>

bool zincirIzleme = false;

void izle(const std::string& mesaj) {
    if (zincirIzleme) {
        std::cout << "    [zincir] " << mesaj << '\n';
    }
}

std::string tlYaz(double tutar) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << tutar << " TL";
    return os.str();
}

namespace {
std::tm yerelZaman(std::time_t zaman) {
    std::tm parca{};
#ifdef _WIN32
    localtime_s(&parca, &zaman);
#else
    localtime_r(&zaman, &parca);
#endif
    return parca;
}
}

int saatBul(std::time_t zaman) {
    return yerelZaman(zaman).tm_hour;
}

std::string tarihYaz(std::time_t zaman) {
    const std::tm parca = yerelZaman(zaman);
    char tampon[32];
    std::strftime(tampon, sizeof(tampon), "%d.%m.%Y %H:%M", &parca);
    return tampon;
}

std::vector<std::string> satirBol(const std::string& satir, char ayirici) {
    std::vector<std::string> parcalar;
    std::string parca;
    std::istringstream akis(satir);
    while (std::getline(akis, parca, ayirici)) {
        parcalar.push_back(parca);
    }
    // "a|b|" gibi sonu boş alanla biten satırda getline son boş alanı vermez.
    if (!satir.empty() && satir.back() == ayirici) {
        parcalar.push_back("");
    }
    return parcalar;
}

std::string metinTemizle(const std::string& metin) {
    std::string sonuc;
    for (char c : metin) {
        if (c == '|' || c == '\n' || c == '\r') {
            sonuc += ' ';
        } else {
            sonuc += c;
        }
    }
    // Baştaki ve sondaki boşlukları at.
    const auto bas = sonuc.find_first_not_of(" \t");
    if (bas == std::string::npos) return "";
    const auto son = sonuc.find_last_not_of(" \t");
    return sonuc.substr(bas, son - bas + 1);
}

namespace {
// UTF-8'de devam baytları 10xxxxxx biçimindedir; onları saymayınca harf sayısı çıkar.
std::size_t harfSayisi(const std::string& metin) {
    std::size_t adet = 0;
    for (unsigned char c : metin) {
        if ((c & 0xC0) != 0x80) ++adet;
    }
    return adet;
}
}

std::string sola(const std::string& metin, std::size_t genislik) {
    const std::size_t n = harfSayisi(metin);
    return n >= genislik ? metin : metin + std::string(genislik - n, ' ');
}

std::string saga(const std::string& metin, std::size_t genislik) {
    const std::size_t n = harfSayisi(metin);
    return n >= genislik ? metin : std::string(genislik - n, ' ') + metin;
}

double dosyadanDouble(const std::string& alan) {
    try {
        std::size_t kullanilan = 0;
        double deger = std::stod(alan, &kullanilan);
        if (kullanilan != alan.size()) throw DosyaHatasi("sayı değil: " + alan);
        return deger;
    } catch (const std::logic_error&) {  // invalid_argument, out_of_range
        throw DosyaHatasi("sayı değil: " + alan);
    }
}

long long dosyadanTamsayi(const std::string& alan) {
    try {
        std::size_t kullanilan = 0;
        long long deger = std::stoll(alan, &kullanilan);
        if (kullanilan != alan.size()) throw DosyaHatasi("tamsayı değil: " + alan);
        return deger;
    } catch (const std::logic_error&) {
        throw DosyaHatasi("tamsayı değil: " + alan);
    }
}
