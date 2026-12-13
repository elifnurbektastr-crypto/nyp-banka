// Uygulama.h
// Uygulama: konsol menüsü. Kullanıcıdan girdiyi alır, Banka'yı çağırır ve
// sonucu ya da hatayı ekrana yazar. Banka nesnesini üye olarak barındırır
// (has-a). İş kuralları burada değil Banka ve Hesap sınıflarındadır.
#ifndef UYGULAMA_H
#define UYGULAMA_H

#include "Banka.h"

#include <string>
#include <vector>

class Uygulama {
public:
    explicit Uygulama(const std::string& dosyaYolu);
    void calistir();

private:
    void menuYazdir() const;
    // Seçilen menü işlemini çalıştırır; çıkış seçildiyse false döndürür.
    bool secimiIsle(int secim);

    void musteriEkle();
    void musterileriListele() const;
    void musteriAra() const;
    void musteriSil();
    void hesapAc();
    void hesaplariListele() const;
    void hesapAra() const;
    void paraYatir();
    void paraCek();
    void havale();
    void hesapHareketleri() const;
    void hesapKapat();
    void donemSonu();
    void kaydet();
    void zincirGosterimi() const;
    void gercekKazanc() const;
    void sonIslemiGeriAl();

    // İşlem şüpheliyse nedenlerini yazıp onay ister. İşleme devam
    // edilecekse true döndürür.
    bool riskOnayi(const RiskRaporu& rapor) const;

    std::string tcSor() const;
    int hesapNoSor(const std::string& soru = "Hesap no: ") const;
    double tutarSor(const std::string& soru = "Tutar (TL): ") const;
    void hesapTablosu(const std::vector<const Hesap*>& liste) const;

    Banka banka_;
    bool degisiklikVar_;
};

#endif
