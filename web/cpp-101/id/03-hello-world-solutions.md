# 03. Halo, Dunia — Solusi PR

File solusinya ada di `exercises/03/homework/solutions/`.

## Soal 1 — Perkenalkan dirimu

**Cara memikirkannya.** Tiga baris output, jadi tiga pernyataan,
masing-masing mengakhiri barisnya dengan `\n`.

```cpp
#include <iostream>

int main() {
    std::cout << "My name is Keiko.\n";
    std::cout << "I study at SMA 3 Bandung.\n";
    std::cout << "I want to build a chess game.\n";
    return 0;
}
```

**Kesalahan umum.**

- Lupa `\n`. Kalimat-kalimatnya menyambung di satu baris.
- Menaruh `\n` di luar tanda kutip. `\n` adalah bagian dari teks.

## Soal 2 — Cetak kutipan

**Cara memikirkannya.** Tanda `"` mengakhiri string. Untuk mencetaknya,
tulis `\"`. Baris itu punya dua, dan string-nya sendiri tetap butuh
sepasang tanda kutip yang mengapit semuanya.

```cpp
#include <iostream>

int main() {
    std::cout << "\"Slow is smooth,\" said Arif.\n";
    return 0;
}
```

Raw string juga bisa dipakai: `R"("Slow is smooth," said Arif.)"`. Kalau
begitu, `\n` harus ditaruh di string biasa yang terpisah, karena raw
string akan mencetak backslash-nya.

## Soal 3 — Struk

**Cara memikirkannya.** Angka tanpa tanda kutip akan dihitung. Taruh
penjumlahannya setelah `<<` tersendiri.

```cpp
#include <iostream>

int main() {
    std::cout << "Noodles\t" << 12000 << "\n";
    std::cout << "Iced tea\t" << 8500 << "\n";
    std::cout << "Total\t" << 12000 + 8500 << "\n";
    return 0;
}
```

Output:

    Noodles	12000
    Iced tea	8500
    Total	20500

Harganya tidak rata. Tab pindah ke kelipatan delapan kolom berikutnya, dan
`Iced tea` sudah sepanjang delapan karakter, jadi harganya jatuh satu
perhentian lebih jauh. Bab 8 menunjukkan cara mengatur lebar kolom dengan
tepat.

**Kesalahan umum.**

- Menulis `"12000 + 8500"` di dalam tanda kutip, sehingga penjumlahannya
  tercetak sebagai teks.

## Tantangan — Satu pernyataan

**Cara memikirkannya.** Satu pernyataan boleh memuat banyak `<<` dan boleh
berlanjut ke beberapa baris. Pernyataan berakhir di titik koma, jadi titik
komanya harus satu saja. Setiap `\` di gambar ditulis `\\`.

```cpp
#include <iostream>

int main() {
    std::cout << "   /\\\n"
              << "  /  \\\n"
              << "  |  |\n"
              << "  |__|\n"
              << "  /\\/\\\n";
    return 0;
}
```

**Kesalahan umum.**

- Titik koma di akhir setiap baris. Baris berikutnya jadi dimulai dengan
  `<<` tanpa apa pun di kirinya, dan itu error.
- Menulis `/\` sebagai `"/\"`. `\"` adalah tanda kutip yang di-escape,
  jadi string-nya tidak pernah berakhir.
