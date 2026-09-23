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

Di C++, `false` adalah `0` dan `true` adalah `1`. Sebaliknya, **setiap nilai
yang bukan nol dianggap benar**. Itulah sebabnya `if (x)` sah ditulis dan
berarti "kalau `x` tidak nol", dan `if (n % 2)` berarti "kalau `n` ganjil".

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

Cara membacanya: bayangkan nilai `73` menuruni tangga dan berhenti di anak
tangga pertama yang bisa dilewati.

| `nilai` | `>= 90` | `>= 80` | `>= 70` | `>= 60` | tercetak |
|---------|---------|---------|---------|---------|----------|
| 95      | ya      | —       | —       | —       | `A`      |
| 90      | ya      | —       | —       | —       | `A`      |
| 89      | tidak   | ya      | —       | —       | `B`      |
| 73      | tidak   | tidak   | ya      | —       | `C`      |
| 59      | tidak   | tidak   | tidak   | tidak   | `E`      |

Tanda `—` berarti kondisi itu **tidak pernah diperiksa**: begitu satu cabang
terpilih, sisanya dilewati seluruhnya.

Perhatikan juga bahwa cabang `else if (nilai >= 80)` tidak perlu ditulis
`nilai >= 80 && nilai < 90`. Kalau baris itu sampai diperiksa, berarti
`nilai >= 90` sudah terbukti salah. Menambahkan syarat kedua tidak salah,
hanya membuat kode lebih panjang dan lebih mudah salah ketik.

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
Buka <a class="src-link" href="../exercises/04/01-nilai-huruf.cpp" target="_blank" rel="noopener"><code>exercises/04/01-nilai-huruf.cpp</code></a>. Ubah `nilai` menjadi tepat 90, 89,
70, dan 59, compile ulang tiap kali, dan pastikan batas `>=` berperilaku
seperti dugaanmu.
:::

## Menggabungkan kondisi

| Operator | Arti                                      |
|----------|-------------------------------------------|
| `&&`     | **dan** — benar jika kedua sisi benar     |
| `\|\|`   | **atau** — benar jika salah satu sisi benar |
| `!`      | **bukan** — membalik benar dan salah      |

Tabel kebenarannya:

| `a`   | `b`   | `a && b` | `a \|\| b` | `!a`  |
|-------|-------|----------|-----------|-------|
| salah | salah | salah    | salah     | benar |
| salah | benar | salah    | benar     | benar |
| benar | salah | salah    | benar     | salah |
| benar | benar | benar    | benar     | salah |

Ringkasnya: `&&` menuntut **keduanya**, `||` cukup **salah satu**.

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

### Membalik kondisi

Kadang lebih mudah menuliskan kebalikan sebuah syarat. Aturan pembaliknya
(hukum De Morgan) hanya dua baris, dan layak dihafal:

| Kondisi                | Kebalikannya             |
|------------------------|--------------------------|
| `a && b`               | `!a \|\| !b`             |
| `a \|\| b`              | `!a && !b`               |
| `x >= 1 && x <= 10`    | `x < 1 \|\| x > 10`       |

Perhatikan bahwa `&&` berubah menjadi `||` saat dibalik. Kesalahan yang
sering terjadi: kebalikan dari "umurnya antara 5 dan 17" ditulis
`umur < 5 && umur > 17` — syarat yang mustahil benar, sehingga cabangnya
tidak pernah dijalankan.

### Menerjemahkan kalimat soal menjadi kondisi

Sebagian besar kesalahan percabangan di lomba terjadi saat menerjemahkan
kalimat Indonesia menjadi tanda pembanding, bukan saat menulis kodenya:

| Kalimat di soal                        | Kondisinya                         |
|----------------------------------------|------------------------------------|
| "lebih dari `k`"                       | `x > k`                            |
| "paling banyak `k`", "tidak lebih dari `k`" | `x <= k`                      |
| "paling sedikit `k`", "minimal `k`"    | `x >= k`                           |
| "antara `a` dan `b`" (termasuk ujungnya) | `x >= a && x <= b`               |
| "di luar rentang `a`–`b`"              | `x < a \|\| x > b`                 |
| "kelipatan `k`", "habis dibagi `k`"    | `x % k == 0`                       |
| "`a` dan `b` berbeda"                  | `a != b`                           |
| "salah satu dari `a` atau `b` genap"   | `a % 2 == 0 \|\| b % 2 == 0`       |
| "keduanya genap"                       | `a % 2 == 0 && b % 2 == 0`         |

Kata "paling banyak" dan "paling sedikit" adalah sumber kesalahan satu
langkah yang paling mahal, karena programnya tetap jalan dan hanya salah
pada data di tepi batas. Kalau ragu, uji dengan nilai tepat di batasnya —
untuk "paling banyak 10", periksa `x = 10` dan `x = 11`.

::: try-this
Buka <a class="src-link" href="../exercises/04/04-pola-soal.cpp" target="_blank" rel="noopener"><code>exercises/04/04-pola-soal.cpp</code></a>. Di dalamnya ada beberapa kondisi yang
sering muncul di soal. Tambahkan satu kondisi baru: mencetak `BISA` kalau
sebuah bilangan habis dibagi 3 **dan** tidak habis dibagi 9.
:::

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

Di lomba, `switch` jarang dipakai karena `if` bisa mengerjakan semuanya.
Ia tetap perlu dikenali, karena soal OSN tingkat kabupaten sering
**menampilkan** potongan `switch` lalu bertanya apa keluarannya — dan
jawabannya bergantung pada ada atau tidaknya `break`.

::: try-this
Buka <a class="src-link" href="../exercises/04/03-switch.cpp" target="_blank" rel="noopener"><code>exercises/04/03-switch.cpp</code></a>. Hapus satu `break`, compile ulang, lalu
jalankan dengan masukan yang mengenai `case` itu. Perhatikan dua baris ikut
tercetak sekaligus.
:::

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
Buka <a class="src-link" href="../exercises/04/02-logika.cpp" target="_blank" rel="noopener"><code>exercises/04/02-logika.cpp</code></a>, lalu ubah `umur` dan `punya_izin` sampai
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

Buka <a class="src-link" href="../exercises/04/homework/01-ganjil-genap.cpp" target="_blank" rel="noopener"><code>exercises/04/homework/01-ganjil-genap.cpp</code></a>. Baca satu bilangan bulat,
cetak `genap` atau `ganjil`. Uji juga dengan bilangan negatif — pastikan
jawabanmu tetap benar untuk `-4`.

### Soal 2 — Terbesar dari tiga

Buka <a class="src-link" href="../exercises/04/homework/02-terbesar.cpp" target="_blank" rel="noopener"><code>exercises/04/homework/02-terbesar.cpp</code></a>. Baca tiga bilangan bulat,
cetak yang terbesar. Pakai `if` dan operator perbandingan saja, tanpa
`max`, tanpa array. Pastikan jawabanmu tetap benar jika ada dua angka yang
sama besar.

### Soal 3 — Tahun kabisat

Buka <a class="src-link" href="../exercises/04/homework/03-kabisat.cpp" target="_blank" rel="noopener"><code>exercises/04/homework/03-kabisat.cpp</code></a>. Baca satu tahun, cetak
`KABISAT` atau `BUKAN`. Aturannya: habis dibagi 4, **kecuali** habis dibagi
100, **kecuali lagi** habis dibagi 400. Jadi 2000 kabisat, 1900 bukan.

### Soal 4 — Jenis segitiga

Buka <a class="src-link" href="../exercises/04/homework/04-segitiga.cpp" target="_blank" rel="noopener"><code>exercises/04/homework/04-segitiga.cpp</code></a>. Baca tiga bilangan bulat
positif sebagai panjang sisi. Cetak `BUKAN SEGITIGA` bila jumlah dua sisi
terpendek tidak melebihi sisi terpanjang. Kalau segitiga, cetak salah satu
dari `SAMA SISI`, `SAMA KAKI`, atau `SEMBARANG`.

### Tantangan — Harga tiket

Buka <a class="src-link" href="../exercises/04/homework/05-tiket.cpp" target="_blank" rel="noopener"><code>exercises/04/homework/05-tiket.cpp</code></a>. Baca umur dan status pelajar
(`1` untuk pelajar, `0` bukan). Harga dasar 50000. Aturan diskonnya:

- umur di bawah 5 tahun: gratis,
- umur 5 sampai 17 tahun: bayar setengah,
- pelajar berumur 18 tahun ke atas: diskon 20 persen,
- umur 60 tahun ke atas: bayar setengah,
- selain itu: harga penuh.

Kalau lebih dari satu aturan cocok, pakai yang paling murah. Cetak harganya
sebagai bilangan bulat.
:::

## Kesalahan yang paling sering

| Yang ditulis                    | Akibatnya                                       |
|---------------------------------|-------------------------------------------------|
| `if (x = 7)`                    | mengisi, bukan membandingkan; kondisinya selalu benar |
| `if (1 <= x <= 10)`             | selalu benar; tulis `x >= 1 && x <= 10`         |
| `if (a > b);`                   | titik koma menutup `if`; isinya selalu dijalankan |
| dua pernyataan tanpa `{ }`      | hanya pernyataan pertama yang ikut kondisi      |
| urutan `else if` terbalik       | cabang yang longgar menangkap semuanya lebih dulu |
| `case` tanpa `break`            | cabang berikutnya ikut dijalankan               |
| `>` padahal soal berkata "paling banyak" | salah satu langkah di tepi batas       |

::: warn
Titik koma setelah `if` adalah kesalahan yang paling sulit dilihat mata,
karena kodenya tetap di-compile tanpa peringatan apa pun:

```cpp
if (n % 2 == 0);              // titik koma ini menutup if
    cout << "genap\n";        // selalu dicetak
```
:::

## Ringkasan

- Hasil perbandingan bertipe `bool`; `false` adalah `0`, dan setiap nilai
  bukan nol dianggap benar.
- Rantai `if / else if / else` diperiksa dari atas dan berhenti di cabang
  pertama yang benar, jadi urutannya menentukan hasil.
- `&&` menuntut kedua sisi benar, `||` cukup salah satu, `!` membalik.
  Saat dibalik, `&&` menjadi `||` dan sebaliknya.
- `&&` dan `||` berhenti menghitung begitu hasilnya sudah pasti; sifat ini
  dipakai untuk mengamankan pemeriksaan seperti `i < n && a[i] == x`.
- Tulis rentang sebagai `x >= 1 && x <= 10`, bukan `1 <= x <= 10`.
- Kesalahan percabangan lebih sering lahir dari salah menerjemahkan kalimat
  soal daripada dari salah menulis kode. Uji selalu dengan nilai tepat di
  batasnya.

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](04-percabangan-solutions.html).
