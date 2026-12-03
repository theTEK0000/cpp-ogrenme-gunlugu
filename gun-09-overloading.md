# Gün 9: Fonksiyon Overloading

Bugün öğrendiklerim:
- Overloading = aynı isimde, farklı parametre listesine sahip birden fazla fonksiyon yazmak.
- Derleyici hangisini çağıracağına argümanların tipine ve sayısına bakarak derleme zamanında karar verir.
- Sadece dönüş tipi farklı olan iki fonksiyon overload sayılmaz, derleme hatası verir.
- C#'taki method overloading ile aynı mantık; fark şu ki C++'ta bunu class dışındaki serbest fonksiyonlarda da yapabiliyorum.
- `5` int, `5.0` double, `5.0f` float sayılır; literal tipi hangi overload'ın seçileceğini değiştirir.
- Varsayılan parametre + overload birlikte kullanılınca "ambiguous" (belirsiz çağrı) hatası çıkabilir.

```cpp
#include <iostream>

// Yatış açısını yazdır: tam sayı (derece) ya da ondalıklı
void yazdir(int derece) {
    std::cout << "Yatis: " << derece << " derece" << std::endl;
}

void yazdir(double derece) {
    std::cout << "Yatis: " << derece << " derece (hassas)" << std::endl;
}

void yazdir(double derece, char yon) {
    std::cout << "Yatis: " << derece << " derece " << (yon == 'S' ? "sola" : "saga") << std::endl;
}

int main() {
    yazdir(32);          // int surumu
    yazdir(32.5);        // double surumu
    yazdir(41.2, 'S');   // iki parametreli surum
    return 0;
}
```
