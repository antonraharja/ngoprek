# 03. Variabel, tipe data, dan masukan

Program yang berguna bekerja dengan data yang berubah-ubah. Bab ini
memperkenalkan variabel, tipe-tipe data yang dipakai di lomba, operasi
hitungnya, dan cara membaca masukan dengan format yang diterima penilai
daring.

## Variabel dan tipe

Di C++ setiap variabel diberi **tipe** saat dibuat. Tipe menentukan nilai apa
yang boleh disimpan dan berapa besar memorinya.

```cpp
int umur = 15;
long long penduduk = 8000000000LL;
double berat = 47.5;
char nilai = 'A';
bool lulus = true;
string nama = "Budi";
```

Tipe yang perlu kamu kuasai untuk OSN:

| Tipe        | Isi                           | Rentang kira-kira                  |
|-------------|-------------------------------|------------------------------------|
| `int`       | bilangan bulat                | −2.147.483.648 … 2.147.483.647 (±2 × 10⁹) |
| `long long` | bilangan bulat besar          | ±9,2 × 10¹⁸                        |
| `double`    | bilangan pecahan              | ±1,7 × 10³⁰⁸, 15–16 digit berarti  |
| `char`      | satu karakter                 | `'A'`, `'z'`, `'7'`                |
| `bool`      | benar atau salah              | `true` atau `false`                |
| `string`    | teks                          | butuh `#include <string>`          |

::: warn
Ini sumber nilai nol yang paling sering di OSN: hasil perhitungan melebihi
rentang `int`, lalu nilainya "berputar" menjadi angka negatif tanpa pesan
error apa pun. Aturan praktis: **kalau hasil mungkin lebih dari 2 × 10⁹,
pakai `long long`.**
:::

```cpp
int a = 2000000000;
int b = a + a;            // meluap, hasilnya negatif
long long c = 2000000000LL + 2000000000LL;   // benar: 4000000000
```

Akhiran `LL` memberi tahu compiler bahwa angka itu sendiri `long long`, bukan
`int` yang kemudian disimpan ke `long long`.

## Aritmetika

| Operator | Arti                        | Contoh          | Hasil |
|----------|-----------------------------|-----------------|-------|
| `+`      | tambah                      | `7 + 2`         | `9`   |
| `-`      | kurang                      | `7 - 2`         | `5`   |
| `*`      | kali                        | `7 * 2`         | `14`  |
| `/`      | bagi                        | `7 / 2`         | `3`   |
| `%`      | sisa bagi (*modulo*)        | `7 % 2`         | `1`   |

Perhatikan `7 / 2` menghasilkan `3`, bukan `3.5`. Kalau **kedua** sisi
bilangan bulat, C++ memakai **pembagian bulat**: hasil pecahannya dibuang.
Untuk mendapat `3.5`, minimal satu sisi harus pecahan:

```cpp
cout << 7 / 2 << endl;        // 3
cout << 7 / 2.0 << endl;      // 3.5
cout << (double)7 / 2 << endl;// 3.5
```

Bentuk `(double)7` disebut *cast*: memaksa nilai dibaca sebagai tipe lain.

Operator `%` hanya untuk bilangan bulat, dan sangat sering dipakai:

```cpp
cout << 17 % 5 << endl;   // 2
cout << 10 % 2 << endl;   // 0  -> 10 genap
cout << 123 % 10 << endl; // 3  -> digit terakhir
cout << 123 / 10 << endl; // 12 -> buang digit terakhir
```

Dua baris terakhir adalah trik yang dipakai berulang kali di soal OSN untuk
memproses angka digit demi digit.

::: note
Untuk bilangan negatif, C++ membuat hasil `%` mengikuti tanda bilangan yang
dibagi: `-7 % 3` bernilai `-1`, bukan `2`. Bab 14 membahas akibatnya dan cara
memperbaikinya.
:::

## Penugasan singkat

```cpp
int x = 10;
x += 5;    // sama dengan x = x + 5   -> 15
x -= 3;    // 12
x *= 2;    // 24
x /= 5;    // 4   (pembagian bulat)
x %= 3;    // 1
x++;       // 2   (tambah satu)
x--;       // 1   (kurang satu)
```

## Membaca masukan dengan `cin`

`cin >> x` membaca satu nilai dari masukan standar dan menyimpannya di `x`.
Spasi, tab, dan pindah baris sama-sama dianggap pemisah.

```cpp
int a, b;
cin >> a >> b;
cout << a + b << endl;
```

Program itu menerima `3 4` maupun:

    3
    4

Keduanya sama bagi `cin`.

### Format masukan dan keluaran untuk penilai

Di OSN, program dinilai mesin. Karena itu ada aturan ketat:

- **Jangan mencetak kalimat pengantar** seperti `Masukkan dua bilangan: `.
  Penilai membandingkan keluaranmu karakter demi karakter; kalimat tambahan
  membuat jawaban dianggap salah.
- **Cetak persis seperti yang diminta soal**, tanpa teks tambahan.
- Spasi atau pindah baris di akhir biasanya dimaafkan, tetapi jangan
  mengandalkannya.

Jadi untuk soal "baca dua bilangan, cetak jumlahnya", jawaban yang benar
adalah persis:

```cpp
#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    cout << a + b << "\n";
    return 0;
}
```

Saat menjalankannya di komputer sendiri, ketik angkanya lalu tekan Enter;
layar akan terlihat kosong sampai kamu memasukkan semua angka yang diminta.
Itu normal.

::: try-this
Buka `exercises/03/03-masukan.cpp`, compile, lalu jalankan dan ketik
`10 3` diikuti Enter. Perhatikan hasil `/` dan `%` untuk kedua angka itu.
:::

### Membaca teks satu baris

`cin >> nama` berhenti di spasi pertama, jadi `Budi Santoso` hanya terbaca
`Budi`. Untuk membaca satu baris penuh, pakai `getline`:

```cpp
string baris;
getline(cin, baris);
```

::: warn
Kalau `getline` dipakai sesudah `cin >> n`, baris pertama yang terbaca sering
kosong: `cin >>` meninggalkan karakter pindah baris di masukan. Perbaikannya:
panggil `cin.ignore();` sebelum `getline`.
:::

### Membaca sampai masukan habis

Sebagian soal tidak memberi tahu ada berapa angka. Pola bakunya:

```cpp
int x;
while (cin >> x) {
    // proses x
}
```

`cin >> x` bernilai salah ketika masukan sudah habis, jadi perulangannya
berhenti sendiri.

## Mencetak bilangan pecahan

Secara bawaan `cout` mencetak `double` dengan enam digit berarti. Soal sering
meminta jumlah angka di belakang koma tertentu:

```cpp
#include <iomanip>

double rata = 7.0 / 3.0;
cout << fixed << setprecision(2) << rata << endl;   // 2.33
```

`fixed` berarti "hitung digit setelah koma", `setprecision(2)` menetapkan
dua digit. Keduanya cukup ditulis sekali; pengaruhnya berlaku untuk semua
pencetakan berikutnya.

::: try-this
Buka `exercises/03/04-pecahan.cpp`. Ubah `setprecision(2)` menjadi
`setprecision(6)`, compile ulang, dan bandingkan keluarannya.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — Jumlah dua bilangan

Buka `exercises/03/homework/01-jumlah-dua.cpp`. Baca dua bilangan bulat dari
masukan standar, cetak jumlahnya. Tanpa kalimat pengantar apa pun. Ini bentuk
soal termudah yang ada di penilai daring — pastikan kamu bisa
mengirimkannya dengan benar.

### Soal 2 — Rata-rata tiga nilai

Buka `exercises/03/homework/02-rata-rata.cpp`. Baca tiga bilangan bulat,
cetak rata-ratanya dengan dua angka di belakang koma. Hati-hati pembagian
bulat.

### Soal 3 — Ubah detik

Buka `exercises/03/homework/03-detik.cpp`. Baca satu bilangan bulat berisi
jumlah detik, cetak dalam bentuk `jam menit detik` dipisahkan spasi.
Contoh: masukan `3725` menghasilkan `1 2 5`. Pakai `/` dan `%`.

### Soal 4 — Digit terakhir dan sisanya

Buka `exercises/03/homework/04-digit.cpp`. Baca satu bilangan bulat positif,
cetak dua baris: digit terakhirnya, lalu bilangan itu tanpa digit terakhir.
Contoh: masukan `4071` menghasilkan `1` lalu `407`.

### Tantangan — Deteksi luapan

Buka `exercises/03/homework/05-luapan.cpp`. File berisi perkalian dua
bilangan besar yang hasilnya salah karena disimpan di `int`. Jalankan dulu,
catat hasil salahnya, lalu perbaiki dengan `long long` sehingga keluarannya
benar. Tuliskan hasil sebelum dan sesudah perbaikan sebagai komentar di
bagian atas file.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](03-variabel-dan-masukan-solutions.html).
