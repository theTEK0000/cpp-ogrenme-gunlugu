# Gün 12: Değer ve referansla çağırma

Bugün öğrendiklerim:
- Varsayılan **değerle çağırma** (pass by value): parametre, gönderilen değişkenin **kopyası**. Fonksiyon içinde değiştirirsem asıl değişken etkilenmez. C#'tan farkı: C++'ta `std::string` gibi sınıf tipleri de kopyalanır, C#'taki gibi referans paylaşılmaz.
- **Referansla çağırma** (pass by reference): `void f(int& x)`. `x` asıl değişkenin takma adıdır; değişiklik dışarıya yansır. C#'taki `ref` gibi ama çağıran tarafta ek bir kelime yazılmaz: `f(sayac);`.
- Referans tanımlanırken bir değişkene bağlanmak zorunda ve sonradan başka değişkene bağlanamaz. `f(5)` gibi bir literal, `int&` parametreye verilemez.
- **`const` referans** (`const std::string& s`): kopyalama maliyeti yok, ama değiştirmek de yasak. Büyük nesneleri (string, ileride class'lar) okumak için standart yol. `int`, `double`, `bool` gibi küçük tipleri değerle geçmek yeterli.
- Bir fonksiyondan birden fazla sonuç almak için referans parametreler kullanılabilir (C#'taki `out` gibi).
- Yerel bir değişkene referans **döndürmek** tehlikeli: fonksiyon bitince değişken yok olur, referans boşluğu gösterir (dangling reference).

```cpp
#include <iostream>
#include <string>

// Degerle: kopya uzerinde calisir, asil deger degismez
void kalibreEtKopya(double aci) {
    aci -= 1.5;
}

// Referansla: asil degiskeni duzeltir
void kalibreEt(double& aci, double ofset) {
    aci -= ofset;
}

// const referans: kopyalamadan oku, degistirme
void yazdir(const std::string& etiket, double aci) {
    std::cout << etiket << ": " << aci << " derece" << std::endl;
}

// Iki sonucu referans parametrelerle dondur (C#'taki out gibi)
void minMaks(const double olcum[], int adet, double& enKucuk, double& enBuyuk) {
    enKucuk = olcum[0];
    enBuyuk = olcum[0];
    for (int i = 1; i < adet; i++) {
        if (olcum[i] < enKucuk) enKucuk = olcum[i];
        if (olcum[i] > enBuyuk) enBuyuk = olcum[i];
    }
}

int main() {
    double yatis = 42.0;  // IMU ham okumasi, 1.5 derece kayik

    kalibreEtKopya(yatis);
    yazdir("Kopya ile", yatis);   // 42

    kalibreEt(yatis, 1.5);
    yazdir("Referans ile", yatis); // 40.5

    double tur[] = {12.0, -35.5, 40.5, -22.0, 8.0};
    double sol = 0.0, sag = 0.0;
    minMaks(tur, 5, sol, sag);
    std::cout << "En sol: " << sol << ", en sag: " << sag << std::endl;
    return 0;
}
```
