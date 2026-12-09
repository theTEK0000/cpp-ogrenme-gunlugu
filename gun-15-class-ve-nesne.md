# Gün 15: Class ve nesne

Bugün öğrendiklerim:
- **Class** bir kalıp (plan), **nesne** o kalıptan üretilmiş somut şey. Benzetme: "Yamaha R25" bir model tanımı (class); garajdaki benim motorum ise o modelden çıkmış bir nesne. Aynı class'tan istediğim kadar nesne üretebilirim, her birinin kendi verisi olur.
- Tanım `class Motor { ... };` şeklinde ve **kapanış süslü parantezinden sonra `;` şart**. C#'ta bu noktalı virgül yok; unutunca derleyici çoğu zaman bir *sonraki* satırda anlamsız hata verir.
- `public:` / `private:` C#'taki gibi her üyeye tek tek değil, **etiket (bölüm)** olarak yazılır: etiketten sonraki her şey o erişimde olur. Class'ta varsayılan erişim `private`. `struct` ile `class` arasındaki tek fark: `struct`'ta varsayılan `public` (C#'taki değer tipi/referans tipi farkı **yok**).
- Nesne oluşturmak için `new` gerekmez: `Motor r25;` yazınca nesne hemen yığında (stack) oluşur, scope bitince yok olur (Gün 13). C#'taki `var r25 = new Motor();` yerine bu.
- **En büyük C# farkı:** `Motor b = a;` C++'ta nesnenin **kopyasını** üretir. `b`'yi değiştirmek `a`'yı etkilemez. C#'ta iki değişken aynı nesneyi gösterirdi. Paylaşmak istersem referans kullanırım: `Motor& b = a;` (Gün 12).
- Nesneyi fonksiyona verirken de aynı kural geçerli: değerle verirsem kopyalanır. Okumak için `const Motor&`, değiştirmek için `Motor&`.

```cpp
#include <iostream>
#include <string>

class Motor {
public:
    std::string model = "Yamaha R25";
    double maksYatis = 0.0;  // uye degiskenlere varsayilan deger verilebilir

    void yatisKaydet(double aci) {
        if (aci > maksYatis) {
            maksYatis = aci;
        }
    }
};  // <- bu noktali virgulu unutma!

void rapor(const Motor& m) {  // kopyalamadan oku
    std::cout << m.model << " - maks yatis: " << m.maksYatis << " derece\n";
}

int main() {
    Motor benim;          // new yok, nesne hazir
    benim.yatisKaydet(32.5);
    benim.yatisKaydet(41.0);

    Motor kopya = benim;  // KOPYA! C#'taki gibi ayni nesne degil
    kopya.yatisKaydet(55.0);

    Motor& takmaAd = benim;  // bu ise ayni nesne
    takmaAd.model = "R25 (garaj)";

    rapor(benim);  // R25 (garaj) - maks yatis: 41
    rapor(kopya);  // Yamaha R25 - maks yatis: 55
    return 0;
}
```

⚠️ Tuzak:
- `Motor m();` yazmak nesne **oluşturmaz**; derleyici bunu "Motor döndüren `m` adında fonksiyon" sanar (*most vexing parse*). Doğrusu `Motor m;` veya `Motor m{};`.
- Class'a varsayılan değer vermediğim `int`/`double` üyeler, yerel değişkenler gibi **çöp değerle** başlar. C#'taki otomatik `0` yok. Ya yukarıdaki gibi `= 0.0` yaz ya da yarın göreceğimiz yollarla başlat.
- ESP32 kodunda `void guncelle(Sensor s)` yazarsam her çağrıda bütün sensör nesnesi kopyalanır ve değişiklikler kopyada kalır. Neredeyse her zaman `Sensor& s` istenir.
