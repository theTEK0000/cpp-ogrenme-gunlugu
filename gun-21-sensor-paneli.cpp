// Gun 21: Hafta 3 tekrari - menulu sensor paneli
// Kullanilan konular: class ve nesne, uye degisken ve metotlar,
// constructor/destructor, encapsulation, inheritance, polymorphism.
#include <iostream>
#include <string>

// --- Abstract taban class: her sensorun ortak arayuzu ---
class Sensor {
public:
    explicit Sensor(const std::string& ad) : ad_(ad) {}
    virtual ~Sensor() = default;  // sanal metot var -> sanal destructor

    virtual double oku() = 0;     // saf sanal: turetilen yazmak zorunda
    virtual std::string birim() const = 0;

    const std::string& ad() const { return ad_; }

    void rapor() {                // sanal degil, icindeki cagrilar sanal
        double deger = oku();
        std::cout << "  " << ad_ << ": " << deger << ' ' << birim() << '\n';
    }

private:
    std::string ad_;
};

// --- IMU: sahte yatis acisi + kapsullenmis kalibrasyon ---
class Imu : public Sensor {
public:
    Imu() : Sensor("IMU yatis") {}

    double oku() override {
        double ham = ornekler_[sira_];
        sira_ = (sira_ + 1) % ADET;   // ornekleri dongusel gez
        return ham - ofset_;
    }
    std::string birim() const override { return "derece"; }

    bool kalibreEt(double ofset) {    // setter: dogrulama yapar
        if (ofset < -5.0 || ofset > 5.0) return false;
        ofset_ = ofset;
        return true;
    }
    double ofset() const { return ofset_; }

private:
    static constexpr int ADET = 5;
    double ornekler_[ADET] = {-12.5, 31.0, -44.0, 48.5, 20.0};
    int sira_ = 0;
    double ofset_ = 0.0;
};

// --- Motor sicakligi: her okumada biraz isinir ---
class Sicaklik : public Sensor {
public:
    Sicaklik() : Sensor("Motor sicakligi") {}
    double oku() override { return sicaklik_ += 1.5; }
    std::string birim() const override { return "C"; }

private:
    double sicaklik_ = 88.0;
};

// --- Tur kaydi: veriyi sadece kaydet() degistirebilir ---
class TurKaydi {
public:
    explicit TurKaydi(const std::string& surucu) : surucu_(surucu) {
        std::cout << "[+] " << surucu_ << " icin tur kaydi acildi\n";
    }
    ~TurKaydi() {
        std::cout << "[-] Tur kaydi kapandi: " << olcumSayisi_
                  << " olcum, " << uyariSayisi_ << " uyari\n";
    }

    bool esikAyarla(double yeni) {
        if (yeni < 10.0 || yeni > 60.0) return false;
        esik_ = yeni;
        return true;
    }

    void kaydet(double aci) {
        double mutlak = aci < 0 ? -aci : aci;
        if (mutlak > maks_) maks_ = mutlak;
        if (mutlak > esik_) {
            uyariSayisi_++;
            std::cout << "  !! Esik asildi (" << esik_ << ")\n";
        }
        olcumSayisi_++;
    }

    double esik() const { return esik_; }
    double maks() const { return maks_; }
    int uyariSayisi() const { return uyariSayisi_; }
    int olcumSayisi() const { return olcumSayisi_; }

private:
    std::string surucu_;
    double esik_ = 45.0;
    double maks_ = 0.0;
    int uyariSayisi_ = 0;
    int olcumSayisi_ = 0;
};

// Hangi sensor oldugunu bilmez: polymorphism taban pointer'i ile calisir
void hepsiniOku(Sensor* sensorler[], int adet) {
    for (int i = 0; i < adet; i++) {
        sensorler[i]->rapor();
    }
}

int main() {
    std::string surucu;
    std::cout << "Surucu adi: ";
    std::getline(std::cin, surucu);
    if (surucu.empty()) surucu = "Isimsiz";

    Imu imu;
    Sicaklik sicak;
    Sensor* sensorler[] = {&imu, &sicak};  // taban pointer dizisi
    TurKaydi kayit(surucu);                // scope bitince destructor calisir

    int secim = 0;
    do {
        std::cout << "\n1-Sensorleri oku  2-Yatis olc  3-Kalibre et  "
                     "4-Esik ayarla  5-Rapor  6-Cikis: ";
        if (!(std::cin >> secim)) break;

        switch (secim) {
            case 1:
                hepsiniOku(sensorler, 2);
                break;
            case 2: {
                double aci = imu.oku();
                std::cout << "  Yatis: " << aci << ' ' << imu.birim() << '\n';
                kayit.kaydet(aci);
                break;
            }
            case 3: {
                double ofset = 0.0;
                std::cout << "Ofset (-5..5): ";
                std::cin >> ofset;
                if (imu.kalibreEt(ofset)) {
                    std::cout << "  Yeni ofset: " << imu.ofset() << '\n';
                } else {
                    std::cout << "  Reddedildi, ofset hala " << imu.ofset() << '\n';
                }
                break;
            }
            case 4: {
                double esik = 0.0;
                std::cout << "Esik (10..60): ";
                std::cin >> esik;
                if (kayit.esikAyarla(esik)) {
                    std::cout << "  Yeni esik: " << kayit.esik() << '\n';
                } else {
                    std::cout << "  Reddedildi, esik hala " << kayit.esik() << '\n';
                }
                break;
            }
            case 5:
                std::cout << "  " << surucu << " | olcum: " << kayit.olcumSayisi()
                          << " | maks: " << kayit.maks()
                          << " | uyari: " << kayit.uyariSayisi() << '\n';
                break;
            case 6:
                std::cout << "Gorusuruz " << surucu << "!\n";
                break;
            default:
                std::cout << "Boyle bir secenek yok.\n";
        }
    } while (secim != 6);

    return 0;  // once kayit, sonra sicak, en son imu yok olur
}
