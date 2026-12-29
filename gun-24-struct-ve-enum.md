# Gün 24: Struct ve enum

Bugün öğrendiklerim:
- **`struct`**: birlikte anlam taşıyan verileri tek pakette toplar. Benzetme: motosikletin **gösterge ekranındaki tek bir satır**: hız, devir, yatış açısı, vites. Ayrı ayrı değişken yerine `Olcum o;` diye tek "paket" taşırsın. Gün 15'ten beri yazdığımız `class` ile **neredeyse aynı şey**: tek fark, `struct`'ta üyeler varsayılan olarak **`public`**, `class`'ta **`private`**.
- Kullanım alışkanlığı: davranışı ve korunacak kuralı (encapsulation, Gün 18) olan şeye **class**; sadece veri taşıyan "kutuya" **struct**. Üyelere varsayılan değer verebilir, `{}` ile hızlıca doldurabilirsin: `Olcum o{87.0, 9000, 35.5, 4};`.
- **C#'tan fark**: C#'ta `struct` **değer tipi**, `class` **referans tipi**; ikisi gerçekten farklı şeyler. C++'ta **ikisi de değer tipi**: atama ve fonksiyona değerle geçirme **kopyalar** (Gün 12). Hangisini seçtiğin bellekte hiçbir şeyi değiştirmez, sadece varsayılan erişimi.
- **`enum class`**: sınırlı sayıda seçeneği isimle ifade eder: `enum class Mod { Normal, Pist, Yagmur };`. Değerlere `Mod::Pist` diye erişilir, **int'e kendiliğinden dönüşmez**. C#'taki `enum`'a en çok bu benzer.
- Eski stil **düz `enum`** (`enum Mod { Normal, ... };`) isimleri dışarı saçar ve int'e sessizce dönüşür; iki farklı enum'da `Normal` varsa çakışır. Yeni kodda hep **`enum class`** yaz.
- Gömülüde yer kazanmak için alttaki tipi seçebilirsin: `enum class Mod : std::uint8_t { ... };` → her değer 1 byte. Sayıya çevirmek gerekirse açıkça: `static_cast<int>(mod)`.

```cpp
#include <cstdint>
#include <iostream>

enum class SurusModu : std::uint8_t { Normal, Pist, Yagmur };

struct Olcum {
    double hiz = 0.0;        // km/s
    int devir = 0;
    double yatis = 0.0;      // derece
    SurusModu mod = SurusModu::Normal;
};

const char* modAdi(SurusModu m) {
    switch (m) {
        case SurusModu::Normal: return "Normal";
        case SurusModu::Pist:   return "Pist";
        case SurusModu::Yagmur: return "Yagmur";
    }
    return "?";
}

double yatisSiniri(SurusModu m) {
    switch (m) {
        case SurusModu::Pist:   return 50.0;
        case SurusModu::Yagmur: return 30.0;
        default:                return 42.0;
    }
}

void ekranaYaz(const Olcum& o) {      // buyuk paket: const referansla gec
    std::cout << modAdi(o.mod) << " | " << o.hiz << " km/s | "
              << o.devir << " rpm | " << o.yatis << " derece";
    if (o.yatis > yatisSiniri(o.mod)) std::cout << "  << DIKKAT";
    std::cout << '\n';
}

int main() {
    Olcum viraj{87.0, 9000, 35.5, SurusModu::Yagmur};
    Olcum kopya = viraj;              // C++'ta struct da kopyalanir
    kopya.mod = SurusModu::Pist;

    ekranaYaz(viraj);                 // Yagmur: sinir 30 -> uyari
    ekranaYaz(kopya);                 // Pist: sinir 50 -> sorun yok

    Olcum bos;                        // varsayilan degerler
    ekranaYaz(bos);

    std::cout << "Mod kodu: " << static_cast<int>(kopya.mod)
              << ", Olcum boyutu: " << sizeof(Olcum) << " byte\n";
    return 0;
}
```

Çıktı (boyut platforma göre değişebilir):
```
Yagmur | 87 km/s | 9000 rpm | 35.5 derece  << DIKKAT
Pist | 87 km/s | 9000 rpm | 35.5 derece
Normal | 0 km/s | 0 rpm | 0 derece
Mod kodu: 1, Olcum boyutu: 32 byte
```

Dikkat: `kopya`'nın modunu değiştirmek `viraj`'ı etkilemedi. C#'ta `class` olsaydı ikisi aynı nesneyi gösterirdi; C++'ta paylaşım istiyorsan açıkça referans ya da pointer (Gün 22) kullanırsın.

ESP32 bağlantısı: R25 göstergesinde ekrandaki menü durumunu `enum class Ekran : std::uint8_t { Yatis, Hiz, MaxYatis, Ayarlar };` diye tutup butona her basışta `switch` ile bir sonrakine geçmek, `int ekran = 2;` gibi "sihirli sayılardan" çok daha okunaklı. Sensörden gelen ölçümü de `Olcum` gibi bir struct'a koyup SD karta ya da BLE ile telefona **tek paket** halinde yollayabilirsin.

⚠️ Tuzak:
- **Struct tanımından sonra noktalı virgül**: `struct Olcum { ... };` → sondaki `;` unutulursa hata mesajı bambaşka bir satırı gösterir. C#'ta bu `;` yok, refleks hatası.
- **Başlatılmamış üye**: varsayılan değer vermeden `Olcum o;` yazarsan `hiz` ve `devir` çöp değer olabilir. Ya üyelere `= 0` ver, ya `Olcum o{};` yaz.
- **`enum class`'ı doğrudan yazdırmak**: `std::cout << mod;` derlenmez (int'e kendiliğinden dönmez). `static_cast<int>` ya da `modAdi()` gibi bir fonksiyon kullan.
- **`switch`'te eksik `case`**: enum'a yeni değer ekleyip `switch`'i güncellemeyi unutmak. `default` yazmazsan `-Wall` eksik case için uyarır; bu uyarı senin dostun.
- **Büyük struct'ı değerle geçirmek**: her çağrıda kopyalanır. Sadece okuyacaksan `const Olcum&` (Gün 12).
