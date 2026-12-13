// EnflasyonHesabi.cpp
#include "EnflasyonHesabi.h"
#include "Hatalar.h"

#include <cmath>

namespace {
const double kYilGun = 365.0;
}

EnflasyonHesabi::EnflasyonHesabi(double yillikOran) : yillikOran_(yillikOran) {
    if (std::isnan(yillikOran) || yillikOran < 0.0) {
        throw GecersizGirdiHatasi("Enflasyon oranı negatif olamaz");
    }
}

// Fiyatlar her gün bir öncekinin üzerine arttığı için oran güne bölünmez,
// üs alınır: (1 + yıllık)^(gün/365) - 1
double EnflasyonHesabi::donemOrani(int gun) const {
    return std::pow(1.0 + yillikOran_, gun / kYilGun) - 1.0;
}

double EnflasyonHesabi::bugunkuDeger(double gelecekTutar, int gun) const {
    return gelecekTutar / (1.0 + donemOrani(gun));
}

double EnflasyonHesabi::gercekKazanc(double anapara, double faiz, int gun) const {
    return bugunkuDeger(anapara + faiz, gun) - anapara;
}

double EnflasyonHesabi::basabasOrani(double anapara, double faiz, int gun) {
    return std::pow(1.0 + faiz / anapara, kYilGun / gun) - 1.0;
}
