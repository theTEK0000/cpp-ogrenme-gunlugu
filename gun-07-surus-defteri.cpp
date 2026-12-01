#include <iostream>
#include <string>

int main() {
    std::string isim;
    double toplamKm = 0.0;
    int surusSayisi = 0;
    int secim = 0;

    std::cout << "Adin ne? ";
    std::cin >> isim;
    std::cout << "Hos geldin " << isim << "!" << std::endl;

    do {
        std::cout << "\n1-Surus ekle  2-Ozet  3-Cikis: ";
        std::cin >> secim;

        switch (secim) {
            case 1: {
                double km = 0.0;
                std::cout << "Kac km surdun? ";
                std::cin >> km;
                if (km <= 0) {
                    std::cout << "Gecersiz deger!" << std::endl;
                } else {
                    toplamKm += km;
                    surusSayisi++;
                    std::cout << "Kaydedildi." << std::endl;
                }
                break;
            }
            case 2:
                std::cout << "Surus sayisi: " << surusSayisi << std::endl;
                std::cout << "Toplam: " << toplamKm << " km" << std::endl;
                if (surusSayisi > 0) {
                    std::cout << "Ortalama: " << toplamKm / surusSayisi << " km" << std::endl;
                }
                for (int i = 0; i < surusSayisi; i++) {
                    std::cout << "*";
                }
                std::cout << std::endl;
                break;
            case 3:
                std::cout << "Gorusuruz " << isim << "!" << std::endl;
                break;
            default:
                std::cout << "Boyle bir secenek yok." << std::endl;
        }
    } while (secim != 3);

    return 0;
}
