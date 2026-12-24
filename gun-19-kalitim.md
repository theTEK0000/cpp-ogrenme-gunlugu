# Gün 19: Inheritance (kalıtım)

Bugün öğrendiklerim:
- **Inheritance (kalıtım)**: bir class'ı başka bir class'ın üstüne kurmak; türeyen class tabanın üyelerini hazır alır, üstüne kendi özelliklerini ekler. Benzetme: Yamaha'nın aynı şasi ve motor platformu. R25 de MT-25 de aynı tabanı paylaşır; R25 üstüne grenaj ekler, MT-25 çıplak kalır. Ortak kısım bir kere tasarlanır, farklar ayrı ayrı. İlişki "**bir tür**" ilişkisidir: R25 *bir* motosiklettir.
- Söz dizimi: `class R25 : public Motosiklet { ... };`. C#'taki `class R25 : Motosiklet` ile aynı fikir, ama C++'ta **`public` yazmayı unutma**: `class` ile varsayılan kalıtım `private`'tır ve tabanın public metotları dışarıdan görünmez olur (`struct`'ta varsayılan `public`).
- `protected:` üç erişim seviyesinin ortancası: dışarıya kapalı, ama türeyen class'lar erişebilir (C#'taki `protected` ile aynı). Tabanın `private` üyelerine türeyen class bile dokunamaz; sadece tabanın public/protected metotları üzerinden ulaşır (Gün 18'deki kapsülleme bozulmaz).
- Türeyen class'ın constructor'ı tabanın constructor'ını **başlatma listesinde** çağırır: `R25(...) : Motosiklet("R25", 249) { }`. C#'taki `: base(...)` karşılığı. Sıra hep aynı: **önce taban doğar, sonra türeyen**; ölürken tersi (Gün 17'deki yığın mantığı).
- C++'ta `base.` anahtar kelimesi yok; tabanın metodunu açıkça çağırmak için `Motosiklet::bilgi()` yazılır. Ayrıca C++ **çoklu kalıtıma** izin verir (`class A : public B, public C`), C# vermez; ama başlangıçta tek taban yeter.
- Türeyende aynı isimde metot yazmak tabanınkini **gizler** (override değil!). Taban tipli referans üzerinden çağırınca hâlâ tabanınki çalışır. Gerçek override için `virtual` gerekir: o yarının konusu.

```cpp
#include <iostream>
#include <string>

class Motosiklet {
public:
    Motosiklet(const std::string& model, int cc) : model_(model), cc_(cc) {
        std::cout << "[taban] " << model_ << " kuruldu\n";
    }
    ~Motosiklet() { std::cout << "[taban] " << model_ << " yok edildi\n"; }

    void bilgi() const { std::cout << model_ << ", " << cc_ << " cc"; }
    const std::string& model() const { return model_; }

protected:
    double maksYatis_ = 0.0;  // turetilenler erisebilir, main eremez

private:
    std::string model_;       // turetilen bile dokunamaz
    int cc_;
};

class R25 : public Motosiklet {  // 'public' sart!
public:
    explicit R25(double esik) : Motosiklet("R25", 249), esik_(esik) {
        std::cout << "[R25] yatis gostergesi takildi, esik " << esik_ << '\n';
    }
    ~R25() { std::cout << "[R25] gosterge sokuldu\n"; }

    void kaydet(double aci) {
        double mutlak = aci < 0 ? -aci : aci;
        if (mutlak > maksYatis_) maksYatis_ = mutlak;  // protected: erisim var
        // model_ = "X";  // HATA: private
    }

    void bilgi() const {          // tabaninkini GIZLER
        Motosiklet::bilgi();      // C#'taki base.bilgi()
        std::cout << " | maks yatis " << maksYatis_ << ", esik " << esik_ << '\n';
    }

private:
    double esik_;
};

int main() {
    R25 motor(45.0);
    for (double aci : {-12.0, 38.5, -47.0}) motor.kaydet(aci);

    motor.bilgi();                    // R25::bilgi
    std::cout << "Model: " << motor.model() << '\n';  // tabandan miras

    const Motosiklet& ref = motor;    // R25 bir Motosiklet'tir
    ref.bilgi();                      // Motosiklet::bilgi! (virtual yok)
    std::cout << '\n';
    return 0;
}
```

Çıktı:
```
[taban] R25 kuruldu
[R25] yatis gostergesi takildi, esik 45
R25, 249 cc | maks yatis 47, esik 45
Model: R25
R25, 249 cc
[R25] gosterge sokuldu
[taban] R25 yok edildi
```

Son satırlara dikkat: `ref.bilgi()` taban versiyonunu çalıştırdı, yatış bilgisi kayboldu. C#'ta da `new` ile gizlenmiş metot böyle davranır; C++'ta `virtual` yazmazsam **varsayılan davranış bu**.

ESP32 bağlantısı: bir `Sensor` taban class'ı (ad, I2C adresi, `hazirMi()`, son okuma zamanı) yazıp `Imu` ve `Sicaklik` class'larını ondan türetebilirim. Bağlantı ve zaman damgası kodu bir kere yazılır; her sensör sadece kendi okuma kısmını ekler.

⚠️ Tuzak:
- `class R25 : Motosiklet` (public'siz) yazmak: kalıtım private olur, `motor.model()` "inaccessible base" / "is inaccessible" hatası verir. C#'tan gelince en sinsi hata.
- Taban class'ın parametresiz constructor'ı yoksa (Gün 17), türeyenin başlatma listesinde tabanı çağırmayı unutmak "no matching function for call to Motosiklet::Motosiklet()" hatası verir.
- Aynı isimli metodun override sanılması: `virtual` olmadan taban referansı/pointer'ı hep tabanın metodunu çağırır. Ayrıca türeyende `bilgi(int)` gibi farklı parametreli bir overload yazarsan, tabanın **tüm** `bilgi` overload'ları gizlenir; geri açmak için `using Motosiklet::bilgi;`.
- **Slicing (dilimleme)**: `Motosiklet m = motor;` yazınca R25'in kendi üyeleri (`esik_`) kesilip atılır, elinde düz bir Motosiklet kopyası kalır. C#'ta class'lar referans olduğu için bu sorun yok; C++'ta taban tipiyle tutacaksan referans (`const Motosiklet&`) ya da pointer kullan.
- Her şeyi kalıtımla çözmeye çalışmak: "R25'in **bir** göstergesi var" bir "sahiplik" ilişkisidir, kalıtım değil. O durumda `YatisGostergesi`'ni üye değişken yap (composition).
