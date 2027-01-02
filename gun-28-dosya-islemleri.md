# Gün 28: Dosya okuma ve yazma

Bugün öğrendiklerim:
- **Dosya akışı (file stream)**: Gün 3'teki `std::cout`'un dosyaya giden kardeşi. Benzetme: **seyir defteri**. `std::ofstream` defteri yazmak için açar, `std::ifstream` okumak için açar; kalem aynı kalem: `<<` ile yazar, `>>` ve `std::getline` ile okursun. Hepsi `<fstream>`'de.
- **Açıldı mı kontrolü şart**: `std::ifstream dosya("tur.csv"); if (!dosya) { ... }`. Dosya yoksa C#'taki gibi exception **fırlamaz**; akış sessizce "bozuk" duruma geçer ve sonraki okumalar boş döner. İstersen Gün 27'deki gibi kendin `throw std::runtime_error(...)` edersin.
- **Satır satır okuma**: `while (std::getline(dosya, satir))` kalıbı. Satırı parçalamak için `std::istringstream` (`<sstream>`): string'i küçük bir "sanal dosya" gibi okur; `std::getline(ss, parca, ',')` ile virgülden böler.
- **Kapatmayı unutamazsın**: dosya nesnesi scope'tan çıkınca destructor dosyayı kapatır ve tamponu diske boşaltır (Gün 17 RAII). C#'taki `using (var sw = new StreamWriter(...))` bloğunun karşılığı, sadece blok yazmana gerek yok.
- **Mod seçimi**: varsayılan `std::ofstream` dosyayı **sıfırlar**; sonuna eklemek için `std::ofstream log("tur.csv", std::ios::app);`. Ham veri (ör. sensör dump) için `std::ios::binary`.
- **C#'tan fark**: `File.ReadAllLines` gibi tek satırlık kolaylık yok; döngüyü kendin kurarsın. Karşılığında hangi tipi ne zaman okuduğun tamamen senin kontrolünde.

```cpp
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Olcum {
    double zaman;   // saniye
    double yatis;   // derece
};

void kaydet(const std::string& yol, const std::vector<Olcum>& olcumler) {
    std::ofstream dosya(yol);                    // var olan dosyayi sifirlar
    if (!dosya)
        throw std::runtime_error("yazilamadi: " + yol);
    dosya << "zaman,yatis\n";                    // baslik satiri
    for (const Olcum& o : olcumler)
        dosya << o.zaman << ',' << o.yatis << '\n';
}                                                // burada otomatik kapanir

std::vector<Olcum> yukle(const std::string& yol) {
    std::ifstream dosya(yol);
    if (!dosya)
        throw std::runtime_error("acilamadi: " + yol);
    std::vector<Olcum> sonuc;
    std::string satir;
    std::getline(dosya, satir);                  // basligi atla
    while (std::getline(dosya, satir)) {
        std::istringstream ss(satir);
        Olcum o{};
        char virgul = 0;
        if (ss >> o.zaman >> virgul >> o.yatis && virgul == ',')
            sonuc.push_back(o);
        else
            std::cout << "Bozuk satir atlandi: '" << satir << "'\n";
    }
    return sonuc;
}

int main() {
    try {
        kaydet("tur.csv", {{0.0, 2.5}, {0.5, 18.0}, {1.0, 41.5}, {1.5, 12.0}});

        std::ofstream ek("tur.csv", std::ios::app);   // sonuna ekle
        ek << "2.0,xx\n" << "2.5,-38.5\n";
        ek.close();                                   // okumadan once bosalt

        std::vector<Olcum> tur = yukle("tur.csv");
        double maks = 0.0;
        for (const Olcum& o : tur)
            if (o.yatis > maks) maks = o.yatis;
        std::cout << tur.size() << " olcum okundu, en sert sag yatis: "
                  << maks << " derece\n";
        yukle("yok.csv");
    } catch (const std::exception& e) {
        std::cout << "[Hata] " << e.what() << '\n';
    }
    return 0;
}
```

Çıktı:
```
Bozuk satir atlandi: '2.0,xx'
5 olcum okundu, en sert sag yatis: 41.5 derece
[Hata] acilamadi: yok.csv
```

`ek.close()` satırını ilk seferde yazmamıştım: aynı scope'ta dosya hâlâ açıktı ve son iki satır tamponda bekliyordu, `yukle` onları göremedi. Ya `close()` çağır ya da yazmayı ayrı bir `{ }` bloğuna al ki destructor çalışsın. Bir de `>>` ile okurken `virgul` değişkeni olmadan `ss >> zaman >> yatis` yazarsan virgülde takılır ve `yatis` hiç okunmaz.

ESP32 bağlantısı: ESP32'de `std::ofstream` LittleFS ya da SD kart **mount edildikten sonra** çalışır ve yol bağlama noktasıyla başlar: `std::ofstream log("/sd/tur.csv", std::ios::app);`. R25 göstergesinde her ölçümde dosyayı açıp kapatmak flash'ı yorar ve yavaştır; ölçümleri Gün 26'daki `Halka` tampona biriktirip saniyede bir toplu yazmak daha sağlıklı. Flash'ın yazma ömrü sınırlı, SD kartta ise elektrik kesilirse açık dosya bozulabilir: kontak kapanırken `close()`.

⚠️ Tuzak:
- **Açılışı kontrol etmemek**: yanlış yol yazınca program hata vermez, sadece "0 ölçüm okundu" der. Her açılıştan sonra `if (!dosya)`.
- **`while (!dosya.eof())` döngüsü**: son satırı iki kez işler ya da boş satır okur, çünkü `eof` ancak bir okuma **başarısız olduktan sonra** true olur. Her zaman `while (std::getline(dosya, satir))`.
- **Yanlışlıkla silmek**: `std::ofstream` varsayılan olarak içeriği sıfırlar. Günlük log'a ekliyorsan `std::ios::app` unutma.
- **`>>` ile `getline` karıştırmak**: `dosya >> sayi;` satır sonunu akışta bırakır, hemen ardından `std::getline` boş satır döner (Gün 3'teki `cin` tuzağının aynısı). Arada `dosya >> std::ws;` ya da baştan sona `getline` + `istringstream`.
- **Windows yolları**: `"C:\veri\tur.csv"` içinde `\t` sekme karakteri olur. `"C:/veri/tur.csv"` ya da `R"(C:\veri\tur.csv)"` yaz.
