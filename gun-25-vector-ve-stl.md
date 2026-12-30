# Gün 25: Vector ve STL'e giriş

Bugün öğrendiklerim:
- **`std::vector`** (`<vector>`): boyutu çalışma anında büyüyüp küçülebilen dizi. Benzetme: Gün 23'teki kiralık garajı **sen değil bir vale** yönetiyor: yer lazım olunca daha büyük garaj kiralar, eşyaları taşır, işin bitince anahtarı kendisi geri verir. İçeride hâlâ `new[]`/`delete[]` var, ama artık senin işin değil. Scope bitince bellek **kendiliğinden** geri verilir (destructor, Gün 17).
- Temel işlemler: `v.push_back(x)` sona ekler, `v.size()` eleman sayısı, `v[i]` erişim (kontrolsüz), `v.at(i)` erişim (sınır dışıysa hata fırlatır), `v.back()` son eleman, `v.pop_back()` sonuncuyu siler, `v.clear()` hepsini siler, `v.empty()` boş mu.
- **C#'tan fark**: `std::vector<double>` ≈ C#'taki `List<double>`. Ama C++'ta vector bir **değer tipi**: `auto b = a;` bütün elemanları **kopyalar** (Gün 12, 24). Fonksiyona sadece okumak için `const std::vector<double>&`, değiştirmek için `std::vector<double>&` ile geçir.
- **Range-based for**: `for (double x : v)` C#'taki `foreach` gibi. Elemanı değiştireceksen `for (double& x : v)`, büyük nesnelerde salt okuma için `for (const Olcum& o : v)`.
- **STL** (Standard Template Library) üç parçadan oluşur: **konteynerler** (`vector`, `array`, `map`...), **iterator'lar** (konteynerin içinde gezen "imleç": `v.begin()`, `v.end()`), **algoritmalar** (`<algorithm>`: `std::sort`, `std::max_element`, `std::count_if`...). Algoritmalar konteyneri değil, `begin`/`end` aralığını alır.
- Kapasiteyi önceden biliyorsan `v.reserve(n)` ile yer ayır: eklerken tekrar tekrar taşıma (yeniden ayırma) olmaz. Sabit boyut yeterliyse `std::array<double, 4>` (`<array>`): heap kullanmaz, gömülü için ideal.

```cpp
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

struct Viraj {
    int no = 0;
    double yatis = 0.0;   // derece
};

double ortalama(const std::vector<double>& v) {   // kopyalamadan oku
    if (v.empty()) return 0.0;
    return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
}

int main() {
    std::vector<double> yatislar;          // bos baslar
    yatislar.reserve(8);
    for (double a : {12.5, 38.0, 44.5, 27.0, 41.0}) yatislar.push_back(a);

    std::cout << yatislar.size() << " olcum, ortalama "
              << ortalama(yatislar) << " derece\n";

    auto enBuyuk = std::max_element(yatislar.begin(), yatislar.end());
    std::cout << "Maks yatis: " << *enBuyuk << '\n';   // iterator -> * ile deger

    long sert = std::count_if(yatislar.begin(), yatislar.end(),
                              [](double a) { return a > 40.0; });
    std::cout << "40 derece ustu: " << sert << " viraj\n";

    std::vector<double> sirali = yatislar;  // tam kopya
    std::sort(sirali.begin(), sirali.end());
    std::cout << "Sirali:";
    for (double a : sirali) std::cout << ' ' << a;
    std::cout << "\nOrijinalin ilki hala: " << yatislar[0] << '\n';

    std::vector<Viraj> tur;                 // struct'lardan vector
    tur.push_back({1, 38.0});
    tur.push_back({2, 44.5});
    for (const Viraj& v : tur)
        std::cout << "Viraj " << v.no << ": " << v.yatis << '\n';
    return 0;
}   // burada butun vector'ler bellegi kendisi geri verir: delete yok
```

Çıktı:
```
5 olcum, ortalama 32.6 derece
Maks yatis: 44.5
40 derece ustu: 2 viraj
Sirali: 12.5 27 38 41 44.5
Orijinalin ilki hala: 12.5
Viraj 1: 38
Viraj 2: 44.5
```

`[](double a) { return a > 40.0; }` bir **lambda**: yerinde yazılan küçük isimsiz fonksiyon. C#'taki `a => a > 40.0` ile aynı fikir; LINQ'daki `Count(a => a > 40)`'un C++ karşılığı `std::count_if`.

ESP32 bağlantısı: R25 göstergesinde son 50 yatış ölçümünü tutup ekrana "son turun maksimumu" yazmak istiyorsun. `loop()` içinde sınırsız `push_back` yaparsan heap yavaş yavaş dolar (Gün 23'teki kural). Doğrusu: `setup()`'ta `olcumler.reserve(50);` yap, `size()` 50'ye ulaşınca eskisini at ya da sabit `std::array<float, 50>` ile döngüsel bir indeks kullan. Böylece çalışırken hiç yeni bellek ayrılmaz.

⚠️ Tuzak:
- **`v[i]` ile sınır dışı**: `v[5]` (5 elemanlı vector'de) kontrol edilmez, tanımsız davranış. C#'taki gibi exception yok. Emin değilsen `v.at(i)` kullan.
- **Gezerken eklemek/silmek**: `for (double a : v) v.push_back(a);` → vector yeniden ayırma yapınca iterator'lar geçersizleşir, çökme. Gezerken boyutu değiştirme.
- **`size()` işaretsiz**: `v.size()` `std::size_t` döndürür. `for (int i = 0; i < v.size(); ++i)` `-Wall -Wextra` ile uyarı verir; `v.size() - 1` boş vector'de dev bir sayıya döner. Range-for ya da `std::size_t i` kullan.
- **Kazara kopya**: `void ciz(std::vector<double> v)` her çağrıda tüm vector'ü kopyalar. Okumak için `const&`.
- **`end()` bir eleman değil**: `end()` son elemanın **bir sonrasını** gösterir; `*v.end()` tanımsız. Boş vector'de `*std::max_element(...)` da `end()` döndürür, önce `empty()` kontrol et.
