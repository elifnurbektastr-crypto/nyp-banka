// Banka.h
// Banka: müşterileri ve hesapları bir arada yöneten sınıf. Menü sadece bu
// sınıfla konuşur; doğrulama, arama, havale ve dosya işlemleri burada.
//
// Sahiplik:
//  - musteriler_ müşterileri değer olarak tutar (std::vector<Musteri>).
//  - hesaplar_ hesapları Hesap* olarak tutar, çünkü farklı türdeki hesaplar
//    aynı kapta ancak taban sınıf işaretçisiyle durabilir. Nesneleri Banka
//    oluşturur ve yıkıcısında siler; Hesap'ın sanal yıkıcısı sayesinde her
//    nesnenin doğru (alt sınıf) yıkıcısı çalışır.
#ifndef BANKA_H
#define BANKA_H

#include "Hesap.h"
#include "Musteri.h"
#include "ParaIslemi.h"
#include "RiskDenetcisi.h"

#include <memory>
#include <string>
#include <vector>

class Banka {
public:
    explicit Banka(const std::string& dosyaYolu);
    ~Banka();

    // Banka ham işaretçilerin sahibi. Kopyalanırsa iki nesne aynı hesapları
    // silmeye çalışırdı; bu yüzden kopyalama bilerek kapatıldı.
    Banka(const Banka&) = delete;
    Banka& operator=(const Banka&) = delete;

    // ---- Müşteri işlemleri
    void musteriEkle(const Musteri& musteri);
    void musteriSil(const std::string& tcNo);
    const Musteri& musteriBul(const std::string& tcNo) const;
    std::vector<const Musteri*> musteriAra(const std::string& aranan) const;
    const std::vector<Musteri>& musteriler() const { return musteriler_; }

    // ---- Hesap işlemleri
    int vadesizHesapAc(const std::string& tcNo, double acilisTutari, double ekHesapLimiti);
    int vadeliHesapAc(const std::string& tcNo, double anapara, int vadeGun);
    void hesapKapat(int hesapNo);
    const Hesap& hesapBul(int hesapNo) const;

    void paraYatir(int hesapNo, double tutar);
    void paraCek(int hesapNo, double tutar);
    void havale(int kaynakNo, int hedefNo, double tutar);

    // İşlemi yapmadan risk kurallarından geçirir. Zaten yapılamayacak bir
    // işlemse (ör. yetersiz bakiye) ilgili istisnayı fırlatır.
    RiskRaporu cekimRiski(int hesapNo, double tutar) const;
    RiskRaporu havaleRiski(int kaynakNo, int hedefNo, double tutar) const;

    // Son yatırma, çekme ya da havaleyi geri alma. Liste sadece program açık
    // olduğu sürece tutulur; dönem sonu işlemi ve hesap kapatma listeyi sıfırlar.
    bool geriAlinabilirMi() const { return !yapilanlar_.empty(); }
    std::string sonIslemOzeti() const;
    void sonIslemiGeriAl();

    // Tüm hesaplarda dönem sonu işlemini çalıştırır; her değişiklik için
    // okunabilir bir satır döndürür.
    std::vector<std::string> donemSonuIsle();

    // Koşulu sağlayan hesapları döndürür. Şablon üye fonksiyon: koşul olarak
    // lambda, fonksiyon ya da fonksiyon nesnesi verilebilir.
    template <typename Kosul>
    std::vector<const Hesap*> hesapFiltrele(Kosul kosul) const {
        std::vector<const Hesap*> sonuc;
        for (const Hesap* h : hesaplar_) {
            if (kosul(*h)) sonuc.push_back(h);
        }
        return sonuc;
    }

    std::vector<const Hesap*> tumHesaplar() const;
    std::vector<const Hesap*> musterininHesaplari(const std::string& tcNo) const;
    double toplamMevduat() const;

    // ---- Dosya işlemleri
    // Kayıt dosyasını okur. Bozuk satırlar atlanır, uyarıları döndürür.
    std::vector<std::string> yukle();
    void kaydet() const;
    const std::string& dosyaYolu() const { return dosyaYolu_; }

private:
    Hesap& hesapBulDegistirilebilir(int hesapNo);
    Hesap* hesapSatiriOku(const std::string& satir) const;
    void temizle();
    void islemiYurut(std::unique_ptr<ParaIslemi> islem);

    std::vector<Musteri> musteriler_;
    std::vector<Hesap*> hesaplar_;
    std::vector<std::unique_ptr<ParaIslemi>> yapilanlar_;  // en son yapılan sonda
    RiskDenetcisi riskDenetcisi_;
    int sonrakiHesapNo_;
    std::string dosyaYolu_;
};

#endif
