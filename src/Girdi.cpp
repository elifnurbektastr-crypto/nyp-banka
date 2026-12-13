// Girdi.cpp
#include "Girdi.h"

std::string satirOku(const std::string& soru) {
    std::cout << soru;
    std::string satir;
    if (!std::getline(std::cin, satir)) {
        throw GirdiSonuHatasi();
    }
    // Windows'ta yönlendirilmiş dosyadan okurken satır sonunda \r kalabilir.
    if (!satir.empty() && satir.back() == '\r') {
        satir.pop_back();
    }
    return satir;
}

bool onayAl(const std::string& soru) {
    while (true) {
        const std::string cevap = satirOku(soru + " (e/h): ");
        if (cevap == "e" || cevap == "E") return true;
        if (cevap == "h" || cevap == "H") return false;
        std::cout << "  ! 'e' ya da 'h' yazın.\n";
    }
}
