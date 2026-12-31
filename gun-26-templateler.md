# Gün 26: Template'ler

Bugün öğrendiklerim:
- **Template**: tipi sonradan doldurulan bir "kalıp". Benzetme: **kek kalıbı**. Kalıp bir kere yapılır; içine çikolatalı hamur dökersen çikolatalı, limonlu dökersen limonlu kek çıkar. `template <typename T>` yazdığında `T` o boşluk; `enBuyuk(3, 7)` dediğinde derleyici `T = int` için, `enBuyuk(2.5, 1.5)` dediğinde `T = double` için ayrı bir fonksiyon **kendisi üretir**.
- Dün kullandığımız `std::vector<double>`, `std::array<double, 4>`, `std::max_element` hepsi template. Köşeli parantezdeki `<double>` o kalıba verilen tip. Gün 9'daki overloading'de her tip için aynı fonksiyonu elle tekrar yazıyorduk; template bu tekrarı bitirir.
- **Fonksiyon template'i**: `template <typename T> T enBuyuk(T a, T b)`. Tip çoğu zaman argümanlardan **çıkarılır**; gerekirse açıkça yazarsın: `enBuyuk<double>(3, 2.5)`.
- **Class template'i**: `template <typename T, std::size_t N> class Halka { std::array<T, N> veri; ... };`. Tipin yanında **sayı** da parametre olabilir (`N`); boyut derleme anında belli olur, heap gerekmez.
- **C#'tan fark**: C# generic'leri çalışma anında tek kod, kısıtı `where T : IComparable` ile baştan söylersin. C++ template'i **derleme anında her tip için ayrı kod üretir** ve kısıt yazmazsan "kullanabildiğin kadar" çalışır: `T` için `>` tanımlı değilse hata ancak o tiple çağırınca çıkar (ve uzun olur).
- Template kodu genelde **header dosyasında** tam haliyle durur, çünkü derleyici kalıbı her kullanıldığı yerde görmek zorunda.

```cpp
#include <array>
#include <cstddef>
#include <iostream>
#include <string>

template <typename T>
T enBuyuk(T a, T b) {
    return (a > b) ? a : b;
}

// Son N olcumu tutan dongusel tampon: heap yok, boyut derleme aninda belli
template <typename T, std::size_t N>
class Halka {
public:
    void ekle(const T& x) {
        veri[bas] = x;
        bas = (bas + 1) % N;
        if (adet < N) ++adet;
    }
    std::size_t boyut() const { return adet; }
    T maks() const {                       // adet > 0 varsayar
        T m = veri[0];
        for (std::size_t i = 1; i < adet; ++i) m = enBuyuk(m, veri[i]);
        return m;
    }
private:
    std::array<T, N> veri{};
    std::size_t bas = 0;
    std::size_t adet = 0;
};

int main() {
    std::cout << enBuyuk(3, 7) << '\n';                 // T = int
    std::cout << enBuyuk(38.5, 44.0) << '\n';           // T = double
    std::cout << enBuyuk<double>(3, 2.5) << '\n';       // tipi acikca sec
    std::cout << enBuyuk(std::string("R25"), std::string("R3")) << '\n';

    Halka<double, 4> yatislar;                          // son 4 yatis
    for (double a : {12.5, 44.5, 38.0, 27.0, 41.0, 30.0}) yatislar.ekle(a);
    std::cout << yatislar.boyut() << " olcum, son maks: "
              << yatislar.maks() << " derece\n";

    Halka<int, 3> devirler;                             // ayni kalip, baska tip
    for (int d : {8000, 11500, 9500}) devirler.ekle(d);
    std::cout << "Maks devir: " << devirler.maks() << " rpm\n";
    return 0;
}
```

Çıktı:
```
7
44
3
R3
4 olcum, son maks: 41 derece
Maks devir: 11500 rpm
```

`44.5` son dört ölçümün dışında kaldığı için maks `41` oldu: halka en eskiyi ezdi. `"R3" > "R25"` çünkü string'ler harf harf karşılaştırılır ve `'3' > '2'`.

ESP32 bağlantısı: Dün "son 50 ölçümü `std::array` ve döngüsel indeksle tut" demiştik; işte `Halka` o fikrin tekrar kullanılabilir hali. R25 göstergesinde `Halka<float, 50> yatis;` ve `Halka<uint16_t, 20> devir;` aynı kodu paylaşır, ikisi de statik bellekte durur, `loop()` içinde hiç `new` olmaz. Arduino'daki `max()`, `constrain()` gibi yardımcılar da aslında bu tarz template'ler.

⚠️ Tuzak:
- **Karışık tipler**: `enBuyuk(3, 2.5)` derlenmez: `T` hem `int` hem `double` olamaz. Ya `enBuyuk<double>(3, 2.5)` yaz ya da iki argümanı aynı tipe getir.
- **`>`'si olmayan tip**: `enBuyuk(olcum1, olcum2)` (Gün 24'teki `Olcum` struct'ı) uzun ve korkutucu bir hata verir. Hata mesajında "required from here" satırını ara: asıl sorun orada.
- **Template'i .cpp'ye gömmek**: tanımı `.cpp`'de, bildirimi `.h`'de bırakırsan "undefined reference" linker hatası alırsın. Template'in gövdesi header'da olmalı.
- **Kod şişmesi**: her farklı `T`/`N` ayrı kopya üretir. `Halka<float, 50>`, `Halka<float, 51>` bile ayrı sınıflar. ESP32'de flash sınırlı; gereksiz çeşit çoğaltma.
- **String literal tuzağı**: `enBuyuk("R25", "R3")` yazarsan `T = const char*` olur ve **adresleri** karşılaştırır (Gün 22). Metin karşılaştırmak için `std::string` kullan.
