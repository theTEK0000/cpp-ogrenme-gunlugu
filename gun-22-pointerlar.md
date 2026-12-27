# Gün 22: Pointer'lar

Bugün öğrendiklerim:
- **Pointer**: bir değişkenin **bellekteki adresini** tutan değişken. Benzetme: motosikletin kendisi değil, garajdaki **park yeri numarası**. Numarayı bilen kişi motora gidip ona dokunabilir; numarayı başka bir kâğıda yazmak motoru kopyalamaz. Gün 20'de `Sensor* sensorler[]` diye kullandık, bugün ne olduğunu açıyoruz.
- İki temel operatör: **`&x`** "x'in adresi", **`*p`** "p'nin gösterdiği yerdeki değer" (dereference). Tanımda `int* p` "int'e pointer" demek. Yani `*` tanımda tip parçası, ifadede "içine git" anlamında.
- **`nullptr`**: "hiçbir yeri göstermiyor". Kullanmadan önce `if (p)` ya da `if (p != nullptr)` ile kontrol et. C#'taki `null` gibi, ama null pointer'ı dereference etmek exception değil **tanımsız davranış**: ESP32'de "Guru Meditation Error" ile reset.
- **Referans mı pointer mı?** Referans (Gün 12) bir kere bağlanır, boş olamaz. Pointer **boş olabilir** ve **başka yeri göstermeye** başlayabilir. "Mutlaka var" → referans; "olmayabilir" ya da "değişebilir" → pointer.
- Nesne pointer'ında üyelere **`->`** ile erişilir: `p->oku()` = `(*p).oku()`. C#'ta her class zaten referans olduğu için hep `.` yazarsın; C++'ta nesne mi, pointer mı olduğuna göre `.` ya da `->`.
- Dizi adı ilk elemanın adresine dönüşür; `p + 1` bir sonraki **elemanı** gösterir (byte değil). `const int* p` → değeri değiştiremezsin; `int* const p` → pointer başka yeri gösteremez.

```cpp
#include <iostream>

class Imu {
public:
    double oku() const { return aci_; }
    void kalibreEt(double ofset) { aci_ -= ofset; }
private:
    double aci_ = 43.5;
};

// Pointer: "sensor olmayabilir" durumunu ifade eder
void ekranaYaz(const Imu* imu) {
    if (imu == nullptr) {
        std::cout << "Sensor yok: --.- derece\n";
        return;
    }
    std::cout << "Yatis: " << imu->oku() << " derece\n";
}

int main() {
    int devir = 9000;
    int* p = &devir;                 // p, devir'in adresini tutar
    *p = 11000;                      // adres uzerinden asil degiskeni degistir
    std::cout << "devir = " << devir << ", adres = " << p << '\n';

    Imu imu;
    Imu* aktif = &imu;
    aktif->kalibreEt(1.5);           // (*aktif).kalibreEt(1.5) ile ayni
    ekranaYaz(aktif);                // Yatis: 42 derece
    ekranaYaz(nullptr);              // Sensor yok

    double tur[] = {12.0, -35.5, 40.5};
    const double* q = tur;           // tur[0]'i gosterir
    for (int i = 0; i < 3; ++i) {
        std::cout << *(q + i) << ' ';   // tur[i] ile ayni
    }
    std::cout << '\n';
    return 0;
}
```

Çıktı (adres her çalıştırmada farklı):
```
devir = 11000, adres = 0x7ffd5c2a1b4c
Yatis: 42 derece
Sensor yok: --.- derece
12 -35.5 40.5
```

ESP32 bağlantısı: göstergede bazen sensör takılı değildir (kablo çıkmış, I2C cevap vermiyor). Ana döngüde `Imu* imu = nullptr;` tutup `begin()` başarılıysa adresini atarsam, `ekranaYaz(imu)` her iki durumu da düzgün gösterir. Arduino kütüphanelerinde gördüğün `Wire.begin()` gibi global nesneler ve `char*` string'ler de hep bu mantıkla çalışır.

⚠️ Tuzak:
- **Başlatılmamış pointer**: `int* p; *p = 5;` → rastgele bir adrese yazar. Ya bir adres ver ya `nullptr`. `-Wall` çoğu zaman "may be used uninitialized" der, dinle.
- **Dangling pointer**: Gün 12'deki dangling referansın aynısı. Fonksiyonun yerel değişkeninin adresini döndürürsen (`return &yerel;`) fonksiyon bitince o adres çöptür.
- **`int* a, b;`** → sadece `a` pointer, `b` düz `int`! Her pointer'ı ayrı satırda tanımla.
- **Dizi sınırını aşmak**: `*(q + 3)` derlenir ama dizinin dışını okur; C#'taki gibi `IndexOutOfRangeException` gelmez, sessizce çöp okursun.
- **`&` ve `*` karışıklığı**: tanımda `int& r` referans, ifadede `&x` adres. Tanımda `int* p` pointer, ifadede `*p` değer. Aynı sembol, farklı yer, farklı anlam.
