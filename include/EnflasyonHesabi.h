// EnflasyonHesabi.h
// Faizin enflasyondan arındırılmış (gerçek) kazancını hesaplar. Hesaptaki
// rakam büyüse bile fiyatlar daha hızlı arttıysa paranın alım gücü düşmüştür.
#ifndef ENFLASYON_HESABI_H
#define ENFLASYON_HESABI_H

class EnflasyonHesabi {
public:
    // Oran ondalık verilir: %30 için 0.30. Negatifse GecersizGirdiHatasi.
    explicit EnflasyonHesabi(double yillikOran);

    // Yıllık enflasyonun verilen gün sayısına düşen kısmı (bileşik).
    double donemOrani(int gun) const;
    // Gün sonunda ele geçecek tutarın bugünün parasıyla değeri.
    double bugunkuDeger(double gelecekTutar, int gun) const;
    // Alım gücündeki değişim; negatifse para değer kaybetmiştir.
    double gercekKazanc(double anapara, double faiz, int gun) const;

    // Kazancın tam sıfır olacağı yıllık enflasyon. Enflasyon bunun
    // üzerindeyse hesap sahibi kaybeder.
    static double basabasOrani(double anapara, double faiz, int gun);

private:
    double yillikOran_;
};

#endif
