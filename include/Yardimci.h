// Yardimci.h
// Birden çok sınıfın kullandığı küçük yardımcı fonksiyonlar: para biçimleme,
// tarih biçimleme ve dosya satırlarını ayırma.
#ifndef YARDIMCI_H
#define YARDIMCI_H

#include <ctime>
#include <string>
#include <vector>

// Kurucu/yıkıcı zincirini ekranda göstermek için açılıp kapatılan bayrak.
// Normal kullanımda kapalıdır; menüdeki "zincir gösterimi" seçeneği açar.
extern bool zincirIzleme;
void izle(const std::string& mesaj);

// 1234.5 -> "1234.50 TL"
std::string tlYaz(double tutar);

// time_t -> "10.12.2026 14:05"
std::string tarihYaz(std::time_t zaman);
// Yerel saatin saat kısmı (0-23).
int saatBul(std::time_t zaman);

// "a|b|c" -> {"a","b","c"}
std::vector<std::string> satirBol(const std::string& satir, char ayirici = '|');

// Kullanıcı metnindeki ayırıcı karakteri ve satır sonlarını temizler; aksi
// halde dosyaya yazılan satır bozulurdu.
std::string metinTemizle(const std::string& metin);

// Metni verilen genişliğe boşlukla tamamlar. std::setw UTF-8'de Türkçe
// harfleri iki karakter sayıp tabloyu kaydırdığı için harf sayısına bakar.
std::string sola(const std::string& metin, std::size_t genislik);
std::string saga(const std::string& metin, std::size_t genislik);

// Veri dosyasından okunan bir alanı sayıya çevirir; hatalıysa DosyaHatasi.
double dosyadanDouble(const std::string& alan);
long long dosyadanTamsayi(const std::string& alan);

#endif
