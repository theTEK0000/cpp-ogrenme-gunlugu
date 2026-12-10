# Gün 16: Üye değişkenler ve metotlar

Bugün öğrendiklerim:
- **Üye değişken** nesnenin *hafızası*, **metot** ise nesnenin *yapabildiği iş*. Benzetme: R25'in gösterge paneli düşün; kilometre, devir, maksimum yatış gibi değerler üye değişkenler, "trip'i sıfırla" ya da "yeni ölçüm kaydet" düğmeleri metotlar. Her nesnenin kendi paneli var, düğmeye basınca sadece o panel değişir.
- Metodun **gövdesi class dışında** da yazılabilir: class içinde sadece imzayı bırakırım, dışarıda `void YatisGostergesi::kaydet(double aci) { ... }` derim. `::` "bu fonksiyon o class'a ait" demek. Gerçek projelerde imzalar `.h`, gövdeler `.cpp` dosyasına gider (ESP32/Arduino kütüphaneleri tam böyle). C#'ta gövde hep class içindedir.
- **`const` metot:** imzanın sonuna `const` koyarsam (`double ortalama() const`) o metot nesneyi **değiştiremez**, değiştirmeye çalışırsa derleme hatası. Asıl önemi: `const YatisGostergesi&` ile aldığım nesnede (Gün 12) **sadece `const` metotları** çağırabilirim. C#'ta böyle bir garanti yok.
- **`this`**: metodun içinde "şu an üzerinde çalıştığım nesne". C#'taki `this` ile aynı fikir, ama C++'ta bir pointer olduğu için `this.x` değil **`this->x`** yazılır (pointer'ları Gün 22'de göreceğim). Genelde sadece isim çakışmasında gerekir.
- **`static` üye değişken**, C#'taki static alan gibi tüm nesnelerin **ortak** tek kopyasıdır. C++17'de `static inline int sayac = 0;` diye class içinde başlatılır, `YatisGostergesi::sayac` ile erişilir (C#'taki `.` yerine `::`).
- C#'taki **property** (`{ get; set; }`) C++'ta yok. Onun yerine düz metotlar yazılır: `double maks() const` ve `void sifirla()` gibi. Bunu Gün 18'de (encapsulation) `private` ile birlikte düzgün kuracağım.

```cpp
#include <iostream>

class YatisGostergesi {
public:
    double maksSol = 0.0;
    double maksSag = 0.0;
    double toplam = 0.0;
    int olcumSayisi = 0;
    static inline int nesneSayisi = 0;  // tum gostergeler icin ORTAK (C++17)

    void kaydet(double aci);       // sadece imza, govde asagida
    double ortalama() const;       // const: nesneyi degistiremez
    void esikAyarla(double maksSag) {
        this->maksSag = maksSag;   // parametre uyeyi golgeliyor -> this-> sart
    }
};

void YatisGostergesi::kaydet(double aci) {  // :: ile class'a bagla
    if (aci < 0 && -aci > maksSol) maksSol = -aci;  // eksi = sola yatis
    if (aci > 0 && aci > maksSag) maksSag = aci;
    toplam += (aci < 0 ? -aci : aci);
    olcumSayisi++;
}

double YatisGostergesi::ortalama() const {  // const burada da yazilir
    // olcumSayisi++;  // HATA: const metot uyeyi degistiremez
    return olcumSayisi == 0 ? 0.0 : toplam / olcumSayisi;
}

void rapor(const YatisGostergesi& g) {
    std::cout << "Sol: " << g.maksSol << ", Sag: " << g.maksSag
              << ", Ort: " << g.ortalama() << '\n';  // const oldugu icin cagrilabilir
}

int main() {
    YatisGostergesi sabah;
    YatisGostergesi aksam;
    YatisGostergesi::nesneSayisi = 2;

    double tur[] = {-12.5, 30.0, -38.0, 41.5};
    for (double aci : tur) sabah.kaydet(aci);
    aksam.kaydet(20.0);

    rapor(sabah);  // Sol: 38, Sag: 41.5, Ort: 30.5
    rapor(aksam);  // Sol: 0, Sag: 20, Ort: 20
    std::cout << "Gosterge sayisi: " << YatisGostergesi::nesneSayisi << '\n';
    return 0;
}
```

⚠️ Tuzak:
- `const` metodu class içinde `const` yazıp dışarıdaki tanımda unutursam (`double YatisGostergesi::ortalama() { ... }`) derleyici bunu **farklı bir fonksiyon** sayar ve "prototype does not match" hatası verir. `const` imzanın parçasıdır, iki yerde de olmalı.
- Okuyan metotları `const` yapmayı unutursam `const&` ile aldığım nesnede çağıramam: `rapor()` içindeki `g.ortalama()` "passing 'const ...' discards qualifiers" hatası verir. Alışkanlık: değiştirmeyen her metoda `const`.
- `static` üye olmayan bir değişkeni `YatisGostergesi::maksSag` diye class adıyla okumaya çalışmak hata; normal üyeler her nesnede ayrı olduğu için bir nesne üzerinden (`sabah.maksSag`) erişilir.
- `static int sayac = 0;` diye static üyeyi class içinde `inline` olmadan başlatmak derlenmez; `static inline` yazmak (C++17) ya da class dışında `int YatisGostergesi::sayac = 0;` diye tanımlamak gerekir.
