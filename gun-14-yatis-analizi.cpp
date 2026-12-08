// Gun 14: Hafta 2 tekrari - menulu yatis acisi analizcisi
// Kullanilan konular: fonksiyonlar, overloading, diziler, string,
// deger/referansla cagirma, scope ve static yerel degisken.
#include <cmath>
#include <iostream>
#include <string>

constexpr int KAPASITE = 20;  // dizi boyutu derleme zamaninda sabit

// --- Overloading: ayni isim, farkli parametre ---
void yazdir(double aci) {
    std::cout << aci << " derece" << std::endl;
}

void yazdir(const std::string& mesaj) {
    std::cout << "[i] " << mesaj << std::endl;
}

void yazdir(const double aci[], int adet) {
    for (int i = 0; i < adet; i++) {
        std::cout << "  " << i + 1 << ". ";
        yazdir(aci[i]);
    }
}

// --- Referansla cagirma: diziye ekle, adet disariya yansisin ---
bool olcumEkle(double aci[], int& adet, double yeni) {
    if (adet >= KAPASITE) {
        return false;  // tasmayi biz engelliyoruz, C++ engellemez
    }
    aci[adet] = yeni;
    adet++;
    return true;
}

// --- Birden fazla sonuc: referans parametreler (C#'taki out gibi) ---
void istatistik(const double aci[], int adet, double& sol, double& sag, double& ort) {
    sol = aci[0];
    sag = aci[0];
    double toplam = 0.0;
    for (int i = 0; i < adet; i++) {
        if (aci[i] < sol) sol = aci[i];
        if (aci[i] > sag) sag = aci[i];
        toplam += aci[i];
    }
    ort = toplam / adet;
}

// --- Diziyi yerinde duzelt: dizi zaten adres olarak gider ---
void kalibreEt(double aci[], int adet, double ofset) {
    for (int i = 0; i < adet; i++) {
        aci[i] -= ofset;
    }
}

// --- static yerel: kac kez rapor alindigini hatirlar ---
std::string raporBasligi(const std::string& surucu) {
    static int raporNo = 0;
    raporNo++;
    return "Rapor #" + std::to_string(raporNo) + " - " + surucu;
}

int main() {
    double yatis[KAPASITE] = {};  // hepsi 0
    int adet = 0;
    std::string surucu;
    int secim = 0;

    std::cout << "Surucu adi: ";
    std::getline(std::cin, surucu);
    if (surucu.empty()) {
        surucu = "Isimsiz";
    }
    yazdir("Hos geldin " + surucu + "!");

    do {
        std::cout << "\n1-Olcum ekle  2-Listele  3-Istatistik  4-Kalibre et  5-Cikis: ";
        if (!(std::cin >> secim)) {
            break;  // girdi bitti ya da sayi degil
        }

        switch (secim) {
            case 1: {
                double aci = 0.0;  // sadece bu case blogunda yasar
                std::cout << "Yatis acisi (sol -, sag +): ";
                std::cin >> aci;
                if (std::fabs(aci) > 65.0) {
                    yazdir("Gecersiz: R25 icin +-65 derece disi.");
                } else if (olcumEkle(yatis, adet, aci)) {
                    yazdir("Kaydedildi (" + std::to_string(adet) + "/" +
                           std::to_string(KAPASITE) + ")");
                } else {
                    yazdir("Dizi dolu!");
                }
                break;
            }
            case 2:
                if (adet == 0) {
                    yazdir("Henuz olcum yok.");
                } else {
                    yazdir(yatis, adet);
                }
                break;
            case 3: {
                if (adet == 0) {
                    yazdir("Henuz olcum yok.");
                    break;
                }
                double sol = 0.0, sag = 0.0, ort = 0.0;
                istatistik(yatis, adet, sol, sag, ort);
                yazdir(raporBasligi(surucu));
                std::cout << "  En sol: ";
                yazdir(sol);
                std::cout << "  En sag: ";
                yazdir(sag);
                std::cout << "  Ortalama: ";
                yazdir(ort);
                break;
            }
            case 4: {
                double ofset = 0.0;
                std::cout << "Ofset (derece): ";
                std::cin >> ofset;
                kalibreEt(yatis, adet, ofset);
                yazdir("Tum olcumler kalibre edildi.");
                break;
            }
            case 5:
                yazdir("Gorusuruz " + surucu + ", iyi yolculuklar!");
                break;
            default:
                yazdir("Boyle bir secenek yok.");
        }
    } while (secim != 5);

    return 0;
}
