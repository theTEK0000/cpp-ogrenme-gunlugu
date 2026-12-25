# Gün 20: Polymorphism

Bugün öğrendiklerim:
- **Polymorphism (çok biçimlilik)**: aynı çağrının, nesnenin **gerçek tipine** göre farklı davranması. Benzetme: motosikletteki "çalıştır" düğmesi. Sürücü her motorda aynı düğmeye basar; enjeksiyonlu R25 başka, karbüratörlü eski motor başka şekilde çalışır. Düğme (arayüz) aynı, içerideki iş (gerçek tip) farklı. Dünkü sorunun çözümü: taban referansıyla çağırınca türeyenin metodu çalışsın.
- Tabanda metodu **`virtual`** işaretle, türeyende **`override`** yaz: `virtual void bilgi() const;` → `void bilgi() const override;`. C#'la aynı ikili, tek fark: C#'ta `override` yazmak zorunlu, C++'ta isteğe bağlı ama **mutlaka yaz**; imza tutmazsa derleyici hata verir.
- Polymorphism sadece **referans ya da pointer** üzerinden çalışır (`Motosiklet&`, `Motosiklet*`). Değerle kopyalarsan slicing olur (Gün 19) ve tabanın metodu çalışır. C#'ta class'lar zaten referans olduğu için bu ayrımı hiç düşünmezsin.
- **Saf sanal (pure virtual)** metot: `virtual double oku() = 0;`. Gövdesi yok, türeyen yazmak zorunda. En az bir saf sanal metodu olan class **abstract**'tır, nesnesi oluşturulamaz. C#'taki `abstract` metot / `interface` karşılığı; C++'ta ayrı bir `interface` anahtar kelimesi yok.
- Taban class'ta sanal metot varsa destructor'ı da **`virtual`** yap: `virtual ~Sensor() = default;`. Yoksa taban pointer'ı üzerinden silinen nesnenin türeyen destructor'ı çalışmaz (Gün 23'te `delete` ile göreceğiz).
- `final` ile bir metodun daha fazla override edilmesini ya da class'tan türetilmesini engelleyebilirsin (C#'taki `sealed`).

```cpp
#include <iostream>
#include <string>

class Sensor {                       // abstract: nesnesi olusturulamaz
public:
    explicit Sensor(const std::string& ad) : ad_(ad) {}
    virtual ~Sensor() = default;     // sanal destructor sart

    virtual double oku() = 0;        // saf sanal: turetilen yazmak zorunda
    virtual std::string birim() const { return ""; }

    void rapor() {                   // sanal degil, ama icinde sanal cagri var
        std::cout << ad_ << ": " << oku() << ' ' << birim() << '\n';
    }

private:
    std::string ad_;
};

class Imu : public Sensor {
public:
    Imu() : Sensor("IMU") {}
    double oku() override { return aci_ += 12.5; }   // sahte yatis acisi
    std::string birim() const override { return "derece"; }
private:
    double aci_ = 0.0;
};

class Sicaklik : public Sensor {
public:
    Sicaklik() : Sensor("Motor sicakligi") {}
    double oku() override { return 92.0; }
    std::string birim() const override { return "C"; }
};

void hepsiniOku(Sensor& s, int tekrar) {   // hangi sensor oldugunu bilmez
    for (int i = 0; i < tekrar; ++i) s.rapor();
}

int main() {
    Imu imu;
    Sicaklik sicak;
    // Sensor s("x");  // HATA: abstract class

    Sensor* sensorler[] = {&imu, &sicak};   // taban pointer dizisi
    for (Sensor* s : sensorler) s->rapor();

    hepsiniOku(imu, 2);                     // referansla: polymorphism calisir
    return 0;
}
```

Çıktı:
```
IMU: 12.5 derece
Motor sicakligi: 92 C
IMU: 25 derece
IMU: 37.5 derece
```

`rapor()` taban class'ta yazıldı ve hiç değişmedi; ama içindeki `oku()` ve `birim()` her nesnede kendi versiyonunu çalıştırdı. Yeni bir sensör eklemek için `rapor()`'a ya da `hepsiniOku()`'ya dokunmak gerekmiyor, sadece yeni bir class.

ESP32 bağlantısı: yatış göstergesinin ana döngüsü sadece `Sensor&` bilir. Bugün MPU6050 kullanırken yarın BNO055'e geçersem `class Bno055 : public Sensor` yazıp `oku()`'yu doldururum; döngü, ekran ve kayıt kodu aynen kalır. Masada test ederken gerçek sensör yerine sabit açılar döndüren bir `SahteImu` da takılabilir.

⚠️ Tuzak:
- `override` yazmamak: türeyende `double oku() const` yazarsan (fazladan `const`) bu yeni bir metottur, override değil; normal sanal metotta sessizce tabanınki çalışır (saf sanalda class abstract kalır). `override` yazarsan derleyici "marked 'override', but does not override" diye yakalar.
- Nesneyi değerle geçmek: `void hepsiniOku(Sensor s)` slicing yapar (abstract class'ta zaten derlenmez, normal class'ta sessizce yanlış çalışır). Hep `Sensor&` ya da `Sensor*`.
- Sanal destructor'ı unutmak: derleyici bunu kendiliğinden her zaman söylemez; `-Wnon-virtual-dtor` bayrağını eklersen "has virtual functions and accessible non-virtual destructor" uyarısı verir. Kural basit: sanal metot varsa destructor da sanal.
- Constructor/destructor içinden sanal metot çağırmak: o anda nesne henüz (ya da artık) türeyen değil, tabanın versiyonu çalışır. C#'ta türeyeninki çalışır; burada davranış farklı.
- Her metodu `virtual` yapmak: her sanal çağrı küçük bir dolaylı atlama (vtable) maliyeti getirir. Masaüstünde önemsiz, ama ESP32'de sıkı bir döngüde gereksizse kaçın; sadece gerçekten değişecek davranışları sanal yap.
