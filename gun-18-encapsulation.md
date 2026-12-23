# Gün 18: Encapsulation

Bugün öğrendiklerim:
- **Encapsulation (kapsülleme)**: nesnenin iç verisini saklayıp dışarıya sadece kontrollü metotlar açmak. Benzetme: R25'in ECU'su. Gaz koluyla "daha hızlı" dersin (public metot), ama enjektörün kaç milisaniye açılacağına doğrudan dokunamazsın (private veri). ECU isteğini sınırlar içinde uygular; kimse yanlışlıkla motoru 20.000 devire çıkaramaz.
- `public:` herkes erişir, `private:` sadece class'ın kendi metotları erişir. Erişim belirteçleri C#'taki gibi her üyenin önüne değil, **bölüm başlığı** olarak yazılır; altındaki her şey o bölüme girer. **`class`'ta varsayılan `private`, `struct`'ta varsayılan `public`** (tek fark bu). Gelenek: düz veri paketi → `struct`, kuralı olan nesne → `class`.
- C#'taki property (`{ get; set; }`) yok; onun yerine **getter** (`double esik() const`) ve **setter** (`bool esikAyarla(double)`) metotları yazılır. Setter'ın asıl işi **doğrulama**: geçersiz değeri reddedip nesneyi hep tutarlı bir durumda tutmak (buna "invariant" deniyor).
- Üye isimleriyle getter isimleri çakışmasın diye private üyelere sonek/önek koymak yaygın: `esik_`, `m_esik` gibi. Böylece getter'ın adı temiz kalır: `esik()`.
- Constructor da doğrulamanın parçası (Gün 17): nesne daha doğarken geçersiz değer almamalı. Setter'ı constructor'da da kullanabilir ya da değeri sınırlayabilirsin.
- `friend` ile belirli bir fonksiyona/class'a private erişim verilebilir (C#'ta karşılığı yok, `internal`'a en yakın şey). Kapsüllemeyi deler; nadiren kullan.

```cpp
#include <iostream>

class YatisGostergesi {
public:
    explicit YatisGostergesi(double esik = 45.0) {
        if (!esikAyarla(esik)) esik_ = 45.0;  // gecersizse guvenli varsayilan
    }

    // setter: dogrulama yapar, basarili mi dondurur
    bool esikAyarla(double yeni) {
        if (yeni < 10.0 || yeni > 60.0) return false;  // R25 icin makul aralik
        esik_ = yeni;
        return true;
    }

    void kaydet(double aci) {
        if (aci < -90.0 || aci > 90.0) return;  // sensor gurultusu: yok say
        double mutlak = aci < 0 ? -aci : aci;
        if (mutlak > maks_) maks_ = mutlak;
        if (mutlak > esik_) uyariSayisi_++;
    }

    // getter'lar: sadece okur -> const
    double esik() const { return esik_; }
    double maks() const { return maks_; }
    int uyariSayisi() const { return uyariSayisi_; }

private:
    double esik_ = 45.0;
    double maks_ = 0.0;      // disaridan "maks_ = 0" ile hile yapilamaz
    int uyariSayisi_ = 0;
};

int main() {
    YatisGostergesi g(40.0);
    // g.maks_ = 99;  // HATA: 'double YatisGostergesi::maks_' is private

    if (!g.esikAyarla(120.0)) std::cout << "120 reddedildi, esik hala " << g.esik() << '\n';

    double tur[] = {-12.5, 42.0, 999.0, -47.5, 30.0};  // 999 = bozuk okuma
    for (double aci : tur) g.kaydet(aci);

    std::cout << "Maks: " << g.maks() << ", uyari: " << g.uyariSayisi() << '\n';
    return 0;
}
```

Çıktı:
```
120 reddedildi, esik hala 40
Maks: 47.5, uyari: 2
```

ESP32 bağlantısı: IMU'dan gelen ham değer bazen saçmalar (I2C hatası → 999 gibi). Doğrulama `kaydet()` içinde tek yerde olduğu için, `loop()`'ta veriyi kim yazarsa yazsın maks değer bozulmaz. Veri public olsaydı her çağrı yerinde ayrı kontrol yazmam gerekirdi.

⚠️ Tuzak:
- `class` içinde `public:` yazmayı unutmak: her şey private olur, `main`'den constructor bile çağrılamaz ("is private within this context"). C#'tan gelince en sık yapılan hata.
- Her private üyeye otomatik getter + setter yazmak kapsülleme değil, sadece fazladan yazı. `setMaks()` gibi nesneyi tutarsız yapabilecek setter'ları hiç açma; maks değeri sadece `kaydet()` değiştirsin.
- Getter'ı `const` yapmayı unutmak (Gün 16): `const YatisGostergesi&` ile aldığın nesnede çağrılamaz.
- Private üyeye referans döndürmek (`double& maks() { return maks_; }`) kapıyı geri açar: `g.maks() = 0;` derlenir. Okumak için değer ya da `const&` döndür.
- Private **class'a** göre çalışır, nesneye göre değil: bir metot aynı class'tan **başka bir nesnenin** private üyesine erişebilir (`diger.maks_`). Hata değil, ama şaşırtıcı olabilir.
