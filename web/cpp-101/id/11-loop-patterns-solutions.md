# 11. Pola loop — Solusi PR

File solusinya ada di `exercises/11/homework/solutions/`.

## Soal 1 — Menghitung huruf vokal

**Cara memikirkannya.** Pola menghitung dengan sebuah kondisi.
Membandingkan dengan sepuluh huruf terlalu panjang. Sebagai gantinya,
cari hurufnya di dalam string yang berisi semua huruf vokal.

```cpp
const std::string vowels = "aeiouAEIOU";
int count = 0;
for (char letter : text) {
    if (vowels.find(letter) != std::string::npos) {
        ++count;
    }
}
```

**Kesalahan umum.**

- `letter == 'a' || 'e' || 'i'`. Hanya bagian pertama yang merupakan
  perbandingan. `'e'` saja dianggap benar, jadi setiap huruf menjadi
  vokal.

## Soal 2 — Papan catur

**Cara memikirkannya.** Beri nomor baris dan kolom mulai dari 0, lalu
lihat sudut pertamanya. (0,0) adalah `#`, (0,1) adalah `.`, (1,0) adalah
`.`, (1,1) adalah `#`. Kotaknya `#` kalau baris ditambah kolom hasilnya
genap.

```cpp
constexpr int size = 8;
for (int row = 0; row < size; ++row) {
    for (int column = 0; column < size; ++column) {
        if ((row + column) % 2 == 0) {
            std::cout << "#";
        } else {
            std::cout << ".";
        }
    }
    std::cout << "\n";
}
```

## Soal 3 — Bilangan prima

**Cara memikirkannya.** Untuk satu bilangan, ini adalah pola mencari:
cari sebuah pembagi. Anggap bilangannya prima sampai kamu menemukan
pembagi. Lalu bungkus dengan loop untuk semua bilangan.

```cpp
for (int number = 2; number <= 50; ++number) {
    bool is_prime = true;
    for (int divisor = 2; divisor * divisor <= number; ++divisor) {
        if (number % divisor == 0) {
            is_prime = false;
            break;
        }
    }
    if (is_prime) {
        std::cout << number << " ";
    }
}
```

    2 3 5 7 11 13 17 19 23 29 31 37 41 43 47

Cukup mencoba pembagi sampai akar kuadratnya. Kalau 48 bisa dibagi 8, ia
juga bisa dibagi 6, yang sudah dicoba sebelumnya.
`divisor * divisor <= number` menyatakan hal ini tanpa menghitung akar
kuadrat.

**Kesalahan umum.**

- Membuat `is_prime` sebelum loop luar. Setelah bilangan bukan prima
  yang pertama, nilainya tetap `false` untuk semua bilangan sesudahnya.

## Tantangan — Statistik dadu

**Cara memikirkannya.** Hitung dengan sebuah kondisi, lalu ubah
hitungannya menjadi persentase. Pakai `100.0` supaya pembagiannya tetap
punya desimal.

```cpp
int sevens = 0;
for (int i = 0; i < throws; ++i) {
    if (die(generator) + die(generator) == 7) {
        ++sevens;
    }
}
std::cout << std::format("{:.1f}%\n", 100.0 * sevens / throws);
```

Salah satu percobaan mencetak:

    16.9%

Di kertas: dua dadu punya 36 kombinasi, dan enam di antaranya
menghasilkan 7 (1+6, 2+5, 3+4, 4+3, 5+2, 6+1). 6 / 36 kira-kira 16.7%.
Hasil simulasinya mendekati angka itu.

**Kesalahan umum.**

- `std::uniform_int_distribution<int> die(2, 12)`. Dengan itu, setiap
  jumlah punya peluang yang sama, padahal dua dadu tidak berperilaku
  seperti itu.
