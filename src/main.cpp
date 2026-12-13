// main.cpp
// Programın giriş noktası. Konsolu UTF-8'e ayarlar ve uygulamayı başlatır.
// Veri dosyası varsayılan olarak çalışma klasöründeki banka_veri.txt'dir;
// komut satırından başka bir dosya adı verilebilir.
#include "Uygulama.h"

#include <exception>
#include <iostream>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    // Türkçe karakterlerin konsolda doğru görünmesi için.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    const std::string dosya = argc > 1 ? argv[1] : "banka_veri.txt";
    try {
        Uygulama uygulama(dosya);
        uygulama.calistir();
    } catch (const std::exception& hata) {
        // Buraya sadece öngörülmeyen bir hata gelir (ör. bellek yetersizliği).
        std::cerr << "Program beklenmeyen bir hatayla sonlandı: " << hata.what() << '\n';
        return 1;
    }
    return 0;
}
