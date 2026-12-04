# Gün 10: Diziler

Bugün öğrendiklerim:
- Dizi = aynı tipte, bellekte yan yana duran sabit sayıda eleman: `int dizi[5];`. Boyut derleme zamanında bilinmeli ve sonradan değişmez.
- İndeks 0'dan başlar; `dizi[5]` elemanlı bir dizide son geçerli indeks `4`. C#'taki gibi sınır kontrolü yok: dışarı taşmak hata fırlatmaz, sessizce belleği bozar (tanımsız davranış).
- `int a[5] = {1, 2};` geri kalanları 0 yapar; `int a[5];` ise (fonksiyon içinde) çöp değerlerle başlar. `int a[5] = {};` hepsini sıfırlar.
- C# dizisinin `.Length`'i yok; boyut için `std::size(dizi)` (C++17, `<iterator>`) ya da bir `constexpr` sabit kullanılır. Elemanları gezmek için range-based for: `for (double d : dizi)`.
- Diziyi fonksiyona verince kopyalanmaz, ilk elemanın adresi gider (pointer'a "çürür"); fonksiyon boyutu bilemez, o yüzden boyut ayrı parametre olarak geçilir. Fonksiyon içindeki değişiklik asıl diziyi değiştirir.
- Bir diziyi `=` ile başka diziye atayamam, `==` ile de karşılaştıramam; eleman eleman yapmam gerekir.

```cpp
#include <iostream>
#include <iterator>

double enBuyuk(const double aci[], int adet) {
    double maks = aci[0];
    for (int i = 1; i < adet; i++) {
        if (aci[i] > maks) {
            maks = aci[i];
        }
    }
    return maks;
}

int main() {
    // ESP32'den gelen son 6 yatis acisi olcumu (derece)
    double yatis[] = {12.5, 28.0, 41.3, 37.8, 19.2, 5.0};
    constexpr int ADET = static_cast<int>(std::size(yatis));

    double toplam = 0.0;
    for (double d : yatis) {
        toplam += d;
    }

    std::cout << "Olcum sayisi: " << ADET << std::endl;
    std::cout << "Ortalama: " << toplam / ADET << " derece" << std::endl;
    std::cout << "En buyuk: " << enBuyuk(yatis, ADET) << " derece" << std::endl;
    return 0;
}
```
