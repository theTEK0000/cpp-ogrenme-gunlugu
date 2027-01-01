# Gün 27: Hata yönetimi (try, catch)

Bugün öğrendiklerim:
- **Exception**: bir fonksiyon işini yapamadığında normal dönüş yolunu bırakıp "yangın alarmı" çalar. Benzetme: **motordaki arıza lambası**. Sensör kopunca motor her fonksiyonda "acaba hata var mı" diye sormaz; lamba yanar ve sorunu **bakabilecek olan** yer (servis, yani `catch`) ele alır. `throw` alarmı çalar, `try` "burada alarm çalabilir" der, `catch` alarmı karşılar.
- Standart hatalar `<stdexcept>`'te: `std::runtime_error` (çalışma anı sorunu: sensör yanıt vermedi), `std::out_of_range` (Gün 25'teki `v.at(99)` bunu fırlatır), `std::invalid_argument` (`std::stoi("abc")` bunu fırlatır). Hepsinin atası `std::exception`; mesajı `e.what()` verir.
- **Yakalama sırası önemli**: `catch` blokları yukarıdan aşağı denenir. Özelden genele yaz: önce `std::out_of_range`, en sonda `std::exception`. Hep **`const&` ile yakala**: `catch (const std::exception& e)` (Gün 12: kopya yok, Gün 20: polymorphism korunur).
- **Kendi hata sınıfın**: `class SensorHatasi : public std::runtime_error` (Gün 19 kalıtım). Constructor'da mesajı üst sınıfa ilet, yanına kendi bilgini (hangi sensör) ekle.
- **C#'tan fark**: C#'ta `finally` var; C++'ta **yok**. Onun yerine **RAII**: temizliği destructor'a koyarsın (Gün 17), exception fırlasa da scope'tan çıkan her nesnenin destructor'ı çalışır. `vector` bu yüzden sızdırmaz, çıplak `new` sızdırır. Ayrıca C++'ta `int` bile fırlatılabilir ama yapma; hep `std::exception` türevi fırlat.
- Fırlatmayacağına söz veren fonksiyon `noexcept` ile işaretlenir: `double oku() noexcept;`. Söz bozulursa program anında `std::terminate` ile kapanır.

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class SensorHatasi : public std::runtime_error {
public:
    SensorHatasi(const std::string& sensor, const std::string& mesaj)
        : std::runtime_error(sensor + ": " + mesaj), ad(sensor) {}
    const std::string& sensorAdi() const { return ad; }
private:
    std::string ad;
};

double yatisCoz(const std::string& satir) {          // "IMU:38.5" gibi
    if (satir.rfind("IMU:", 0) != 0)
        throw SensorHatasi("IMU", "bozuk paket '" + satir + "'");
    double aci = std::stod(satir.substr(4));         // "abc" -> invalid_argument
    if (aci < -70.0 || aci > 70.0)
        throw std::out_of_range("aci mantiksiz: " + std::to_string(aci));
    return aci;
}

int main() {
    std::vector<std::string> paketler = {"IMU:38.5", "GPS:41.0", "IMU:abc",
                                         "IMU:95", "IMU:-42"};
    for (const std::string& p : paketler) {
        try {
            double aci = yatisCoz(p);                 // throw olursa alt satir atlanir
            std::cout << "Yatis: " << aci << " derece\n";
        } catch (const SensorHatasi& e) {            // en ozel once
            std::cout << "[Sensor] " << e.what() << '\n';
        } catch (const std::out_of_range& e) {
            std::cout << "[Aralik] " << e.what() << '\n';
        } catch (const std::exception& e) {          // geri kalan her sey
            std::cout << "[Genel] " << e.what() << '\n';
        }
    }
    std::cout << "Dongu devam etti, program cokmedi.\n";
    return 0;
}
```

Çıktı:
```
Yatis: 38.5 derece
[Sensor] IMU: bozuk paket 'GPS:41.0'
[Genel] stod
[Aralik] aci mantiksiz: 95.000000
Yatis: -42 derece
Dongu devam etti, program cokmedi.
```

`throw` olduğu anda fonksiyonun geri kalanı **ve** `try` içindeki sonraki satırlar atlanır, akış doğrudan uyan `catch`'e zıplar. İlk denememde `std::cout << "Yatis: " << yatisCoz(p)` yazmıştım; çıktıda yarım kalmış `Yatis: [Sensor] ...` satırları çıktı, çünkü `"Yatis: "` hata fırlamadan önce yazılmıştı. Önce hesapla, sonra yazdır. `std::stod`'un mesajı sadece `"stod"`; kullanıcıya göstereceksen kendi mesajını yaz.

ESP32 bağlantısı: Exception'lar bedava değil: fırlatıldığında yavaştır ve flash'ta yer kaplar. ESP-IDF'te C++ exception'ları varsayılan olarak **kapalıdır** (`menuconfig`'ten açılır); Arduino-ESP32'de genelde açık gelir. Kural: exception'ı **gerçekten istisnai** durumlar için kullan (SD kart yok, IMU hiç cevap vermiyor), saniyede 100 kez gelen "bu paket bozuk" için değil. R25 göstergesinde `loop()` içinde bozuk IMU paketini `bool` dönüşle sessizce atla; `setup()`'ta IMU bulunamazsa ise `throw SensorHatasi("MPU6050", "I2C'de yok")` mantıklı.

⚠️ Tuzak:
- **Değerle yakalamak**: `catch (std::exception e)` kopyalar ve `SensorHatasi`'nı "dilimler" (slicing, Gün 20): `what()` yine çalışır ama alt sınıf bilgisi kaybolur. Hep `const&`.
- **Yanlış sıra**: `catch (const std::exception&)` en üstteyse alttaki özel `catch`'ler **hiç çalışmaz** (g++ bunun için uyarı verir).
- **Destructor'dan fırlatmak**: destructor'lar varsayılan olarak `noexcept`; içinden `throw` programı kapatır. Destructor'da hatayı yut, logla.
- **Yutup geçmek**: `catch (...) {}` her şeyi sessizce yutar, hata kaybolur. En azından logla ya da `throw;` ile tekrar fırlat.
- **Akış kontrolü için exception**: "liste bitti" demek için `throw` kullanma; C#'taki gibi C++'ta da exception yavaştır ve niyet belirsizleşir.
