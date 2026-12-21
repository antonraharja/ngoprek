# 03. Halo, Dunia — Solusi PR

File solusinya ada di `exercises/03/homework/solutions/`. Setiap soal
juga punya file yang namanya diakhiri `-wrong.cpp`: percobaan salah yang
umum, supaya kamu bisa meng-compile-nya dan melihat hasilnya sendiri.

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

**Percobaan yang salah.**
`exercises/03/homework/solutions/01-introduce-yourself-wrong.cpp` berisi
tiga pernyataan yang sama tanpa satu pun `\n`. File itu ter-compile
tanpa warning, dan mencetak:

    My name is Keiko.I study at SMA 3 Bandung.I want to build a chess game.

Tiga pernyataan tidak menghasilkan tiga baris. Setiap pernyataan
menambahkan teksnya tepat setelah teks sebelumnya, dan hanya `\n` yang
memulai baris baru. Compiler tidak bisa memberi warning tentang ini,
karena mencetak teks tanpa newline sering justru yang kamu inginkan,
misalnya di `std::cout << "Score: " << 15`.

**Kesalahan umum.**

- Lupa `\n`. Kalimat-kalimatnya menyambung di satu baris.
- Menaruh `\n` di luar tanda kutip. `\n` adalah bagian dari teks.
- Lupa `\n` yang terakhir. Output-nya terlihat benar, tetapi prompt
  muncul di ujung baris ketiga.

## Soal 2 — Cetak kutipan

**Cara memikirkannya.** Tanda `"` mengakhiri string. Untuk mencetaknya,
tulis `\"`. Baris itu punya dua, dan string-nya sendiri tetap butuh
sepasang tanda kutip yang mengapit semuanya.

Hitung tanda kutipnya sebelum menulis kode. Output-nya punya dua. Kode
membutuhkan keduanya, masing-masing ditulis `\"`, ditambah satu `"`
yang membuka string dan satu yang menutupnya: empat karakter tanda
kutip seluruhnya, dua di antaranya dengan backslash.

```cpp
#include <iostream>

int main() {
    std::cout << "\"Slow is smooth,\" said Arif.\n";
    return 0;
}
```

**Percobaan yang salah.** Hanya meng-escape tanda kutip pertama,
`exercises/03/homework/solutions/02-quote-wrong.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "\"Slow is smooth," said Arif.\n";
    return 0;
}
```

    exercises/03/homework/solutions/02-quote-wrong.cpp:11:48: error: stray ‘\’ in program
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                                ^
    exercises/03/homework/solutions/02-quote-wrong.cpp:11:50: warning: missing terminating " character
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                                  ^
    exercises/03/homework/solutions/02-quote-wrong.cpp:11:50: error: missing terminating " character
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                                  ^~
    exercises/03/homework/solutions/02-quote-wrong.cpp: In function ‘int main()’:
    exercises/03/homework/solutions/02-quote-wrong.cpp:11:37: error: expected ‘;’ before ‘said’
       11 |     std::cout << "\"Slow is smooth," said Arif.\n";
          |                                     ^~~~~
          |                                     ;

Keempat pesan menunjuk ke baris 11, jadi semuanya berasal dari satu
kesalahan di baris itu. Aturan biasanya, yang dijelaskan Bab 4, adalah
mulai dari pesan pertama, tetapi di sini pesan itu hanya menunjukkan
akibatnya: `\` dari `\n`
berada di luar string. Pesan terakhir menunjukkan penyebabnya. Tanda
kutip setelah `smooth,` tidak di-escape, jadi tanda kutip itu
mengakhiri string. Compiler lalu melihat kata `said` di
luar string mana pun, seolah-olah kode, dan mengharapkan `;` sebelumnya.
Dua pesan tentang "terminating " character" berasal dari akhir baris,
tempat tanda kutip sebelum `;` sekarang memulai string baru yang tidak
pernah berakhir.

Satu backslash yang hilang menghasilkan empat pesan. Kalau beberapa
pesan menunjuk baris yang sama, cari satu kesalahan di baris itu, bukan
empat.

Raw string juga bisa dipakai: `R"("Slow is smooth," said Arif.)"`. Kalau
begitu, `\n` harus ditaruh di string biasa yang terpisah, karena raw
string akan mencetak backslash-nya.

## Soal 3 — Struk

**Cara memikirkannya.** Angka tanpa tanda kutip akan dihitung. Taruh
penjumlahannya setelah `<<` tersendiri.

```cpp
#include <iostream>

int main() {
    std::cout << "Noodles\t\t" << 12000 << "\n";
    std::cout << "Iced tea\t" << 8500 << "\n";
    std::cout << "Total\t\t" << 12000 + 8500 << "\n";
    return 0;
}
```

Output:

    Noodles		12000
    Iced tea	8500
    Total		20500

Tab pindah ke kelipatan delapan kolom berikutnya. `Iced tea` sudah
sepanjang delapan karakter, jadi satu tab-nya pindah ke stop kedua, 16
karakter dari tepi kiri. `Noodles` dan `Total` lebih pendek, dan satu
tab hanya membawanya ke stop pertama, jadi keduanya diberi tab kedua,
`"Noodles\t\t"` dan `"Total\t\t"`. Sekarang ketiga harga mulai di
stop kedua.

Itu berhasil untuk ketiga nama ini, dan rusak lagi begitu ada nama yang
panjangnya enam belas karakter atau lebih. Tab hanya bisa meratakan
kalau kamu sudah tahu panjang setiap kata sebelumnya. Bab 8 menunjukkan
cara mengatur lebar kolom dengan tepat.

**Percobaan yang salah.** `exercises/03/homework/solutions/03-receipt-wrong.cpp`
menulis totalnya di dalam tanda kutip:

```cpp
std::cout << "Total\t\t" << "12000 + 8500" << "\n";
```

    Noodles		12000
    Iced tea	8500
    Total		12000 + 8500

Program mencetak persis apa yang ada di antara tanda kutip. Teks di
dalam tanda kutip tidak pernah dihitung. Soalnya meminta program yang
mengerjakan penjumlahan supaya totalnya tidak mungkin salah: kalau ada
harga yang berubah, kamu mengubah satu angka dan totalnya ikut berubah.

**Kesalahan umum.**

- Menulis `"12000 + 8500"` di dalam tanda kutip, sehingga penjumlahannya
  tercetak sebagai teks.
- Menjumlahkan angkanya sendiri lalu mencetak `20500`. Output-nya sama,
  tetapi programnya tidak lagi mengerjakan tugasnya.
- Menulis `12.000` untuk dua belas ribu. Di C++ titik adalah tanda
  desimal, jadi `12.000` adalah dua belas.

## Tantangan — Satu pernyataan

**Cara memikirkannya.** Satu pernyataan boleh memuat banyak `<<` dan boleh
berlanjut ke beberapa baris. Pernyataan berakhir di titik koma, jadi titik
komanya harus satu saja. Setiap `\` di gambar ditulis `\\`.

Gambar dulu roketnya dan tandai setiap backslash. Roket itu punya
empat. Di kode masing-masing menjadi `\\`, dan setiap baris tetap
butuh `\n`-nya sendiri. Menulis baris seperti `  /\/\` sebagai kode,
karakter demi karakter, menghasilkan `"  /\\/\\\n"`: dua backslash
untuk setiap backslash di gambar, lalu `\n`.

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

Tanda `<<` disusun rata satu di bawah yang lain. Compiler tidak peduli,
tetapi pembaca langsung melihat bahwa kelima baris itu adalah satu
pernyataan.

**Percobaan yang salah.** Menulisnya sebagai lima baris dengan `;` di
akhir masing-masing, `exercises/03/homework/solutions/04-one-statement-wrong.cpp`:

    exercises/03/homework/solutions/04-one-statement-wrong.cpp: In function ‘int main()’:
    exercises/03/homework/solutions/04-one-statement-wrong.cpp:11:15: error: expected primary-expression before ‘<<’ token
       11 |               << "  /  \\\n";
          |               ^~

Error yang sama muncul untuk masing-masing dari tiga baris berikutnya.
Baris pertama sekarang adalah pernyataan yang lengkap. Baris kedua
dimulai dengan `<<`, dan `<<` butuh sesuatu di kirinya sebagai tujuan
teksnya. "Expected primary-expression before '<<'" berarti persis itu:
seharusnya ada sesuatu sebelum `<<`, dan ternyata tidak ada.

Raw string dengan pindah baris sungguhan adalah jawaban benar yang
kedua, dan bisa dibilang lebih mudah dibaca, karena gambarnya ada di
kode persis seperti tampilannya.

**Kesalahan umum.**

- Titik koma di akhir setiap baris. Baris berikutnya jadi dimulai dengan
  `<<` tanpa apa pun di kirinya, dan itu error.
- Menulis `/\` sebagai `"/\"`. `\"` adalah tanda kutip yang di-escape,
  jadi string-nya tidak pernah berakhir.
