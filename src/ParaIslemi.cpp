// ParaIslemi.cpp
#include "ParaIslemi.h"
#include "Yardimci.h"

namespace {
const char* const kYatirmaAciklamasi = "Para yatırma";
const char* const kCekmeAciklamasi = "Para çekme";
}

// ---- Yatırma

void YatirmaIslemi::uygula() {
    hesap_.paraYatir(tutar_, kYatirmaAciklamasi);
}

void YatirmaIslemi::geriAl() {
    hesap_.iptalCikisi(tutar_, kYatirmaAciklamasi);
}

std::string YatirmaIslemi::ozet() const {
    return "Hesap " + std::to_string(hesap_.hesapNo()) + ": " + tlYaz(tutar_) + " yatırma";
}

// ---- Çekme

void CekmeIslemi::uygula() {
    hesap_.paraCek(tutar_, kCekmeAciklamasi);
}

void CekmeIslemi::geriAl() {
    hesap_.iptalGirisi(tutar_, kCekmeAciklamasi);
}

std::string CekmeIslemi::ozet() const {
    return "Hesap " + std::to_string(hesap_.hesapNo()) + ": " + tlYaz(tutar_) + " çekme";
}

// ---- Havale

std::string HavaleIslemi::gelenAciklamasi() const {
    return "Hesap " + std::to_string(kaynak_.hesapNo()) + "'den havale";
}

// Önce kaynaktan çekilir. Çekim istisna fırlatırsa hedef hesaba hiç
// dokunulmamış olur; böylece yarım kalmış havale oluşmaz.
void HavaleIslemi::uygula() {
    kaynak_.paraCek(tutar_, Islem::gidenHavaleAciklamasi(hedef_.hesapNo()),
                    IslemTuru::GidenHavale);
    hedef_.paraYatir(tutar_, gelenAciklamasi(), IslemTuru::GelenHavale);
}

// Aynı mantık ters yönde: önce alıcıdan geri alınır, o başarısız olursa
// gönderene para eklenmez.
void HavaleIslemi::geriAl() {
    hedef_.iptalCikisi(tutar_, gelenAciklamasi());
    kaynak_.iptalGirisi(tutar_, Islem::gidenHavaleAciklamasi(hedef_.hesapNo()));
}

std::string HavaleIslemi::ozet() const {
    return "Hesap " + std::to_string(kaynak_.hesapNo()) + " -> " +
           std::to_string(hedef_.hesapNo()) + ": " + tlYaz(tutar_) + " havale";
}
