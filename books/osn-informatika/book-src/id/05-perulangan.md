# 05. Perulangan

Komputer unggul pada pekerjaan yang diulang ribuan kali tanpa bosan.
Perulangan adalah alat untuk menyuruhnya melakukan itu — dan hampir semua
soal OSN membutuhkannya.

## `for`

Bentuk `for` dipakai ketika banyaknya pengulangan sudah diketahui:

```cpp
for (int i = 1; i <= 5; i++) {
    cout << i << " ";
}
cout << "\n";
```

    1 2 3 4 5

Tiga bagian di dalam kurung, dipisahkan titik koma:

| Bagian        | Kapan dijalankan             | Contoh      |
|---------------|------------------------------|-------------|
| awal          | sekali, sebelum perulangan   | `int i = 1` |
| syarat lanjut | sebelum setiap putaran       | `i <= 5`    |
| perubahan     | sesudah setiap putaran       | `i++`       |

Variasi yang sering dipakai:

```cpp
for (int i = 0; i < n; i++)        // 0 sampai n-1, paling umum untuk array
for (int i = n; i >= 1; i--)       // mundur
for (int i = 0; i < n; i += 2)     // melompat dua
```

::: note
Di lomba, `for (int i = 0; i < n; i++)` jauh lebih sering dipakai daripada
`i = 1; i <= n`. Alasannya: indeks array di C++ dimulai dari 0. Biasakan
bentuk itu supaya tidak sering meleset satu langkah.
:::

## `while`

`while` dipakai ketika banyaknya pengulangan **tidak** diketahui sejak awal,
hanya syarat berhentinya yang diketahui:

```cpp
int n = 1234;
int banyak_digit = 0;

while (n > 0) {
    n /= 10;
    banyak_digit++;
}
cout << banyak_digit << "\n";   // 4
```

::: warn
Kalau syaratnya tidak pernah menjadi salah, program berputar selamanya dan
di penilai daring hasilnya *Time Limit Exceeded*. Pastikan ada baris di dalam
perulangan yang mengubah nilai yang diperiksa — pada contoh di atas, `n /= 10`.
:::

## `do ... while`

Sama seperti `while`, tetapi isinya dijalankan minimal sekali karena
syaratnya diperiksa di akhir:

```cpp
int pilihan;
do {
    cin >> pilihan;
} while (pilihan < 1 || pilihan > 3);
```

Bentuk ini jarang dipakai untuk soal penilai daring, tetapi berguna untuk
program interaktif.

## `break` dan `continue`

- `break` keluar dari perulangan seketika.
- `continue` melompat ke putaran berikutnya.

```cpp
for (int i = 1; i <= 100; i++) {
    if (i % 3 != 0) continue;   // lewati yang bukan kelipatan 3
    if (i > 20) break;          // berhenti begitu melewati 20
    cout << i << " ";
}
```

    3 6 9 12 15 18

::: try-this
Buka `exercises/05/02-while.cpp`. Ubah angka awalnya menjadi `0`, compile
ulang, dan perhatikan bahwa hasil hitungan digitnya `0` — bukan `1`. Ini
kasus tepi yang sering terlupakan di soal.
:::

## Pola akumulasi

Pola paling sering di seluruh buku ini: siapkan sebuah penampung sebelum
perulangan, ubah isinya di setiap putaran, pakai hasilnya sesudah perulangan.

```cpp
long long total = 0;            // penampung
for (int i = 1; i <= n; i++) {
    total += i;                 // diubah tiap putaran
}
cout << total << "\n";          // dipakai sesudahnya
```

Variasi yang perlu kamu hafal bentuknya:

```cpp
// menghitung berapa banyak yang memenuhi syarat
int banyak = 0;
for (int i = 1; i <= n; i++) if (i % 7 == 0) banyak++;

// mencari yang terbesar
int besar = -1000000000;
for (int i = 0; i < n; i++) { cin >> x; if (x > besar) besar = x; }

// perkalian beruntun (faktorial)
long long hasil = 1;
for (int i = 2; i <= n; i++) hasil *= i;
```

::: warn
Penampung untuk penjumlahan hampir selalu `long long`. Menjumlahkan 100.000
bilangan yang masing-masing sampai 10⁹ menghasilkan 10¹⁴ — `int` meluap jauh
sebelum itu.
:::

## Memproses digit

Gabungan `% 10` dan `/ 10` dari Bab 03 di dalam `while` memberi cara membaca
sebuah bilangan digit demi digit, dari belakang:

```cpp
long long n = 4071;
int jumlah = 0;

while (n > 0) {
    int digit = n % 10;   // ambil digit terakhir
    jumlah += digit;
    n /= 10;              // buang digit terakhir
}
cout << jumlah << "\n";   // 12
```

## Perulangan bersarang

Perulangan boleh berada di dalam perulangan. Yang dalam berputar penuh untuk
**setiap** putaran yang luar.

```cpp
for (int baris = 1; baris <= 4; baris++) {
    for (int kolom = 1; kolom <= baris; kolom++) {
        cout << "*";
    }
    cout << "\n";
}
```

    *
    **
    ***
    ****

Jumlah pekerjaan ikut berlipat: dua perulangan bersarang yang masing-masing
sampai `n` mengerjakan sekitar n² langkah. Untuk `n = 1000` itu sejuta
langkah (cepat), untuk `n = 100000` itu sepuluh miliar (jauh terlalu lambat).
Bab 10 membahas cara memperkirakannya sebelum menulis kode.

::: try-this
Buka `exercises/05/04-bersarang.cpp` dan ubah agar segitiganya terbalik
(baris pertama empat bintang, baris terakhir satu).
:::

## Pola banyak kasus uji

Banyak soal lomba memberi jumlah kasus uji di baris pertama. Bentuk bakunya:

```cpp
int t;
cin >> t;
while (t--) {
    int a, b;
    cin >> a >> b;
    cout << a + b << "\n";
}
```

`t--` memberikan nilai `t` sekarang kepada `while`, lalu menguranginya satu.
Saat `t` mencapai `0`, perulangan berhenti.

## Pekerjaan rumah

::: homework
### Soal 1 — Jumlah 1 sampai N

Buka `exercises/05/homework/01-jumlah-n.cpp`. Baca `n` (sampai 1.000.000),
cetak `1 + 2 + ... + n`. Perhatikan tipe penampungnya.

### Soal 2 — Jumlah digit

Buka `exercises/05/homework/02-jumlah-digit.cpp`. Baca satu bilangan bulat
positif (bisa sampai 10¹⁸), cetak jumlah semua digitnya. Contoh: `4071`
menghasilkan `12`.

### Soal 3 — Tabel perkalian

Buka `exercises/05/homework/03-tabel-perkalian.cpp`. Baca `n`, cetak tabel
perkalian `n × n`. Setiap baris berisi `n` bilangan dipisahkan satu spasi,
tanpa spasi tambahan di akhir baris.

### Soal 4 — Segitiga angka

Buka `exercises/05/homework/04-segitiga-angka.cpp`. Baca `n`, cetak pola
berikut untuk `n = 4`:

    1
    12
    123
    1234

### Tantangan — Uji bilangan prima

Buka `exercises/05/homework/05-prima.cpp`. Baca satu bilangan bulat `n`
(sampai 10¹²), cetak `PRIMA` atau `BUKAN`. Memeriksa semua bilangan dari 2
sampai `n-1` terlalu lambat; berhenti di akar `n`, karena kalau `n = a × b`
maka salah satu faktornya pasti tidak lebih besar dari akar `n`. Pakai
`for (long long i = 2; i * i <= n; i++)`. Jangan lupa `n = 1` bukan prima.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](05-perulangan-solutions.html).
