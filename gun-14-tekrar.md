# Gün 14: Hafta 2 Tekrarı

İkinci haftayı tek programda birleştirdim: menülü bir yatış açısı analizcisi (`gun-14-yatis-analizi.cpp`). Ölçümleri sabit boyutlu bir diziye ekliyor, listeliyor, istatistik çıkarıyor ve kalibre ediyor.

Hafta 2'de öğrendiklerim:
- Gün 8: Fonksiyonlar — prototip, dönüş tipi, `void`
- Gün 9: Overloading — aynı isim, farklı parametre listesi (`yazdir(double)`, `yazdir(const std::string&)`, `yazdir(const double[], int)`)
- Gün 10: Diziler — sabit boyut, sınır kontrolü yok, fonksiyona adres olarak gider
- Gün 11: `std::string` — `+` ile birleştirme, `std::to_string`, `std::getline`
- Gün 12: Değer / referans / `const` referans — `int& adet` ile sayaç dışarıya yansıyor
- Gün 13: Scope ve ömür — `case { }` bloğu, `static int raporNo`

Bugün yeni öğrendiğim iki şey:
- ⚠️ Tuzak: Diziye eleman eklerken taşmayı **ben** kontrol etmeliyim (`adet >= KAPASITE`). C# `IndexOutOfRangeException` fırlatırdı, C++ sessizce belleği bozar.
- ⚠️ Tuzak: `std::cin >> secim` harf girilince hata durumuna düşer ve döngü sonsuza gider. `if (!(std::cin >> secim)) break;` ile korunmak gerekiyor.

```cpp
// Referansla adet artirma + tasma kontrolu
bool olcumEkle(double aci[], int& adet, double yeni) {
    if (adet >= KAPASITE) {
        return false;
    }
    aci[adet] = yeni;
    adet++;
    return true;
}

// static yerel: her cagrida rapor numarasi artar
std::string raporBasligi(const std::string& surucu) {
    static int raporNo = 0;
    raporNo++;
    return "Rapor #" + std::to_string(raporNo) + " - " + surucu;
}
```
