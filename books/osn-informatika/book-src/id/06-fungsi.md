# 06. Fungsi

Fungsi adalah potongan kode yang diberi nama, bisa dipanggil berkali-kali,
dan bisa diuji sendiri. Di OSN, fungsi dipakai untuk memecah soal menjadi
bagian-bagian kecil yang masing-masing mudah dipastikan benar.

## Bentuk sebuah fungsi

```cpp
int kuadrat(int x) {
    return x * x;
}

int main() {
    cout << kuadrat(5) << "\n";   // 25
    return 0;
}
```

Bagian-bagiannya:

| Bagian    | Contoh        | Arti                                       |
|-----------|---------------|--------------------------------------------|
| tipe hasil| `int`         | tipe nilai yang dikembalikan                |
| nama      | `kuadrat`     | nama untuk memanggilnya                     |
| parameter | `(int x)`     | masukan fungsi, boleh kosong atau lebih dari satu |
| `return`  | `return x * x;` | nilai yang dikirim balik ke pemanggil     |

Fungsi harus **ditulis di atas** tempat ia dipanggil, atau dideklarasikan
lebih dulu:

```cpp
int kuadrat(int x);      // deklarasi (prototipe)

int main() {
    cout << kuadrat(5) << "\n";
}

int kuadrat(int x) {     // definisi, boleh di bawah
    return x * x;
}
```

## Fungsi tanpa nilai kembali

Kalau fungsi hanya mengerjakan sesuatu (biasanya mencetak), tipenya `void`:

```cpp
void garis(int panjang) {
    for (int i = 0; i < panjang; i++) cout << "-";
    cout << "\n";
}
```

## Beberapa parameter

```cpp
int maksimum(int a, int b) {
    return (a > b) ? a : b;
}

bool di_dalam(int x, int bawah, int atas) {
    return x >= bawah && x <= atas;
}
```

Fungsi yang mengembalikan `bool` sangat berguna: namanya menjelaskan maksud
kondisi, sehingga `if (di_dalam(x, 1, 100))` langsung terbaca.

::: try-this
Buka `exercises/06/01-fungsi.cpp`. Tambahkan fungsi `int kubik(int x)` dan
panggil dari `main`.
:::

## Variabel lokal dan cakupan

Variabel yang dibuat di dalam fungsi hanya hidup di dalam fungsi itu.

```cpp
void f() {
    int x = 10;     // hanya ada di dalam f
}

int main() {
    // cout << x;   // error: 'x' was not declared in this scope
}
```

Hal yang sama berlaku untuk blok `{ ... }` di dalam `if` atau `for`: variabel
`i` pada `for (int i = ...)` tidak ada setelah perulangan selesai.

## Nilai salinan dan referensi

Secara bawaan, parameter dikirim sebagai **salinan**. Mengubahnya di dalam
fungsi tidak mengubah variabel asli:

```cpp
void tambah_salah(int x) { x += 100; }

int a = 5;
tambah_salah(a);
cout << a << "\n";      // tetap 5
```

Tanda `&` membuat parameter menjadi **referensi** — nama lain untuk variabel
aslinya:

```cpp
void tambah_benar(int &x) { x += 100; }

int a = 5;
tambah_benar(a);
cout << a << "\n";      // 105
```

::: note
Referensi juga dipakai untuk alasan kecepatan. Mengirim `vector` besar
sebagai salinan berarti menyalin seluruh isinya setiap kali fungsi dipanggil.
Menulis `void proses(vector<int> &v)` menghindari salinan itu. Bab 07
membahas `vector`.
:::

## Rekursi

Fungsi boleh memanggil dirinya sendiri. Bentuk ini disebut **rekursi**, dan
setiap fungsi rekursif butuh dua hal:

1. **Kasus dasar** — kondisi berhenti, tanpa pemanggilan lagi.
2. **Langkah mengecil** — pemanggilan pada soal yang lebih kecil.

```cpp
long long faktorial(int n) {
    if (n <= 1) return 1;          // kasus dasar
    return n * faktorial(n - 1);   // langkah mengecil
}
```

Menelusuri `faktorial(4)`:

    faktorial(4) = 4 * faktorial(3)
                 = 4 * 3 * faktorial(2)
                 = 4 * 3 * 2 * faktorial(1)
                 = 4 * 3 * 2 * 1
                 = 24

::: warn
Tanpa kasus dasar, fungsi memanggil dirinya sampai memori tumpukan habis dan
program berhenti mendadak (*stack overflow*, di penilai muncul sebagai
*Runtime Error*). Selalu tulis kasus dasar lebih dulu.
:::

## Ketika rekursi menjadi lambat

Fungsi Fibonacci ditulis rekursif dengan sangat mudah:

```cpp
long long fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}
```

Tetapi cobalah `fib(45)`: komputermu akan berpikir lama sekali. Sebabnya,
`fib(43)` dihitung dua kali, `fib(42)` tiga kali, `fib(41)` lima kali, dan
seterusnya — jumlah pemanggilannya tumbuh seperti deret Fibonacci itu
sendiri.

Bandingkan dengan versi perulangan yang hanya menyimpan dua nilai terakhir:

```cpp
long long fib_cepat(int n) {
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return a;
}
```

Perbedaan waktunya bukan sedikit: yang satu menit, yang lain sepersekian
detik. Persoalan "perhitungan yang sama diulang-ulang" inilah yang
diselesaikan **dynamic programming** di Bab 13.

::: try-this
Buka `exercises/06/04-fibonacci.cpp`. Jalankan untuk `n = 30`, lalu `n = 40`,
lalu `n = 45`, dan rasakan bedanya. Versi perulangan di file yang sama
langsung menjawab.
:::

## Kenapa fungsi penting di lomba

- **Menguji bagian kecil.** `bool prima(long long n)` bisa dicoba dengan 1,
  2, 9, dan 97 sebelum dipakai di soal besar.
- **Mengurangi salah tulis.** Logika yang dipakai tiga kali cukup ditulis
  sekali.
- **Membuat kode terbaca saat waktu menipis.** `if (prima(x))` lebih cepat
  dipahami daripada tujuh baris perulangan di tengah `main`.

## Pekerjaan rumah

::: homework
### Soal 1 — Fungsi maksimum

Buka `exercises/06/homework/01-maksimum.cpp`. Tulis fungsi
`int maksimum(int a, int b)` dan `int maksimum3(int a, int b, int c)` yang
memakai fungsi pertama. Baca tiga bilangan, cetak yang terbesar.

### Soal 2 — Cacah bilangan prima

Buka `exercises/06/homework/02-cacah-prima.cpp`. Tulis fungsi
`bool prima(long long n)` (pakai cara akar dari Bab 05), lalu baca `n` dan
cetak berapa banyak bilangan prima dari 1 sampai `n`. Uji dengan `n = 100`;
jawabannya 25.

### Soal 3 — Pangkat rekursif

Buka `exercises/06/homework/03-pangkat.cpp`. Tulis fungsi
`long long pangkat(long long a, int b)` secara rekursif: `a` dipangkatkan
`b`, dengan kasus dasar `b == 0` bernilai 1. Baca `a` dan `b`, cetak
hasilnya. Jaga agar `b` tidak lebih dari 60 supaya hasilnya masih muat di
`long long`.

### Soal 4 — Membalik bilangan

Buka `exercises/06/homework/04-balik.cpp`. Tulis fungsi
`long long balik(long long n)` yang mengembalikan bilangan dengan urutan
digit terbalik (`4071` menjadi `1704`). Pakai fungsi itu untuk memeriksa
apakah sebuah bilangan **palindrom**, lalu cetak `YA` atau `TIDAK`.

### Tantangan — Fibonacci dengan ingatan

Buka `exercises/06/homework/05-fib-ingat.cpp`. Fungsi `fib` rekursif lambat
karena menghitung ulang hal yang sama. Tambahkan sebuah array global
`long long ingat[100]` berisi `-1`, lalu: sebelum menghitung, periksa apakah
jawabannya sudah ada di `ingat`; sesudah menghitung, simpan ke sana.
Bandingkan waktu `fib(45)` sebelum dan sesudahnya. Cara ini bernama
*memoization*, dan merupakan setengah dari isi Bab 13.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](06-fungsi-solutions.html).
