# Gün 17: Constructor ve destructor

Bugün öğrendiklerim:
- **Constructor** nesne doğarken, **destructor** nesne ölürken otomatik çalışan özel metot. Benzetme: motoru kontağı çevirip çalıştırmak (gösterge test ışıkları yanar, değerler sıfırlanır) constructor; kontağı kapatınca son trip'i kaydedip ekranı söndürmek destructor. İkisini de ben çağırmam, olay olunca kendiliğinden olur.
- Constructor'ın adı class adıyla aynı, dönüş tipi yok (C# ile aynı). Üyeleri gövdede atamak yerine **başlatma listesi** ile kurmak C++ alışkanlığı: `Gosterge(double esik) : esik(esik), olcum(0) { }`. `:` sonrası üyeler daha doğarken değer alır; gövdedeki atama ise önce doğup sonra değişmek demek. `const` ve referans üyeler **sadece** listede başlatılabilir.
- Constructor'lar da overload edilebilir (Gün 9): parametresiz, tek parametreli vs. **Bir tane bile constructor yazarsam derleyici parametresiz olanı artık otomatik üretmez**; lazımsa `Gosterge() = default;` ile geri isterim.
- **Destructor** `~Gosterge()` şeklinde: parametresiz, dönüş tipsiz, tek tane. **En büyük C# farkı:** C#'ta finalizer'ın ne zaman çalışacağı GC'ye kalmış; C++'ta nesne scope'tan çıktığı **anda** (Gün 13) çalışır, kesin ve tahmin edilebilir. Buna **RAII** deniyor: kaynağı constructor'da al, destructor'da bırak. C#'taki `using`/`Dispose`'un her nesnede otomatik hali gibi.
- Yerel nesneler oluşturulma sırasının **tersine** yok edilir: önce doğan en son ölür (yığın mantığı).
- `explicit` tek parametreli constructor'ın gizli dönüşümünü engeller: `explicit Gosterge(double esik)` yoksa `Gosterge g = 45.0;` bile derlenir.

```cpp
#include <iostream>
#include <string>

class Gosterge {
public:
    const std::string ad;  // const uye: sadece baslatma listesinde kurulur
    double esik;
    double maks;

    explicit Gosterge(const std::string& ad, double esik = 45.0)
        : ad(ad), esik(esik), maks(0.0) {  // baslatma listesi
        std::cout << "[" << ad << "] kontak acik, esik " << esik << '\n';
    }

    ~Gosterge() {  // scope bitince OTOMATIK
        std::cout << "[" << ad << "] kontak kapali, maks yatis " << maks << " kaydedildi\n";
    }

    void kaydet(double aci) {
        if (aci < 0) aci = -aci;
        if (aci > maks) maks = aci;
        if (aci > esik) std::cout << "  UYARI: " << aci << " > " << esik << '\n';
    }
};

int main() {
    Gosterge ana("ana");
    ana.kaydet(-38.0);
    {
        Gosterge test("test", 30.0);  // ikinci constructor kullanimi
        test.kaydet(33.5);
    }  // <- "test" BURADA olur, main bitmeden
    ana.kaydet(47.0);
    std::cout << "main bitiyor\n";
    return 0;
}  // <- "ana" burada olur
```

Çıktı:
```
[ana] kontak acik, esik 45
[test] kontak acik, esik 30
  UYARI: 33.5 > 30
[test] kontak kapali, maks yatis 33.5 kaydedildi
  UYARI: 47 > 45
main bitiyor
[ana] kontak kapali, maks yatis 47 kaydedildi
```

ESP32 bağlantısı: bir `ImuSensor` class'ı constructor'da I2C'yi başlatıp sensörü uyandırabilir, destructor'da uyku moduna alabilir. Nesne kullanıldığı blok bitince "kapatmayı unuttum" diye bir şey kalmaz.

⚠️ Tuzak:
- Başlatma listesi **yazdığım sırayla değil, üyelerin class'ta tanımlandığı sırayla** çalışır. `: maks(esik * 2), esik(e)` yazarsam ve `maks` class'ta `esik`'ten önce tanımlıysa, `maks` henüz çöp olan `esik`'ten hesaplanır. `-Wall` bunu `-Wreorder` uyarısıyla yakalar; listeyi tanım sırasıyla yaz.
- Constructor yazdıktan sonra `Gosterge dizi[3];` veya `Gosterge g;` yazmak hata verir: parametresiz constructor artık yok. `= default` ile ekle ya da tüm parametrelere varsayılan değer ver.
- Destructor ancak nesne gerçekten scope'tan çıkınca çalışır. `main` içindeki nesneler `return`'den sonra ölür; Arduino'nun `loop()` içinde oluşturduğum nesne ise **her turda** doğup ölür, yani her döngüde constructor/destructor yeniden çalışır. Kalıcı olacaksa global ya da `setup()` dışına koy.
- Destructor'ı elle çağırmak (`ana.~Gosterge();`) neredeyse hiç yapılmaz: scope sonunda bir kez daha çalışır ve iki kez "kapatmış" olursun.
