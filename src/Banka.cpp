// Banka.cpp
#include "Banka.h"
#include "Hatalar.h"
#include "VadeliHesap.h"
#include "VadesizHesap.h"
#include "Yardimci.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <utility>

namespace {
const int kIlkHesapNo = 1001;
const char* const kDosyaBasligi = "# NYP Banka Hesap Yonetimi veri dosyasi, surum 1";

// Arama için ASCII harfleri küçültür (Türkçe harfler olduğu gibi kalır).
std::string kucukHarf(std::string metin) {
    for (char& c : metin) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return metin;
}
}

Banka::Banka(const std::string& dosyaYolu)
    : sonrakiHesapNo_(kIlkHesapNo), dosyaYolu_(dosyaYolu) {}

Banka::~Banka() {
    temizle();
}

void Banka::temizle() {
    yapilanlar_.clear();  // hesaplara referans tutuyorlar, önce onlar silinmeli
    for (Hesap* h : hesaplar_) {
        delete h;  // sanal yıkıcı: önce alt sınıf, sonra Hesap yıkıcısı çalışır
    }
    hesaplar_.clear();
    musteriler_.clear();
    sonrakiHesapNo_ = kIlkHesapNo;
}

// ======================= Müşteri işlemleri =======================

void Banka::musteriEkle(const Musteri& musteri) {
    // std::find, Musteri'nin (Kisi'den gelen) operator== fonksiyonunu kullanır.
    if (std::find(musteriler_.begin(), musteriler_.end(), musteri) != musteriler_.end()) {
        throw BankaHatasi("Bu T.C. kimlik numarasıyla kayıtlı bir müşteri zaten var");
    }
    musteriler_.push_back(musteri);
}

const Musteri& Banka::musteriBul(const std::string& tcNo) const {
    for (const Musteri& m : musteriler_) {
        if (m.tcNo() == tcNo) return m;
    }
    throw KayitBulunamadiHatasi("Müşteri bulunamadı: " + tcNo);
}

void Banka::musteriSil(const std::string& tcNo) {
    musteriBul(tcNo);  // yoksa istisna fırlatır
    if (!musterininHesaplari(tcNo).empty()) {
        throw BankaHatasi("Müşterinin açık hesabı var; önce hesaplarını kapatın");
    }
    musteriler_.erase(std::remove_if(musteriler_.begin(), musteriler_.end(),
                                     [&tcNo](const Musteri& m) { return m.tcNo() == tcNo; }),
                      musteriler_.end());
}

// Ad, soyad ya da T.C. numarasının bir kısmıyla arama.
std::vector<const Musteri*> Banka::musteriAra(const std::string& aranan) const {
    const std::string anahtar = kucukHarf(aranan);
    std::vector<const Musteri*> sonuc;
    for (const Musteri& m : musteriler_) {
        if (kucukHarf(m.tamAd()).find(anahtar) != std::string::npos ||
            m.tcNo().find(anahtar) != std::string::npos) {
            sonuc.push_back(&m);
        }
    }
    return sonuc;
}

// ======================= Hesap işlemleri =======================

int Banka::vadesizHesapAc(const std::string& tcNo, double acilisTutari, double ekHesapLimiti) {
    musteriBul(tcNo);
    Hesap* hesap = new VadesizHesap(sonrakiHesapNo_, tcNo, ekHesapLimiti);
    try {
        if (acilisTutari > 0.0) {
            hesap->paraYatir(acilisTutari, "Hesap açılışı", IslemTuru::Acilis);
        }
    } catch (...) {
        delete hesap;  // hesap listeye girmeden hata olursa bellek sızmasın
        throw;
    }
    hesaplar_.push_back(hesap);
    return sonrakiHesapNo_++;
}

int Banka::vadeliHesapAc(const std::string& tcNo, double anapara, int vadeGun) {
    musteriBul(tcNo);
    const double oran = VadeliHesap::faizOraniBul(vadeGun);
    Hesap* hesap = new VadeliHesap(sonrakiHesapNo_, tcNo, oran, vadeGun);
    try {
        hesap->paraYatir(anapara, "Hesap açılışı", IslemTuru::Acilis);
    } catch (...) {
        delete hesap;
        throw;
    }
    hesaplar_.push_back(hesap);
    return sonrakiHesapNo_++;
}

const Hesap& Banka::hesapBul(int hesapNo) const {
    for (const Hesap* h : hesaplar_) {
        if (h->hesapNo() == hesapNo) return *h;
    }
    throw KayitBulunamadiHatasi("Hesap bulunamadı: " + std::to_string(hesapNo));
}

// const olmayan sürüm, const olanı kullanır; kod tekrarı olmaz. Nesnenin
// kendisi const olmadığı için const_cast burada güvenlidir.
Hesap& Banka::hesapBulDegistirilebilir(int hesapNo) {
    return const_cast<Hesap&>(static_cast<const Banka*>(this)->hesapBul(hesapNo));
}

void Banka::hesapKapat(int hesapNo) {
    const Hesap& hesap = hesapBul(hesapNo);
    if (std::fabs(hesap.bakiye()) >= 0.005) {
        throw BankaHatasi("Bakiyesi sıfır olmayan hesap kapatılamaz (bakiye " +
                          tlYaz(hesap.bakiye()) + ")");
    }
    yapilanlar_.clear();  // silinecek hesaba referans kalmasın
    auto it = std::find(hesaplar_.begin(), hesaplar_.end(), &hesap);
    delete *it;
    hesaplar_.erase(it);
}

void Banka::paraYatir(int hesapNo, double tutar) {
    islemiYurut(std::make_unique<YatirmaIslemi>(hesapBulDegistirilebilir(hesapNo), tutar));
}

void Banka::paraCek(int hesapNo, double tutar) {
    islemiYurut(std::make_unique<CekmeIslemi>(hesapBulDegistirilebilir(hesapNo), tutar));
}

void Banka::havale(int kaynakNo, int hedefNo, double tutar) {
    if (kaynakNo == hedefNo) {
        throw BankaHatasi("Kaynak ve hedef hesap aynı olamaz");
    }
    Hesap& kaynak = hesapBulDegistirilebilir(kaynakNo);
    Hesap& hedef = hesapBulDegistirilebilir(hedefNo);
    islemiYurut(std::make_unique<HavaleIslemi>(kaynak, hedef, tutar));
}

// uygula() istisna fırlatırsa işlem listeye girmez; geri alınacak bir şey
// olmadığı için doğru davranış budur.
void Banka::islemiYurut(std::unique_ptr<ParaIslemi> islem) {
    islem->uygula();
    yapilanlar_.push_back(std::move(islem));
}

std::string Banka::sonIslemOzeti() const {
    if (yapilanlar_.empty()) {
        throw BankaHatasi("Geri alınabilecek bir işlem yok");
    }
    return yapilanlar_.back()->ozet();
}

void Banka::sonIslemiGeriAl() {
    if (yapilanlar_.empty()) {
        throw BankaHatasi("Geri alınabilecek bir işlem yok");
    }
    yapilanlar_.back()->geriAl();  // sanal çağrı: işlem kendi tersini bilir
    yapilanlar_.pop_back();
}

RiskRaporu Banka::cekimRiski(int hesapNo, double tutar) const {
    const Hesap& hesap = hesapBul(hesapNo);
    hesap.cekimDogrula(tutar);
    return riskDenetcisi_.degerlendir({hesap, nullptr, tutar, std::time(nullptr)});
}

RiskRaporu Banka::havaleRiski(int kaynakNo, int hedefNo, double tutar) const {
    if (kaynakNo == hedefNo) {
        throw BankaHatasi("Kaynak ve hedef hesap aynı olamaz");
    }
    const Hesap& kaynak = hesapBul(kaynakNo);
    const Hesap& hedef = hesapBul(hedefNo);
    kaynak.cekimDogrula(tutar);
    return riskDenetcisi_.degerlendir({kaynak, &hedef, tutar, std::time(nullptr)});
}

// Hesap* listesi üzerinde sanal donemSonuIsle() çağrılır; hangi kodun
// çalışacağına (vadesiz mi vadeli mi) çalışma zamanında nesnenin gerçek
// türüne bakılarak karar verilir.
std::vector<std::string> Banka::donemSonuIsle() {
    std::vector<std::string> rapor;
    for (Hesap* h : hesaplar_) {
        const double etki = h->donemSonuIsle();
        if (etki != 0.0) {
            rapor.push_back("Hesap " + std::to_string(h->hesapNo()) + " (" + h->hesapTuru() +
                            "): " + (etki > 0 ? "+" : "-") + tlYaz(std::fabs(etki)));
        }
    }
    // Faiz işlendikten sonra eski işlemleri geri almak faizi yanlış bırakırdı.
    if (!rapor.empty()) yapilanlar_.clear();
    return rapor;
}

std::vector<const Hesap*> Banka::tumHesaplar() const {
    return hesapFiltrele([](const Hesap&) { return true; });
}

std::vector<const Hesap*> Banka::musterininHesaplari(const std::string& tcNo) const {
    return hesapFiltrele([&tcNo](const Hesap& h) { return h.sahipTc() == tcNo; });
}

double Banka::toplamMevduat() const {
    double toplam = 0.0;
    for (const Hesap* h : hesaplar_) {
        if (h->bakiye() > 0.0) toplam += h->bakiye();
    }
    return toplam;
}

// ======================= Dosya işlemleri =======================
//
// Dosya biçimi (her satır bir kayıt, alanlar '|' ile ayrılır):
//   M|tc|ad|soyad|telefon|kayitTarihi
//   H|VADESIZ|no|tc|bakiye|acilis|ekHesapLimiti
//   H|VADELI|no|tc|bakiye|acilis|faizOrani|vadeGun|vadeBaslangici
//   I|hesapNo|tur|tutar|sonrakiBakiye|zaman|aciklama
// Tarihler time_t (1970'ten beri saniye) olarak yazılır.

void Banka::kaydet() const {
    // Önce geçici dosyaya yazılır, başarılı olursa asıl dosyanın yerine
    // konur. Yazma yarıda kesilirse eski veriler kaybolmaz.
    const std::string geciciYol = dosyaYolu_ + ".tmp";
    {
        std::ofstream cikis(geciciYol, std::ios::trunc);
        if (!cikis) {
            throw DosyaHatasi("Kayıt dosyası yazılamadı: " + geciciYol);
        }
        cikis << kDosyaBasligi << '\n';
        for (const Musteri& m : musteriler_) {
            cikis << m.dosyaSatiri() << '\n';
        }
        for (const Hesap* h : hesaplar_) {
            cikis << h->dosyaSatiri() << '\n';  // sanal: türe göre farklı satır
            const IslemGecmisi& gecmis = h->gecmis();
            for (std::size_t i = 0; i < gecmis.boyut(); ++i) {
                cikis << "I|" << h->hesapNo() << '|' << gecmis[i].dosyaSatiri() << '\n';
            }
        }
        cikis.flush();
        if (!cikis) {
            throw DosyaHatasi("Kayıt dosyasına yazarken hata oluştu: " + geciciYol);
        }
    }  // ofstream burada kapanır
    std::remove(dosyaYolu_.c_str());
    if (std::rename(geciciYol.c_str(), dosyaYolu_.c_str()) != 0) {
        throw DosyaHatasi("Kayıt dosyası güncellenemedi: " + dosyaYolu_);
    }
}

Hesap* Banka::hesapSatiriOku(const std::string& satir) const {
    const auto alan = satirBol(satir);
    if (alan.size() < 2) throw DosyaHatasi("hesap satırı eksik");

    if (alan[1] == "VADESIZ" && alan.size() == 7) {
        return new VadesizHesap(static_cast<int>(dosyadanTamsayi(alan[2])), alan[3],
                                dosyadanDouble(alan[6]), dosyadanDouble(alan[4]),
                                static_cast<std::time_t>(dosyadanTamsayi(alan[5])));
    }
    if (alan[1] == "VADELI" && alan.size() == 9) {
        return new VadeliHesap(static_cast<int>(dosyadanTamsayi(alan[2])), alan[3],
                               dosyadanDouble(alan[6]),
                               static_cast<int>(dosyadanTamsayi(alan[7])),
                               dosyadanDouble(alan[4]),
                               static_cast<std::time_t>(dosyadanTamsayi(alan[5])),
                               static_cast<std::time_t>(dosyadanTamsayi(alan[8])));
    }
    throw DosyaHatasi("bilinmeyen hesap türü ya da alan sayısı hatalı");
}

std::vector<std::string> Banka::yukle() {
    std::vector<std::string> uyarilar;
    std::ifstream giris(dosyaYolu_);
    if (!giris) {
        // İlk çalıştırmada dosya yoktur; bu bir hata değil.
        return uyarilar;
    }
    temizle();

    std::string satir;
    int satirNo = 0;
    while (std::getline(giris, satir)) {
        ++satirNo;
        if (!satir.empty() && satir.back() == '\r') satir.pop_back();
        if (satir.empty() || satir[0] == '#') continue;

        // Her satır kendi try bloğunda: bozuk bir satır tüm dosyayı
        // okunmaz hale getirmez, sadece o kayıt atlanır.
        try {
            const char tur = satir[0];
            if (tur == 'M') {
                musteriEkle(Musteri::dosyadanOku(satir));
            } else if (tur == 'H') {
                Hesap* hesap = hesapSatiriOku(satir);
                const bool sahibiVar =
                    std::any_of(musteriler_.begin(), musteriler_.end(),
                                [hesap](const Musteri& m) { return m.tcNo() == hesap->sahipTc(); });
                const bool noKullanilmis =
                    std::any_of(hesaplar_.begin(), hesaplar_.end(),
                                [hesap](const Hesap* h) { return *h == *hesap; });
                if (!sahibiVar || noKullanilmis) {
                    const int no = hesap->hesapNo();
                    delete hesap;
                    throw DosyaHatasi(!sahibiVar ? "hesabın sahibi kayıtlı değil"
                                                 : "hesap numarası tekrar ediyor: " +
                                                       std::to_string(no));
                }
                hesaplar_.push_back(hesap);
                sonrakiHesapNo_ = std::max(sonrakiHesapNo_, hesap->hesapNo() + 1);
            } else if (tur == 'I') {
                // "I|hesapNo|" önekini ayırıp kalanını Islem'e ver.
                const auto ikinciAyirici = satir.find('|', 2);
                if (ikinciAyirici == std::string::npos) throw DosyaHatasi("işlem satırı eksik");
                const int no = static_cast<int>(dosyadanTamsayi(satir.substr(2, ikinciAyirici - 2)));
                hesapBulDegistirilebilir(no).kayitliIslemEkle(
                    Islem::dosyadanOku(satir.substr(ikinciAyirici + 1)));
            } else {
                throw DosyaHatasi("bilinmeyen kayıt türü");
            }
        } catch (const BankaHatasi& hata) {
            uyarilar.push_back("Satır " + std::to_string(satirNo) + " atlandı: " + hata.what());
        }
    }
    return uyarilar;
}
