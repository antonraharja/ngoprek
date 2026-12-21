# 10. Loop — Solusi PR

File solusinya ada di `exercises/10/homework/solutions/`. Percobaan
yang salah dan trace di halaman ini ada di `exercises/10/`, bernomor
mulai dari 13.

## Soal 1 — Tabel perkalian

**Cara memikirkannya.** Tulis dua baris pertama dengan tangan dan lihat
apa yang berubah. Hanya bilangan kedua dan hasilnya. Bilangan kedua itu
adalah variabel loop-nya.

```text
7 x 1 = 7
7 x 2 = 14
```

Angka 7 tetap sama, jadi angka itu menjadi konstanta. Bilangan kedua
berjalan dari 1 sampai 10, jadi bilangan itu menjadi `i` di dalam loop
`for`. Hasilnya bukan variabel ketiga: hasil itu dihitung dari dua
bilangan lainnya di setiap putaran.

```cpp
constexpr int table = 7;
for (int i = 1; i <= 10; ++i) {
    std::cout << table << " x " << i << " = " << table * i << "\n";
}
```

    7 x 1 = 7
    7 x 2 = 14
    7 x 3 = 21
    7 x 4 = 28
    7 x 5 = 35
    7 x 6 = 42
    7 x 7 = 49
    7 x 8 = 56
    7 x 9 = 63
    7 x 10 = 70

Nama `table` membuat programnya mudah diubah. Untuk tabel perkalian 9,
hanya satu baris yang berubah.

**Percobaan yang salah: `<` dengan nilai terakhir.**

```cpp
for (int i = 1; i < 10; ++i) {
    std::cout << table << " x " << i << " = " << table * i << "\n";
}
```

    7 x 1 = 7
    7 x 2 = 14
    7 x 3 = 21
    7 x 4 = 28
    7 x 5 = 35
    7 x 6 = 42
    7 x 7 = 49
    7 x 8 = 56
    7 x 9 = 63

`i < 10` berhenti sebelum 10. Bacakan kondisinya dengan nilai
terakhirnya: "apakah 10 kurang dari 10?" Tidak, jadi 10 tidak pernah
dijalankan. Dengan nilai terakhir, pakai `<=`.

**Kesalahan umum.**

- `i < 10`, yang berhenti di 63.
- Memulai dari `i = 0`. Baris pertamanya lalu menjadi `7 x 0 = 0`.

## Soal 2 — Meleset satu

**Cara memikirkannya.** Program ini menghitung 0 1 2 3 4. Jumlah
putarannya benar, tetapi nilainya salah. Kedua ujungnya harus bergeser
satu:

```cpp
for (int i = 1; i <= 5; ++i) {
```

    1 2 3 4 5
    sum 15

Bandingkan ketiga versinya:

| Baris `for` | Nilai `i` | Putaran | Jumlah |
|---|---|---|---|
| `i = 0; i < 5` | 0 1 2 3 4 | 5 | 10 |
| `i = 1; i < 5` | 1 2 3 4 | 4 | 10 |
| `i = 1; i <= 5` | 1 2 3 4 5 | 5 | 15 |

Dua yang pertama memberi jumlah yang sama karena alasan yang berbeda,
dan karena itulah menguji jumlahnya saja tidak bisa membedakan
keduanya. Periksa juga nilai-nilai yang dicetak.

Kesalahan yang meleset tepat satu putaran begitu sering terjadi
sehingga punya nama sendiri: **off-by-one error**. Untuk menghindarinya,
periksa putaran pertama dan terakhir dari setiap loop yang kamu tulis.
Berapa `i` di putaran pertama? Berapa di putaran terakhir? Apakah itu
yang diminta soalnya?

**Kesalahan umum.**

- Hanya mengubah awalnya. `i = 1; i < 5` mencetak 1 sampai 4.
- Mengubah pencetakannya menjadi `i + 1` dan membiarkan jumlahnya tetap
  `sum += i`. Output-nya terlihat benar, tetapi jumlahnya tetap 10.

## Soal 3 — Tabungan

**Cara memikirkannya.** Kamu tidak tahu jumlah putarannya, jadi pakai
`while`. Kondisinya adalah kebalikan dari tujuannya: lanjutkan *selama*
saldonya masih kurang.

Di dalam loop, kerjakan apa yang terjadi dalam satu bulan, dengan
urutan yang diberikan soal: pertumbuhan, lalu setoran, lalu tambah satu
bulan di penghitung. Trace untuk bulan-bulan pertama, dari
`exercises/10/14-savings-trace.cpp`, menunjukkan bahwa angkanya tumbuh
seperti yang diharapkan:

```cpp
for (int month = 1; month <= 4; ++month) {
    double growth = balance * monthly_rate;
    balance += growth;
    balance += deposit;
    std::cout << std::format("month {}: +{:.0f} growth, balance {:.0f}\n",
                             month, growth, balance);
}
```

    month 1: +5000 growth, balance 655000
    month 2: +6550 growth, balance 811550
    month 3: +8116 growth, balance 969666
    month 4: +9697 growth, balance 1129362

Pertumbuhannya makin besar setiap bulan, karena itu 1 persen dari saldo
yang makin besar. Itulah bunga majemuk. Setiap bulan menambah sedikit
lebih dari 150000, jadi target 2000000 seharusnya tercapai dalam
sekitar sepuluh bulan. Perkiraan kasar seperti ini adalah cara yang
baik untuk memeriksa jawaban akhirnya.

```cpp
constexpr double goal = 2'000'000;
constexpr double deposit = 150'000;
constexpr double monthly_rate = 0.01;

double balance = 500'000;
int months = 0;
while (balance < goal) {
    balance += balance * monthly_rate;
    balance += deposit;
    ++months;
}
std::cout << std::format("{} months, balance {:.0f}\n", months, balance);
```

    10 months, balance 2121643

Konstanta-konstantanya punya nama, jadi loop-nya terbaca seperti
soalnya. `2'000'000` memakai `'` untuk mengelompokkan digit, yang
diabaikan C++, seperti di Bab 6.

**Percobaan yang salah: setoran lebih dulu.**

```cpp
while (balance < goal) {
    balance += deposit;
    balance += balance * monthly_rate;
    ++months;
}
```

    10 months, balance 2137336

Jumlah bulannya sama di sini, tetapi saldonya salah: setoran ikut
mendapat bunga di bulan setoran itu dibayarkan. Dengan angka lain,
jumlah bulannya juga bisa berbeda. Hasil yang terlihat benar bukan
bukti bahwa programnya benar.

**Kesalahan umum.**

- `while (balance >= goal)`. Kondisi itu salah sejak awal, jadi
  jawabannya 0 bulan.
- Menambahkan setoran lebih dulu. Urutan di soal adalah pertumbuhan,
  lalu setoran.
- `balance * 1` untuk 1 persen. 1 persen adalah `0.01`, dan
  pertumbuhannya `balance * 0.01`.
- Saldo bertipe `int`. Pertumbuhan di bulan ke-2, 6550, itu pas, tetapi
  bulan-bulan berikutnya punya pecahan, dan `int` membuangnya setiap
  bulan.

## Tantangan — Collatz

**Cara memikirkannya.** Lagi-lagi jumlah putarannya tidak diketahui.
Selain bilangannya sendiri, kamu menyimpan dua nilai lagi: penghitung
langkah dan bilangan tertinggi sejauh ini.

Setiap putaran melakukan tiga hal: mencetak bilangan saat ini,
menghitung bilangan berikutnya, dan memperbarui penghitung serta nilai
tertinggi. Loop-nya berakhir saat bilangannya 1, jadi kondisinya
`number != 1`. Angka 1 itu sendiri dicetak sesudah loop, karena loop
berhenti sebelum mencetaknya.

```cpp
int steps = 0;
int highest = number;
while (number != 1) {
    std::cout << number << " ";
    if (number % 2 == 0) {
        number /= 2;
    } else {
        number = 3 * number + 1;
    }
    if (number > highest) {
        highest = number;
    }
    ++steps;
}
std::cout << "1\n";
std::string unit = steps == 1 ? "step" : "steps";
std::cout << steps << " " << unit << ", highest " << highest << "\n";
```

Operator kondisional dari Bab 9 memilih `step` kalau jumlahnya tepat
satu, jadi bilangan awal 2 mencetak `1 step, highest 2`.

Bilangan di bawah 1 tidak pernah mencapai 1, jadi solusinya menolaknya
lebih dulu. 0 tetap 0 selamanya, dan bilangan negatif berakhir di
siklusnya sendiri.

Trace untuk 6:

| Putaran | `number` sebelum | genap? | `number` sesudah | `highest` |
|---|---|---|---|---|
| 1 | 6 | ya | 3 | 6 |
| 2 | 3 | tidak | 10 | 10 |
| 3 | 10 | ya | 5 | 10 |
| 4 | 5 | tidak | 16 | 16 |
| 5 | 16 | ya | 8 | 16 |
| 6 | 8 | ya | 4 | 16 |
| 7 | 4 | ya | 2 | 16 |
| 8 | 2 | ya | 1 | 16 |

Delapan putaran, jadi delapan langkah. Bilangan awal yang kecil pun
bisa butuh banyak langkah:

Input:

```text
27
```

Output:

    Start: 27
    27 82 41 124 62 31 94 47 142 71 214 107 322 161 484 242 121 364 182 91 274 137 412 206 103 310 155 466 233 700 350 175 526 263 790 395 1186 593 1780 890 445 1336 668 334 167 502 251 754 377 1132 566 283 850 425 1276 638 319 958 479 1438 719 2158 1079 3238 1619 4858 2429 7288 3644 1822 911 2734 1367 4102 2051 6154 3077 9232 4616 2308 1154 577 1732 866 433 1300 650 325 976 488 244 122 61 184 92 46 23 70 35 106 53 160 80 40 20 10 5 16 8 4 2 1
    111 steps, highest 9232

Nilainya naik sampai 9232 sebelum turun.

Ada awal yang naik jauh lebih tinggi. 113383 melewati 2.147.483.647,
batas `int` dari Bab 6, jadi `3 * number + 1` mengalami overflow. C++
tidak mendefinisikan apa yang terjadi kalau begitu. Di mesin ini
bilangannya menjadi negatif dan loop-nya tidak pernah berakhir; Ctrl + C
menghentikannya. Untuk awal sebesar itu, jadikan `number` dan `highest`
bertipe `std::int64_t` dari `<cstdint>`. Dengan begitu 113383 memberi
`247 steps, highest 2482111348`.

**Percobaan yang salah: dua if.** Dengan `if` dan `if` kedua sebagai
ganti `else`, keduanya bisa berjalan di putaran yang sama. Versi ini
berhenti sesudah 15 langkah, karena kalau tidak, ia tidak akan pernah
selesai:

```cpp
while (number != 1 && steps < 15) {
    if (number % 2 == 0) {
        number /= 2;
    }
    if (number % 2 != 0) {
        number = 3 * number + 1;
    }
    std::cout << number << " ";
    ++steps;
}
```

    10 16 8 4 2 4 2 4 2 4 2 4 2 4 2
    stopped after 15 steps

6 dibagi dua menjadi 3, dan `if` kedua melihat nilai baru 3, yang
ganjil, jadi nilainya menjadi 10 di putaran yang sama. Setiap kali
pembagian dua menghasilkan bilangan ganjil, putaran yang sama juga
mengerjakan `3 * n + 1`. Saat 2 dibagi dua menjadi 1, `if` kedua
mengubah 1 menjadi 4. Loop-nya tidak pernah melihat 1, jadi
`number != 1` tidak pernah salah.

**Kesalahan umum.**

- Dua `if` alih-alih `if` dan `else`. Setelah bilangan genap dibagi dua,
  `if` kedua melihat nilai yang *baru* dan bisa mengubahnya lagi.
- Memulai `highest` dari 0 bekerja di sini, tetapi hanya karena semua
  nilainya positif. Memulai dari nilai pertama selalu bekerja.
- Menghitung satu langkah terlalu banyak, dengan memulai `steps` dari 1
  atau menambah satu sesudah loop untuk angka 1 yang dicetak. Satu
  langkah adalah satu kali perubahan bilangan. Uji awal yang paling
  kecil: 1 butuh 0 langkah, 2 butuh 1 (2 menjadi 1), dan 6 butuh 8,
  seperti di trace.
