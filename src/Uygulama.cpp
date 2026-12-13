// Uygulama.cpp
#include "Uygulama.h"
#include "EnflasyonHesabi.h"
#include "Girdi.h"
#include "Hatalar.h"
#include "VadeliHesap.h"
#include "VadesizHesap.h"
#include "Yardimci.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {
const std::string kCizgi(78, '-');
const int kVadeGunleri[] = {32, 92, 181, 365};

// 0.4567 -> "%45.7"
std::string yuzdeYaz(double oran) {
    std::ostringstream os;
    os << '%' << std::fixed << std::setprecision(1) << oran * 100;
    return os.str();
}
}

Uygulama::Uygulama(const std::string& dosyaYolu)
    : banka_(dosyaYolu), degisiklikVar_(false) {}

// Ana döngü. Her menü işlemi kendi try bloğunda çalışır: bir işlemde hata
// olursa mesaj yazılır ve menüye dönülür, program kapanmaz.
void Uygulama::calistir() {
    std::cout << "Banka Hesap Yönetimi\n";
    const auto uyarilar = banka_.yukle();
    std::cout << banka_.dosyaYolu() << " okundu: " << banka_.musteriler().size()
              << " müşteri, " << banka_.tumHesaplar().size() << " hesap.\n";
    for (const auto& uyari : uyarilar) {
        std::cout << "  uyarı: " << uyari << '\n';
    }

    bool devam = true;
    while (devam) {
        menuYazdir();
        try {
            const int secim = sayiCevir<int>(satirOku("Seçim: "));
            std::cout << '\n';
            devam = secimiIsle(secim);
        } catch (const GirdiSonuHatasi&) {
            // Girdi kapandı (Ctrl+Z ya da dosya sonu): kaydedip çık.
            std::cout << "\nGirdi sona erdi.\n";
            devam = false;
        } catch (const YetersizBakiyeHatasi& hata) {
            // Daha özel türler, taban sınıftan (BankaHatasi) önce yakalanmalı.
            std::cout << "  ! " << hata.what() << '\n'
                      << "    Eksik tutar: " << tlYaz(hata.istenen() - hata.kullanilabilir())
                      << '\n';
        } catch (const BankaHatasi& hata) {
            // GecersizTutar, KayitBulunamadi, VadeDolmadi, GecersizGirdi, DosyaHatasi
            std::cout << "  ! " << hata.what() << '\n';
        } catch (const std::exception& hata) {
            std::cout << "  ! Beklenmeyen hata: " << hata.what() << '\n';
        }
    }

    try {
        banka_.kaydet();
        std::cout << "Veriler " << banka_.dosyaYolu() << " dosyasına kaydedildi.\n";
    } catch (const DosyaHatasi& hata) {
        std::cerr << "  ! Kaydedilemedi: " << hata.what() << '\n';
    }
}

void Uygulama::menuYazdir() const {
    std::cout << '\n' << kCizgi << '\n'
              << " MÜŞTERİ                 HESAP                      İŞLEM\n"
              << "  1  Müşteri ekle         5  Hesap aç                10  Para yatır\n"
              << "  2  Müşterileri listele  6  Hesapları listele       11  Para çek\n"
              << "  3  Müşteri ara          7  Hesap ara               12  Havale\n"
              << "  4  Müşteri sil          8  Hesap hareketleri       13  Son işlemi geri al\n"
              << "                          9  Hesap kapat             14  Dönem sonu (faiz)\n"
              << "                                                     15  Gerçek kazanç (enflasyon)\n"
              << "\n 16  Kaydet   17  Kurucu/yıkıcı zinciri gösterimi   0  Kaydet ve çık";
    if (degisiklikVar_) std::cout << "   (kaydedilmemiş değişiklik var)";
    std::cout << '\n' << kCizgi << '\n';
}

bool Uygulama::secimiIsle(int secim) {
    switch (secim) {
        case 1:  musteriEkle(); break;
        case 2:  musterileriListele(); break;
        case 3:  musteriAra(); break;
        case 4:  musteriSil(); break;
        case 5:  hesapAc(); break;
        case 6:  hesaplariListele(); break;
        case 7:  hesapAra(); break;
        case 8:  hesapHareketleri(); break;
        case 9:  hesapKapat(); break;
        case 10: paraYatir(); break;
        case 11: paraCek(); break;
        case 12: havale(); break;
        case 13: sonIslemiGeriAl(); break;
        case 14: donemSonu(); break;
        case 15: gercekKazanc(); break;
        case 16: kaydet(); break;
        case 17: zincirGosterimi(); break;
        case 0:  return false;
        default: std::cout << "  ! Menüde " << secim << " numaralı seçenek yok.\n";
    }
    return true;
}

// ======================= Ortak sorular =======================

std::string Uygulama::tcSor() const {
    return metinTemizle(satirOku("T.C. kimlik no: "));
}

int Uygulama::hesapNoSor(const std::string& soru) const {
    return sayiOku<int>(soru, 1, 999999);
}

// Sayı olmayan girdide soruyu tekrarlar. Sayının geçerliliğini (pozitif mi,
// sınırın altında mı) burada değil Hesap sınıfı denetler; geçersizse
// GecersizTutarHatasi fırlatır ve menü döngüsü yakalar.
double Uygulama::tutarSor(const std::string& soru) const {
    while (true) {
        try {
            return sayiCevir<double>(satirOku(soru));
        } catch (const GirdiSonuHatasi&) {
            throw;
        } catch (const GecersizGirdiHatasi& hata) {
            std::cout << "  ! " << hata.what() << ". Tekrar deneyin.\n";
        }
    }
}

void Uygulama::hesapTablosu(const std::vector<const Hesap*>& liste) const {
    if (liste.empty()) {
        std::cout << "  (kayıt yok)\n";
        return;
    }
    std::cout << sola("No", 6) << sola("Tür", 9) << sola("Sahip TC", 13) << saga("Bakiye", 16)
              << "  Ayrıntı\n";
    for (const Hesap* h : liste) {
        std::cout << *h << '\n';  // operator<< -> sanal yazdir()
    }
}

// ======================= Müşteri =======================

void Uygulama::musteriEkle() {
    const std::string tc = tcSor();
    if (!Kisi::tcGecerliMi(tc)) {
        throw GecersizGirdiHatasi("Geçersiz T.C. kimlik numarası: " + tc);
    }
    const std::string ad = satirOku("Ad: ");
    const std::string soyad = satirOku("Soyad: ");
    const std::string telefon = satirOku("Telefon (boş bırakılabilir): ");
    banka_.musteriEkle(Musteri(tc, ad, soyad, telefon));
    degisiklikVar_ = true;
    std::cout << "Müşteri eklendi.\n";
}

void Uygulama::musterileriListele() const {
    const auto& liste = banka_.musteriler();
    if (liste.empty()) {
        std::cout << "  (kayıtlı müşteri yok)\n";
        return;
    }
    for (const Musteri& m : liste) {
        // Kisi& üzerinden yazdırılsa bile Musteri::yazdir çalışır.
        const Kisi& kisi = m;
        std::cout << kisi << "  hesap: " << banka_.musterininHesaplari(m.tcNo()).size() << '\n';
    }
    std::cout << liste.size() << " müşteri, toplam mevduat "
              << tlYaz(banka_.toplamMevduat()) << '\n';
}

void Uygulama::musteriAra() const {
    const std::string aranan = metinTemizle(satirOku("Ad, soyad ya da T.C. no (bir kısmı): "));
    if (aranan.empty()) {
        std::cout << "  ! Aranacak bir şey yazın.\n";
        return;
    }
    const auto sonuc = banka_.musteriAra(aranan);
    for (const Musteri* m : sonuc) {
        std::cout << *m << '\n';
    }
    std::cout << sonuc.size() << " sonuç.\n";
}

void Uygulama::musteriSil() {
    const std::string tc = tcSor();
    const Musteri& m = banka_.musteriBul(tc);
    if (!onayAl(m.tamAd() + " silinsin mi?")) return;
    banka_.musteriSil(tc);
    degisiklikVar_ = true;
    std::cout << "Müşteri silindi.\n";
}

// ======================= Hesap =======================

void Uygulama::hesapAc() {
    const std::string tc = tcSor();
    const Musteri& m = banka_.musteriBul(tc);
    std::cout << "Müşteri: " << m.tamAd() << "\n  1) Vadesiz hesap\n  2) Vadeli hesap\n";
    const int tur = sayiOku<int>("Hesap türü: ", 1, 2);

    int no = 0;
    if (tur == 1) {
        const double acilis = sayiOku<double>("Açılış tutarı (0 olabilir): ", 0.0, Hesap::kEnYuksekTutar);
        const double limit = sayiOku<double>("Ek hesap limiti (0 = yok): ", 0.0,
                                             VadesizHesap::kEnYuksekLimit);
        no = banka_.vadesizHesapAc(tc, acilis, limit);
    } else {
        for (int i = 0; i < 4; ++i) {
            std::cout << "  " << i + 1 << ") " << kVadeGunleri[i] << " gün, yıllık %"
                      << VadeliHesap::faizOraniBul(kVadeGunleri[i]) * 100 << '\n';
        }
        const int vade = kVadeGunleri[sayiOku<int>("Vade: ", 1, 4) - 1];
        const double anapara = tutarSor("Anapara (TL): ");
        no = banka_.vadeliHesapAc(tc, anapara, vade);
    }
    degisiklikVar_ = true;
    std::cout << "Hesap açıldı, numarası: " << no << '\n';
}

void Uygulama::hesaplariListele() const {
    auto liste = banka_.tumHesaplar();
    if (liste.size() > 1) {
        std::cout << "  1) Hesap numarasına göre\n  2) Bakiyeye göre (yüksekten düşüğe)\n";
        if (sayiOku<int>("Sıralama: ", 1, 2) == 2) {
            // Hesap::operator< bakiyeyi karşılaştırır; ters sıra için b < a.
            std::sort(liste.begin(), liste.end(),
                      [](const Hesap* a, const Hesap* b) { return *b < *a; });
        }
    }
    hesapTablosu(liste);
}

void Uygulama::hesapAra() const {
    std::cout << "  1) Hesap numarasıyla\n  2) Müşterinin hesapları\n"
              << "  3) Bakiyesi belirli tutarın üzerinde olanlar\n"
              << "  4) Vadesi dolmuş vadeli hesaplar\n"
              << "  5) Ek hesap kullanan (eksi bakiyeli) vadesiz hesaplar\n";
    const int secim = sayiOku<int>("Arama türü: ", 1, 5);

    std::vector<const Hesap*> sonuc;
    switch (secim) {
        case 1:
            sonuc.push_back(&banka_.hesapBul(hesapNoSor()));
            break;
        case 2: {
            const std::string tc = tcSor();
            std::cout << banka_.musteriBul(tc) << '\n';
            sonuc = banka_.musterininHesaplari(tc);
            break;
        }
        case 3: {
            const double esik = tutarSor("En az bakiye (TL): ");
            sonuc = banka_.hesapFiltrele([esik](const Hesap& h) { return h.bakiye() >= esik; });
            break;
        }
        case 4:
            // dynamic_cast: nesne gerçekten VadeliHesap ise işaretçi, değilse nullptr.
            sonuc = banka_.hesapFiltrele([](const Hesap& h) {
                const auto* vadeli = dynamic_cast<const VadeliHesap*>(&h);
                return vadeli != nullptr && vadeli->vadeDolduMu();
            });
            break;
        default:
            sonuc = banka_.hesapFiltrele([](const Hesap& h) {
                return dynamic_cast<const VadesizHesap*>(&h) != nullptr && h.bakiye() < 0.0;
            });
    }
    hesapTablosu(sonuc);
}

// ======================= İşlemler =======================

void Uygulama::paraYatir() {
    const int no = hesapNoSor();
    std::cout << banka_.hesapBul(no) << '\n';
    banka_.paraYatir(no, tutarSor());
    degisiklikVar_ = true;
    std::cout << "Yeni bakiye: " << tlYaz(banka_.hesapBul(no).bakiye()) << '\n';
}

void Uygulama::paraCek() {
    const int no = hesapNoSor();
    const Hesap& hesap = banka_.hesapBul(no);
    std::cout << hesap << "\nKullanılabilir: " << tlYaz(hesap.kullanilabilirBakiye()) << '\n';
    const double tutar = tutarSor();
    if (!riskOnayi(banka_.cekimRiski(no, tutar))) return;
    banka_.paraCek(no, tutar);
    degisiklikVar_ = true;
    std::cout << "Yeni bakiye: " << tlYaz(hesap.bakiye()) << '\n';
}

void Uygulama::havale() {
    const int kaynak = hesapNoSor("Gönderen hesap no: ");
    std::cout << banka_.hesapBul(kaynak) << '\n';
    const int hedef = hesapNoSor("Alıcı hesap no: ");
    const Hesap& hedefHesap = banka_.hesapBul(hedef);
    std::cout << "Alıcı: " << banka_.musteriBul(hedefHesap.sahipTc()).tamAd() << '\n';
    const double tutar = tutarSor();
    if (!riskOnayi(banka_.havaleRiski(kaynak, hedef, tutar))) return;
    banka_.havale(kaynak, hedef, tutar);
    degisiklikVar_ = true;
    std::cout << "Havale yapıldı. Gönderen hesabın yeni bakiyesi: "
              << tlYaz(banka_.hesapBul(kaynak).bakiye()) << '\n';
}

bool Uygulama::riskOnayi(const RiskRaporu& rapor) const {
    if (!rapor.supheliMi()) return true;
    std::cout << "\n  DİKKAT: Bu işlem şüpheli görünüyor (risk puanı " << rapor.puan << ").\n";
    for (const auto& neden : rapor.nedenler) {
        std::cout << "   - " << neden << '\n';
    }
    if (onayAl("  Yine de devam edilsin mi?")) return true;
    std::cout << "İşlem yapılmadı.\n";
    return false;
}

void Uygulama::sonIslemiGeriAl() {
    const std::string ozet = banka_.sonIslemOzeti();  // işlem yoksa istisna fırlatır
    std::cout << "Son işlem: " << ozet << '\n';
    if (!onayAl("Geri alınsın mı?")) return;
    banka_.sonIslemiGeriAl();
    degisiklikVar_ = true;
    std::cout << "Geri alındı. Hesap hareketlerine ters kayıt eklendi.\n";
}

// Girilen tutarı her vade seçeneği için enflasyonla karşılaştırır.
void Uygulama::gercekKazanc() const {
    const double anapara = sayiOku<double>("Tutar (TL): ", 1.0, Hesap::kEnYuksekTutar);
    const double yuzde = sayiOku<double>("Beklenen yıllık enflasyon (%): ", 0.0, 1000.0);
    const EnflasyonHesabi enflasyon(yuzde / 100.0);

    std::cout << '\n' << sola("Seçenek", 18) << saga("Faiz", 15) << saga("Gerçek kazanç", 18)
              << saga("Başabaş enflasyon", 20) << '\n' << kCizgi << '\n';
    for (const int gun : kVadeGunleri) {
        const double faiz = VadeliHesap::basitFaiz(anapara, VadeliHesap::faizOraniBul(gun), gun);
        std::cout << sola("Vadeli " + std::to_string(gun) + " gün", 18) << saga(tlYaz(faiz), 15)
                  << saga(tlYaz(enflasyon.gercekKazanc(anapara, faiz, gun)), 18)
                  << saga(yuzdeYaz(EnflasyonHesabi::basabasOrani(anapara, faiz, gun)), 20) << '\n';
    }
    std::cout << sola("Vadesiz 365 gün", 18) << saga(tlYaz(0.0), 15)
              << saga(tlYaz(enflasyon.gercekKazanc(anapara, 0.0, 365)), 18)
              << saga(yuzdeYaz(0.0), 20) << '\n'
              << kCizgi << '\n'
              << "Gerçek kazanç: vade sonundaki paranın bugünün alım gücüyle farkı.\n"
              << "Başabaş: yıllık enflasyon bunun üzerindeyse para değer kaybeder. Süreler farklı\n"
              << "olduğu için seçenekleri bu sütunla karşılaştırın. Faizler brüttür (vergi hariç).\n";
}

void Uygulama::hesapHareketleri() const {
    const Hesap& hesap = banka_.hesapBul(hesapNoSor());
    std::cout << hesap << '\n' << kCizgi << '\n';
    const IslemGecmisi& gecmis = hesap.gecmis();
    if (gecmis.bosMu()) {
        std::cout << "  (işlem yok)\n";
    }
    for (std::size_t i = 0; i < gecmis.boyut(); ++i) {
        std::cout << gecmis[i] << '\n';  // IslemGecmisi::operator[] ve Islem'in operator<<
    }
    if (const auto* vadeli = dynamic_cast<const VadeliHesap*>(&hesap)) {
        std::cout << kCizgi << "\nVade sonunda beklenen faiz: " << tlYaz(vadeli->beklenenFaiz())
                  << '\n';
    }
}

void Uygulama::hesapKapat() {
    const int no = hesapNoSor();
    std::cout << banka_.hesapBul(no) << '\n';
    if (!onayAl("Hesap kapatılsın mı?")) return;
    banka_.hesapKapat(no);
    degisiklikVar_ = true;
    std::cout << "Hesap kapatıldı.\n";
}

void Uygulama::donemSonu() {
    std::cout << "Vadesi dolan vadeli hesaplara faiz eklenir, eksi bakiyeli vadesiz\n"
              << "hesaplardan aylık %" << VadesizHesap::kEkHesapAylikFaiz * 100
              << " ek hesap faizi kesilir.\n";
    if (!onayAl("Devam edilsin mi?")) return;
    const auto rapor = banka_.donemSonuIsle();
    for (const auto& satir : rapor) {
        std::cout << "  " << satir << '\n';
    }
    if (rapor.empty()) {
        std::cout << "  Faiz ya da kesinti uygulanacak hesap yok.\n";
    } else {
        degisiklikVar_ = true;
    }
}

void Uygulama::kaydet() {
    banka_.kaydet();
    degisiklikVar_ = false;
    std::cout << "Kaydedildi: " << banka_.dosyaYolu() << '\n';
}

// Ders sunumunda kurucu/yıkıcı sırasını, sanal yıkıcının etkisini ve derin
// kopyayı göstermek için. Bankanın verilerine dokunmaz.
void Uygulama::zincirGosterimi() const {
    zincirIzleme = true;

    std::cout << "1) Hesap* hesap = new VadeliHesap(...);\n";
    Hesap* hesap = new VadeliHesap(9999, "10000000146", 0.40, 32);
    std::cout << "   delete hesap;   (taban sınıf işaretçisiyle silme)\n";
    delete hesap;  // sanal yıkıcı sayesinde önce ~VadeliHesap çalışır

    std::cout << "\n2) Yerel Musteri nesnesi bir blok içinde oluşturulup blok sonunda yok ediliyor\n";
    {
        Musteri gecici("10000000146", "Deneme", "Müşteri", "");
        std::cout << "   (blok sonu)\n";
    }

    zincirIzleme = false;

    std::cout << "\n3) Derin kopya: IslemGecmisi b = a; sonra b'ye işlem ekleniyor\n";
    IslemGecmisi a;
    a.ekle(Islem(IslemTuru::Yatirma, 100.0, 100.0, "a'ya eklendi"));
    IslemGecmisi b = a;  // kopya kurucu
    b.ekle(Islem(IslemTuru::Cekme, 40.0, 60.0, "sadece b'ye eklendi"));
    IslemGecmisi c;
    c = b;               // atama operatörü
    std::cout << "   a: " << a.boyut() << " işlem, b: " << b.boyut() << " işlem, c = b sonrası c: "
              << c.boyut() << " işlem\n"
              << "   a etkilenmedi; her nesne kendi dizisine sahip.\n";
}
