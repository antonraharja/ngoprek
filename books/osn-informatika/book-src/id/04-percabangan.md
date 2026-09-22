# 04. Percabangan

Sampai sini program berjalan sama persis setiap kali dijalankan. Bab ini
menambahkan **kondisi**: pertanyaan yang dijawab benar atau salah, dan
jawabannya menentukan bagian kode mana yang dijalankan.

## Operator perbandingan

| Operator | Arti                        |
|----------|-----------------------------|
| `==`     | sama dengan                 |
| `!=`     | tidak sama dengan           |
| `<`      | kurang dari                 |
| `>`      | lebih dari                  |
| `<=`     | kurang dari atau sama dengan |
| `>=`     | lebih dari atau sama dengan |

Hasilnya bertipe `bool`: `true` (dicetak `1`) atau `false` (dicetak `0`).

```cpp
cout << (7 == 7) << "\n";    // 1
cout << (7 != 8) << "\n";    // 1
cout << (3 >= 5) << "\n";    // 0
```

::: warn
`==` membandingkan, `=` memberi nilai. `if (x = 7)` bukan error sintaks di
C++ — ia mengisi `x` dengan 7 lalu menganggap kondisinya benar. Program jadi
salah tanpa satu pun pesan compiler. Periksa ulang setiap `=` di dalam `if`.
:::

## `if`, `else if`, `else`

```cpp
int nilai = 73;

if (nilai >= 90) {
    cout << "A\n";
} else if (nilai >= 80) {
    cout << "B\n";
} else if (nilai >= 70) {
    cout << "C\n";
} else if (nilai >= 60) {
    cout << "D\n";
} else {
    cout << "E\n";
}
```

C++ memeriksa kondisi **dari atas ke bawah** dan berhenti di yang pertama
benar. Urutan karena itu menentukan hasil: kalau `nilai >= 60` diletakkan
paling atas, semua nilai lulus akan mendapat `D`.

Kurung kurawal boleh dihilangkan kalau isinya satu pernyataan:

```cpp
if (n % 2 == 0) cout << "genap\n";
else cout << "ganjil\n";
```

::: note
Di lomba, bentuk satu baris itu sering dipakai karena lebih cepat ditulis.
Tetapi begitu isinya bertambah jadi dua pernyataan, kurung kurawal **wajib**
ditambahkan. Lupa menambahkannya menghasilkan bug yang sulit terlihat:

```cpp
if (a > b)
    cout << a << "\n";
    cout << "terbesar\n";   // selalu dicetak, tidak peduli kondisinya
```
:::

::: try-this
Buka `exercises/04/01-nilai-huruf.cpp`. Ubah `nilai` menjadi tepat 90, 89,
70, dan 59, compile ulang tiap kali, dan pastikan batas `>=` berperilaku
seperti dugaanmu.
:::

## Menggabungkan kondisi

| Operator | Arti                                      |
|----------|-------------------------------------------|
| `&&`     | **dan** — benar jika kedua sisi benar     |
| `\|\|`   | **atau** — benar jika salah satu sisi benar |
| `!`      | **bukan** — membalik benar dan salah      |

```cpp
int umur = 14;
bool punya_izin = true;

if (umur >= 12 && punya_izin) cout << "boleh ikut\n";
if (umur < 12 || !punya_izin) cout << "belum boleh ikut\n";
```

::: warn
Dalam matematika kita menulis `1 <= x <= 10`. Di C++ bentuk itu **tidak**
berarti demikian: `1 <= x` dihitung dulu menjadi `0` atau `1`, lalu
dibandingkan dengan `10` — hasilnya selalu benar. Tulis
`x >= 1 && x <= 10`.
:::

### Hubung singkat

`&&` berhenti menghitung begitu sisi kirinya salah, dan `||` berhenti begitu
sisi kirinya benar. Sifat ini dipakai untuk mengamankan pemeriksaan:

```cpp
if (i < n && a[i] == target) ...
```

Kalau `i < n` salah, `a[i]` tidak pernah disentuh — ini yang mencegah
program membaca di luar array. Menukar urutannya membuat program bisa
berhenti mendadak.

## `switch`

Kalau satu variabel bulat dibandingkan dengan banyak nilai tetap, `switch`
lebih rapi:

```cpp
int hari;
cin >> hari;

switch (hari) {
    case 1: cout << "Senin\n"; break;
    case 2: cout << "Selasa\n"; break;
    case 3: cout << "Rabu\n"; break;
    default: cout << "hari lain\n";
}
```

`break` wajib ada di setiap `case`; tanpanya, program lanjut mengerjakan
`case` berikutnya (disebut *fall-through*). `switch` hanya bekerja untuk tipe
bulat dan `char`, tidak untuk `string` atau rentang seperti `nilai >= 90`.

## Operator tiga bagian

Bentuk `kondisi ? nilai_jika_benar : nilai_jika_salah` memilih satu dari dua
nilai dalam satu pernyataan:

```cpp
int a = 7, b = 12;
int besar = (a > b) ? a : b;
cout << (besar % 2 == 0 ? "genap" : "ganjil") << "\n";
```

Berguna untuk kasus pendek. Untuk logika bercabang banyak, `if` tetap lebih
mudah dibaca.

::: try-this
Buka `exercises/04/02-logika.cpp`, lalu ubah `umur` dan `punya_izin` sampai
setiap baris keluaran pernah muncul.
:::

## Pola yang sering muncul di soal

```cpp
// genap atau ganjil
if (n % 2 == 0) ...

// kelipatan
if (n % 5 == 0) ...

// di dalam rentang
if (x >= 1 && x <= 100) ...

// terbesar dari dua
int besar = (a > b) ? a : b;

// tanda bilangan
if (n > 0) cout << "positif\n";
else if (n < 0) cout << "negatif\n";
else cout << "nol\n";
```

## Pekerjaan rumah

::: homework
### Soal 1 — Ganjil atau genap

Buka `exercises/04/homework/01-ganjil-genap.cpp`. Baca satu bilangan bulat,
cetak `genap` atau `ganjil`. Uji juga dengan bilangan negatif — pastikan
jawabanmu tetap benar untuk `-4`.

### Soal 2 — Terbesar dari tiga

Buka `exercises/04/homework/02-terbesar.cpp`. Baca tiga bilangan bulat,
cetak yang terbesar. Pakai `if` dan operator perbandingan saja, tanpa
`max`, tanpa array. Pastikan jawabanmu tetap benar jika ada dua angka yang
sama besar.

### Soal 3 — Tahun kabisat

Buka `exercises/04/homework/03-kabisat.cpp`. Baca satu tahun, cetak
`KABISAT` atau `BUKAN`. Aturannya: habis dibagi 4, **kecuali** habis dibagi
100, **kecuali lagi** habis dibagi 400. Jadi 2000 kabisat, 1900 bukan.

### Soal 4 — Jenis segitiga

Buka `exercises/04/homework/04-segitiga.cpp`. Baca tiga bilangan bulat
positif sebagai panjang sisi. Cetak `BUKAN SEGITIGA` bila jumlah dua sisi
terpendek tidak melebihi sisi terpanjang. Kalau segitiga, cetak salah satu
dari `SAMA SISI`, `SAMA KAKI`, atau `SEMBARANG`.

### Tantangan — Harga tiket

Buka `exercises/04/homework/05-tiket.cpp`. Baca umur dan status pelajar
(`1` untuk pelajar, `0` bukan). Harga dasar 50000. Aturan diskonnya:

- umur di bawah 5 tahun: gratis,
- umur 5 sampai 17 tahun: bayar setengah,
- pelajar berumur 18 tahun ke atas: diskon 20 persen,
- umur 60 tahun ke atas: bayar setengah,
- selain itu: harga penuh.

Kalau lebih dari satu aturan cocok, pakai yang paling murah. Cetak harganya
sebagai bilangan bulat.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](04-percabangan-solutions.html).
