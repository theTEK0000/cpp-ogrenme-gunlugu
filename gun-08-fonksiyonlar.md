# Gün 8: Fonksiyonlar

Bugün öğrendiklerim:
- Fonksiyon = isim verilmiş, tekrar kullanılabilir kod parçası: `donusTipi isim(parametreler) { ... }`.
- Değer döndürmeyen fonksiyonun tipi `void`, döndürenler `return` ile sonucu verir.
- C++ dosyayı yukarıdan aşağı okur: fonksiyon kullanılmadan önce tanımlanmalı ya da prototipi (bildirimi) yazılmalı.
- C#'taki gibi bir class içine koymak zorunlu değil, fonksiyonlar doğrudan dosyada yaşayabilir.
- Varsayılan parametre değeri sadece bildirimde bir kere yazılır.
- `void` olmayan bir fonksiyonun her yolu `return` ile bitmeli, yoksa sonuç tanımsız.

```cpp
#include <iostream>

double ortalamaHiz(double km, double saat);  // prototip

int main() {
    std::cout << ortalamaHiz(120.0, 1.5) << " km/s" << std::endl;
    return 0;
}

double ortalamaHiz(double km, double saat) {
    if (saat <= 0) {
        return 0.0;
    }
    return km / saat;
}
```
