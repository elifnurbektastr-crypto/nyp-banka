// Hesap.h
// Hesap: tüm banka hesaplarının soyut taban sınıfı. Ortak olan her şey
// (numara, sahip, bakiye, işlem geçmişi, yatırma/çekme akışı) burada; türe
// göre değişen kurallar (çekim koşulu, dönem sonu faizi, dosya biçimi) saf
// sanal ya da sanal fonksiyonlarla alt sınıflara bırakılmıştır.
//
// Kalıtım ağacı (hiyerarşik kalıtım: bir taban, birden çok alt sınıf):
//
//              Hesap (soyut)
//              /           \
//     VadesizHesap      VadeliHesap
//
// Hesap bir IslemGecmisi nesnesini üye olarak barındırır (has-a / containership).
#ifndef HESAP_H
#define HESAP_H

#include "Islem.h"
#include "IslemGecmisi.h"

#include <ctime>
#include <ostream>
#include <string>

class Hesap {
public:
    Hesap(int hesapNo, const std::string& sahipTc, double bakiye, std::time_t acilisTarihi);
    // Banka hesapları Hesap* olarak tutup siler. Yıkıcı sanal olmasaydı
    // "delete hesapPtr" sadece ~Hesap'ı çalıştırır, alt sınıfın yıkıcısı
    // hiç çağrılmazdı (tanımsız davranış).
    virtual ~Hesap();

    int hesapNo() const { return hesapNo_; }
    const std::string& sahipTc() const { return sahipTc_; }
    double bakiye() const { return bakiye_; }
    std::time_t acilisTarihi() const { return acilisTarihi_; }
    const IslemGecmisi& gecmis() const { return gecmis_; }

    // Tüm hesap türlerinde aynı işleyen akışlar (sanal değil). Türe özgü
    // kısımları aşağıdaki sanal fonksiyonları çağırarak öğrenirler.
    void paraYatir(double tutar, const std::string& aciklama,
                   IslemTuru tur = IslemTuru::Yatirma);
    void paraCek(double tutar, const std::string& aciklama,
                 IslemTuru tur = IslemTuru::Cekme);
    // Çekim yapılabilir mi? Yapılamıyorsa nedenini istisna olarak fırlatır,
    // bakiyeye dokunmaz.
    void cekimDogrula(double tutar) const;

    // Geri alma kayıtları. Vade kontrolü yapılmaz: yanlışlıkla vadeli hesaba
    // giden para da geri alınabilmelidir.
    void iptalGirisi(double tutar, const std::string& asilAciklama);
    void iptalCikisi(double tutar, const std::string& asilAciklama);

    // Çekilebilecek en yüksek tutar. Vadesiz hesapta ek hesap limiti eklenir.
    virtual double kullanilabilirBakiye() const;
    // Çekime engel bir durum varsa istisna fırlatır (vadeli hesapta vade).
    virtual void cekimKontrol(double tutar) const;

    // ---- Saf sanal fonksiyonlar: Hesap bu yüzden soyut, nesnesi oluşturulamaz.
    virtual std::string hesapTuru() const = 0;
    // Dönem sonu faiz/ücret işlemini uygular, bakiyeye etkisini döndürür.
    virtual double donemSonuIsle() = 0;
    // Kayıt dosyasındaki "H|..." satırı.
    virtual std::string dosyaSatiri() const = 0;

    // Listede tek satırlık özet; alt sınıflar türe özgü ayrıntı ekler.
    virtual void yazdir(std::ostream& os) const;

    // Dosyadan yükleme sırasında geçmiş işlemleri bakiyeye dokunmadan ekler.
    void kayitliIslemEkle(const Islem& islem);

    // Aynı numara aynı hesap demektir.
    bool operator==(const Hesap& diger) const { return hesapNo_ == diger.hesapNo_; }
    bool operator!=(const Hesap& diger) const { return !(*this == diger); }
    // Bakiyeye göre sıralama için.
    bool operator<(const Hesap& diger) const { return bakiye_ < diger.bakiye_; }

    static const double kEnYuksekTutar;

protected:
    // Bakiyeyi değiştiren tek yer; her değişiklik geçmişe de yazılır.
    // Alt sınıflar faiz/ücret kaydı için bunu kullanır.
    void bakiyeyiDegistir(double fark, IslemTuru tur, const std::string& aciklama);
    static void tutarDogrula(double tutar);
    std::string ortakDosyaAlanlari() const;  // no|tc|bakiye|acilis

private:
    int hesapNo_;
    std::string sahipTc_;
    double bakiye_;
    std::time_t acilisTarihi_;
    IslemGecmisi gecmis_;  // has-a: hesap kendi işlem geçmişine sahiptir
};

// Sanal yazdir() çağırır: Hesap& ile verilen nesne gerçek türüne göre yazılır.
std::ostream& operator<<(std::ostream& os, const Hesap& hesap);

#endif
