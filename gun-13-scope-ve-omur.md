# Gün 13: Scope ve değişken ömrü

Bugün öğrendiklerim:
- **Scope** (kapsam) bir ismin kodun *neresinde görünür* olduğunu, **ömür** ise değişkenin bellekte *ne kadar yaşadığını* anlatır. Her `{ }` bloğu yeni bir scope açar; içinde tanımlanan yerel değişken bloğun sonunda yok olur. `for (int i = 0; ...)` içindeki `i` de döngü bitince ölür.
- **Gölgeleme** (shadowing): iç blokta dıştaki ile aynı isimde değişken tanımlamak C++'ta serbest; iç isim dıştakini gizler. C# bunu derleme hatası (CS0136) sayar, C++ sessizce kabul eder. `-Wshadow` bayrağı uyarı verdirir.
- **Global değişken** tüm fonksiyonların dışında tanımlanır, program boyunca yaşar. C#'ta her şey bir class içinde olmak zorunda; C++'ta değil. Gölgelenmiş global'e `::isim` ile ulaşılır. Az ve dikkatli kullanılmalı.
- **`static` yerel değişken**: fonksiyon içinde tanımlanır ama ilk çağrıda bir kez başlatılır ve program bitene kadar değerini korur. C#'ta böyle bir şey yok (en yakını class'taki `static` alan). Sayaç, "ilk çalışma mı?" bayrağı gibi işler için ideal.
- Yerel değişkenlere **başlangıç değeri vermezsem** içleri çöp olur (C#'taki "unassigned" hatası yok). Global ve `static` değişkenler ise otomatik `0` ile başlar.
- Gün 12'deki "yerel değişkene referans döndürme" tehlikesinin sebebi tam olarak bu: ömrü bitmiş bir değişkene erişmek.

```cpp
#include <iostream>

int toplamOlcum = 0;  // global: program boyunca yasar, 0 ile baslar

double filtrele(double hamAci) {
    static double oncekiAci = 0.0;  // yalnizca ilk cagrida 0 olur, sonra hatirlar
    double yumusak = oncekiAci * 0.7 + hamAci * 0.3;
    oncekiAci = yumusak;
    toplamOlcum++;
    return yumusak;
}

int main() {
    double okumalar[] = {10.0, 30.0, 45.0, 44.0};
    for (int i = 0; i < 4; i++) {
        double sonuc = filtrele(okumalar[i]);  // 'sonuc' her turda yeniden dogar
        std::cout << "Olcum " << i + 1 << ": " << sonuc << std::endl;
    }
    // std::cout << sonuc;  // HATA: 'sonuc' burada gorunmez (scope disi)

    int toplamOlcum = 99;  // global'i golgeler!
    std::cout << "Yerel: " << toplamOlcum << ", global: " << ::toplamOlcum << std::endl;
    return 0;
}
```
