# Gün 23: Dinamik bellek (new, delete)

Bugün öğrendiklerim:
- **Stack ve heap**: şimdiye kadarki yerel değişkenler **stack**'teydi; scope bitince kendiliğinden silinir (Gün 13). **Heap**'teki nesneyi ise sen istersin, sen geri verirsin. Benzetme: stack, otoparkın **saatlik bölümü**: çıkınca yer otomatik boşalır. Heap ise **kiralık garaj**: anahtarı (pointer) sen alırsın, geri vermezsen garaj sonsuza kadar dolu kalır.
- **`new`** heap'te nesne oluşturur ve **adresini** döndürür: `Imu* p = new Imu();`. İşin bitince **`delete p;`**. Dizi için `new double[n]` → mutlaka **`delete[] p;`**. Dizinin boyutu çalışma anında belli olabilir; stack dizisinde (Gün 10) sabit olmak zorundaydı.
- **C#'tan fark**: C#'ta `new` yazarsın, gerisini **garbage collector** halleder. C++'ta GC yok: her `new`'in tam bir `delete`'i olmalı. Unutursan **memory leak**, iki kere yaparsan **double free** (çökme).
- `delete`, nesnenin **destructor**'ını çağırır (Gün 17). Taban pointer'ı üzerinden siliyorsan destructor **`virtual`** olmalı (Gün 20'nin sözü): yoksa türeyenin destructor'ı çalışmaz.
- `delete`'ten sonra pointer hâlâ eski adresi tutar (dangling). İyi alışkanlık: `p = nullptr;`. `delete nullptr;` güvenlidir, hiçbir şey yapmaz.
- Modern C++'ta çıplak `new`/`delete` nadiren yazılır: `std::vector` (Gün 25) ve `std::unique_ptr` (akıllı pointer, `<memory>`) belleği **kendisi** geri verir. Bugün mekanizmayı öğreniyoruz ki onların neyi çözdüğünü anlayalım.

```cpp
#include <iostream>

class Sensor {
public:
    virtual ~Sensor() { std::cout << "~Sensor\n"; }
    virtual double oku() const = 0;
};

class Imu : public Sensor {
public:
    ~Imu() override { std::cout << "~Imu (I2C kapatildi)\n"; }
    double oku() const override { return 41.5; }
};

Sensor* sensorOlustur(bool takili) {
    if (!takili) return nullptr;
    return new Imu();            // heap'te: fonksiyon bitince yasamaya devam eder
}

int main() {
    // 1) Tek nesne
    Sensor* s = sensorOlustur(true);
    if (s) std::cout << "Yatis: " << s->oku() << " derece\n";
    delete s;                    // once ~Imu, sonra ~Sensor (virtual sayesinde)
    s = nullptr;

    // 2) Boyutu calisma aninda belli olan dizi
    int n = 4;                   // ornegin kullanicidan ya da ayardan gelir
    double* kayit = new double[n];
    for (int i = 0; i < n; ++i) kayit[i] = i * 10.5;

    double toplam = 0.0;
    for (int i = 0; i < n; ++i) toplam += kayit[i];
    std::cout << "Ortalama: " << toplam / n << '\n';

    delete[] kayit;              // new[] -> delete[]
    kayit = nullptr;
    return 0;
}
```

Çıktı:
```
Yatis: 41.5 derece
~Imu (I2C kapatildi)
~Sensor
Ortalama: 15.75
```

Dikkat: `sensorOlustur()` içinde stack'te `Imu imu; return &imu;` yazsaydık dangling pointer olurdu (Gün 22). `new` ile oluşturulan nesne fonksiyondan sağ çıkar, ama artık onu silmek **çağıranın** sorumluluğu. Bu "kim siliyor?" sorusu C++'ın en büyük derdi.

ESP32 bağlantısı: ESP32'de heap yaklaşık 300 KB civarında ve hiç yeniden başlamadan günlerce çalışabilir. Ana `loop()` içinde her turda `new` yapıp `delete`'i unutursan, gösterge bir saat sonra "out of memory" ile reset atar. Yaygın gömülü kural: **gereken her şeyi `setup()`'ta bir kere ayır, `loop()`'ta ayırma.** Kalan belleği `ESP.getFreeHeap()` ile seri porta yazdırıp leak olup olmadığını izleyebilirsin.

⚠️ Tuzak:
- **`new[]` ile `delete` karıştırmak**: `new double[n]` → `delete[]`; `new Imu()` → `delete`. Yanlış eşleşme tanımsız davranış; derleyici çoğu zaman uyarmaz.
- **Erken `return` ile leak**: `new` ile `delete` arasında bir `return` ya da exception varsa `delete` hiç çalışmaz. `std::unique_ptr` gibi akıllı pointer'ların varlık sebebi tam olarak bu: scope bitince kendileri `delete` eder.
- **Double free**: aynı adresi iki pointer tutuyorsa ve ikisi de `delete` ediyorsa çökme. Sildikten sonra `nullptr` atamak en azından aynı pointer'la tekrarı zararsız yapar.
- **Sildikten sonra kullanmak** (use-after-free): `delete s; s->oku();` derlenir, bazen "çalışıyor" gibi görünür, sonra rastgele çöker. En sinsi hata türü.
- **Gereksiz `new`**: C#'tan gelen refleksle `Imu* imu = new Imu();` yazma. Nesne sadece bu scope'ta lazımsa `Imu imu;` yeterli, daha hızlı ve leak imkânsız. Heap'i sadece ömür ya da boyut stack'e uymuyorsa kullan.
