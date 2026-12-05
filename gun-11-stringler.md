# Gün 11: String'ler

Bugün öğrendiklerim:
- `std::string` (`<string>` başlığı) metni tutan, boyu gerektiğinde büyüyen bir sınıf. C#'taki `string`'den en büyük farkı: **değiştirilebilir** (mutable). `s[0] = 'X';` ya da `s += "abc";` aynı nesneyi değiştirir.
- Atama (`=`) ve fonksiyona değer olarak verme **kopya** oluşturur; C#'taki gibi aynı nesneyi paylaşmazlar. Karşılaştırma `==` ile yapılır ve içeriğe bakar.
- Faydalı üyeler: `size()`/`length()`, `empty()`, `substr(baslangic, uzunluk)`, `find(...)` (bulamazsa `std::string::npos` döner, C#'taki `-1` değil), `push_back`, `clear()`.
- `std::cin >> s` boşlukta durur, tek kelime okur. Tüm satır için `std::getline(std::cin, s)`.
- Sayı ↔ metin: `std::to_string(42)`, `std::stoi("42")`, `std::stod("3.14")`. Geçersiz metinde `stoi` exception fırlatır.
- `"abc"` literal'i aslında `std::string` değil, `const char[4]` (C tarzı dizi). `"a" + "b"` derlenmez; en az bir tarafın `std::string` olması gerekir.

```cpp
#include <iostream>
#include <string>

int main() {
    // ESP32'nin seri porttan gonderdigi satir: "YATIS:41.3;HIZ:87"
    std::string satir = "YATIS:41.3;HIZ:87";

    std::size_t ayrac = satir.find(';');
    if (ayrac == std::string::npos) {
        std::cout << "Hatali paket!" << std::endl;
        return 1;
    }

    std::string yatisKismi = satir.substr(0, ayrac);   // "YATIS:41.3"
    std::string hizKismi = satir.substr(ayrac + 1);    // "HIZ:87"

    double yatis = std::stod(yatisKismi.substr(yatisKismi.find(':') + 1));
    int hiz = std::stoi(hizKismi.substr(hizKismi.find(':') + 1));

    std::string mesaj = "R25 -> " + std::to_string(hiz) + " km/s, yatis ";
    mesaj += (yatis > 40.0) ? "YUKSEK" : "normal";

    std::cout << mesaj << " (" << mesaj.size() << " karakter)" << std::endl;
    return 0;
}
```
