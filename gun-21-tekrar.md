# Gün 21: Hafta 3 Tekrarı

Üçüncü hafta nesne yönelimli programlamaydı. Hepsini tek programda birleştirdim: menülü bir sensör paneli (`gun-21-sensor-paneli.cpp`). Benzetme: R25'in gösterge paneli. Panel hangi sensörün takılı olduğunu bilmez, sadece "değerini ver" der (polymorphism); her sensör kendi verisini korur (encapsulation); kontak açılınca kayıt başlar, kapanınca özet yazılır (constructor/destructor).

Hafta 3'te öğrendiklerim:
- Gün 15: Class ve nesne — class kalıp, nesne somut şey; `};` noktalı virgülü şart; `Motor b = a;` **kopya** üretir (C#'ta aynı nesne olurdu)
- Gün 16: Üye değişkenler ve metotlar — sadece okuyan metot `const`; `const Nesne&` ile sadece `const` metotlar çağrılır
- Gün 17: Constructor / destructor — başlatma listesi `: ad_(ad)`, `explicit`; destructor scope bitince **kendiliğinden ve belirli anda** çalışır (C#'taki GC'den farklı), ters sırayla
- Gün 18: Encapsulation — `private` veri + doğrulayan setter (`bool esikAyarla(double)`); C#'taki property yerine getter/setter
- Gün 19: Inheritance — `class Imu : public Sensor`; `public` yazmazsan kalıtım private olur; taban constructor'ı başlatma listesinde: `Imu() : Sensor("IMU") {}`
- Gün 20: Polymorphism — tabanda `virtual`, türeyende `override`; sadece referans/pointer üzerinden çalışır; saf sanal `= 0` → abstract class; sanal metot varsa `virtual ~Sensor()`

Programda hepsi bir arada:
- `Sensor` abstract taban: `oku()` ve `birim()` saf sanal, `rapor()` sanal değil ama içinden sanal çağrı yapıyor.
- `Imu` ve `Sicaklik` türeyenler: her biri kendi `oku()`'sunu yazıyor. `Imu`'nun kalibrasyon ofseti private, `kalibreEt()` sadece ±5 derece kabul ediyor.
- `TurKaydi`: maks açı ve uyarı sayısını sadece `kaydet()` değiştirebiliyor. Constructor kaydı açıyor, destructor `main` biterken özet basıyor.
- `Sensor* sensorler[] = {&imu, &sicak};` ile panel her sensörü aynı döngüde okuyor.

```cpp
class Sensor {
public:
    explicit Sensor(const std::string& ad) : ad_(ad) {}
    virtual ~Sensor() = default;           // sanal metot var -> sanal destructor
    virtual double oku() = 0;              // saf sanal
    virtual std::string birim() const = 0;
    void rapor() {                         // her sensorde kendi oku()'su calisir
        double deger = oku();
        std::cout << "  " << ad_ << ": " << deger << ' ' << birim() << '\n';
    }
private:
    std::string ad_;
};

class Imu : public Sensor {
public:
    Imu() : Sensor("IMU yatis") {}
    double oku() override { /* ... */ return ham - ofset_; }
    std::string birim() const override { return "derece"; }
    bool kalibreEt(double ofset) {         // dogrulayan setter
        if (ofset < -5.0 || ofset > 5.0) return false;
        ofset_ = ofset;
        return true;
    }
private:
    double ofset_ = 0.0;                   // disaridan dokunulamaz
};
```

Örnek çalıştırma (kısaltılmış):
```
Surucu adi: Talha
[+] Talha icin tur kaydi acildi
1 ->  IMU yatis: -12.5 derece
      Motor sicakligi: 89.5 C
2 ->  Yatis: 48.5 derece
      !! Esik asildi (45)
3 9 ->  Reddedildi, ofset hala 0
5 ->  Talha | olcum: 5 | maks: 48.5 | uyari: 1
6 ->  Gorusuruz Talha!
[-] Tur kaydi kapandi: 5 olcum, 1 uyari
```

Son satıra dikkat: `kayit.kapat()` diye bir şey çağırmadım. `main` bitince `kayit` scope dışına çıktı ve destructor kendiliğinden çalıştı. C#'ta bunun için `using` / `Dispose` yazardım; C++'ta bu davranış varsayılan (adı RAII).

ESP32 bağlantısı: gerçek yatış göstergesinin iskeleti tam olarak bu. `loop()` içinde `Sensor&` üzerinden okurum, `TurKaydi` veriyi korur. Masada test ederken `Imu` sabit örnekler döndürüyor; motora takınca aynı arayüzle MPU6050'den okuyan bir class yazıp değiştirmem yeterli, panel ve kayıt kodu aynen kalır.

⚠️ Tuzak:
- `cout << oku() << birim()` gibi tek ifadede iki sanal çağrının sırasına güvenmek: C++17'de `<<` soldan sağa garanti, ama `f(oku(), birim())` gibi fonksiyon argümanlarında sıra **garanti değil**. Yan etkisi olan (`oku()` sırayı ilerletiyor) çağrıyı önce bir değişkene al: `double deger = oku();`.
- Nesneleri `Sensor sensorler[] = {imu, sicak};` diye **değerle** diziye koymak: abstract class'ta derlenmez, normal class'ta slicing olur. Taban pointer'ı (`Sensor*`) ya da referans kullan.
- Destructor sırasını unutmak: yerel nesneler oluşturulmanın **tersi** sırayla ölür. `kayit` en son oluşturulduğu için ilk o yok olur; destructor'ında `imu`'ya erişmek güvenli, ama tersi olsaydı ölü nesneye dokunurdu.
- Her şeyi `virtual` yapmak: `ad()` ve `kalibreEt()` türeyende değişmeyecek, sanal olmalarına gerek yok. ESP32'de sıkı döngüde gereksiz vtable atlaması demek.
- Harf girilince `std::cin >> secim` hata durumuna düşer: `if (!(std::cin >> secim)) break;` korumasını (Gün 14) burada da tuttum.
