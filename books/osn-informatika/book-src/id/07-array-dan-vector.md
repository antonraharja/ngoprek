# 07. Array dan vector

Sebagian besar soal OSN memberi sederet data: nilai ujian, tinggi pohon,
koordinat, berat barang. Menyimpannya di variabel terpisah jelas tidak
mungkin. Array dan `vector` adalah wadah untuk deretan data seperti itu.

## Array

```cpp
int a[5];              // lima kotak, isinya belum pasti
int b[5] = {3, 1, 4, 1, 5};

cout << b[0] << "\n";  // 3  -- indeks pertama adalah 0
cout << b[4] << "\n";  // 5  -- indeks terakhir adalah panjang - 1
b[2] = 99;
```

Aturan penting:

- Indeks dimulai dari **0**. Array berukuran `n` punya indeks `0` sampai
  `n - 1`.
- Ukurannya harus diketahui saat compile (angka tetap atau `const int`).
- Membaca atau menulis di luar batas **tidak** dicegah compiler. Programnya
  tetap jalan, dengan nilai sampah, atau berhenti mendadak.

Pola membaca `n` bilangan:

```cpp
const int MAKS = 100005;
int a[MAKS];

int n;
cin >> n;
for (int i = 0; i < n; i++) cin >> a[i];
```

::: note
Di lomba, array biasanya dibuat **global** (di luar `main`) dengan ukuran
sedikit lebih besar dari batas soal, misalnya `100005` untuk batas 100.000.
Array global boleh sangat besar, sedangkan array lokal di dalam fungsi
memakai memori tumpukan yang terbatas — `int a[1000000];` di dalam `main`
bisa membuat program berhenti mendadak.
:::

## Pola dasar pada array

```cpp
// jumlah
long long total = 0;
for (int i = 0; i < n; i++) total += a[i];

// terbesar dan terkecil
int besar = a[0], kecil = a[0];
for (int i = 1; i < n; i++) {
    if (a[i] > besar) besar = a[i];
    if (a[i] < kecil) kecil = a[i];
}

// mencacah yang memenuhi syarat
int genap = 0;
for (int i = 0; i < n; i++) if (a[i] % 2 == 0) genap++;

// mencari nilai, simpan posisinya
int posisi = -1;
for (int i = 0; i < n; i++) {
    if (a[i] == target) { posisi = i; break; }
}
```

Perhatikan pola "terbesar": nilai awalnya `a[0]`, bukan `0`. Kalau semua
datanya negatif, memulai dari `0` memberi jawaban salah.

::: try-this
Buka `exercises/07/03-pola-array.cpp`, jalankan dengan masukan
`5` lalu `-7 -2 -9 -4 -1`. Ubah nilai awal `besar` menjadi `0` dan lihat
jawabannya menjadi salah.
:::

## `vector`

`vector` adalah array yang ukurannya bisa berubah saat program berjalan.

```cpp
#include <vector>

vector<int> v;             // kosong
v.push_back(10);           // tambah di belakang
v.push_back(20);
cout << v.size() << "\n";  // 2
cout << v[0] << "\n";      // 10

vector<int> w(5, 0);       // 5 elemen, semuanya 0
vector<int> u = {3, 1, 4};
```

| Perintah          | Arti                                  |
|-------------------|---------------------------------------|
| `v.push_back(x)`  | menambah `x` di akhir                 |
| `v.size()`        | banyaknya elemen                      |
| `v[i]`            | elemen ke-`i` (mulai dari 0)          |
| `v.clear()`       | mengosongkan                          |
| `v.resize(n)`     | mengubah ukuran menjadi `n`           |

Menelusuri isi `vector`:

```cpp
for (int i = 0; i < (int)v.size(); i++) cout << v[i] << " ";

for (int x : v) cout << x << " ";      // bentuk singkat
```

::: warn
`v.size()` bertipe tak bertanda (*unsigned*). Menulis
`for (int i = 0; i < v.size() - 1; i++)` pada `vector` kosong membuat
`v.size() - 1` menjadi bilangan raksasa, bukan `-1`, dan perulangannya
berjalan jutaan kali. Ubah ke `(int)v.size()` seperti contoh di atas.
:::

Gunakan array biasa kalau ukurannya sudah diketahui dari batas soal, dan
`vector` kalau ukurannya baru ketahuan saat berjalan atau kalau perlu
dikirim ke fungsi.

## Mengurutkan

`sort` dari pustaka `<algorithm>` mengurutkan dari kecil ke besar:

```cpp
#include <algorithm>

sort(a, a + n);                  // array
sort(v.begin(), v.end());        // vector
```

Untuk urutan menurun:

```cpp
sort(v.begin(), v.end(), greater<int>());
```

Mengurutkan `n` data memerlukan sekitar `n log n` langkah — untuk 100.000
data hanya sekitar 1,7 juta langkah, sangat cepat. Banyak soal greedy di
Bab 12 dimulai dengan satu baris `sort`.

## Array dua dimensi

Untuk tabel atau peta:

```cpp
int grid[100][100];

for (int i = 0; i < baris; i++)
    for (int j = 0; j < kolom; j++)
        cin >> grid[i][j];
```

`grid[i][j]` berarti baris `i`, kolom `j`. Jumlah pekerjaannya `baris ×
kolom`, jadi peta 1000 × 1000 berarti sejuta langkah untuk sekali telusur.

## Array sebagai penanda: saringan bilangan prima

Salah satu pemakaian array yang paling sering di OSN: memakainya sebagai
daftar penanda. *Saringan Eratosthenes* mencari semua bilangan prima sampai
`n` dengan mencoret kelipatan setiap bilangan prima.

```cpp
const int MAKS = 1000001;
bool coret[MAKS];

void saring(int n) {
    coret[0] = coret[1] = true;
    for (int i = 2; (long long)i * i <= n; i++) {
        if (!coret[i]) {
            for (int j = i * i; j <= n; j += i) coret[j] = true;
        }
    }
}
```

Sesudah dijalankan, `coret[x] == false` berarti `x` prima. Memeriksa satu
per satu dengan cara akar memerlukan sekitar `n √n` langkah; saringan hanya
sekitar `n log log n` — untuk `n = 10⁶`, itu perbedaan antara beberapa detik
dan beberapa milidetik.

::: try-this
Buka `exercises/07/05-saringan.cpp` dan jalankan untuk `n = 1000000`.
Bandingkan waktunya dengan cara memeriksa satu per satu dari PR Bab 06.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — Statistik sederhana

Buka `exercises/07/homework/01-statistik.cpp`. Baca `n` lalu `n` bilangan
bulat. Cetak tiga baris: nilai terkecil, nilai terbesar, dan jumlah
seluruhnya.

### Soal 2 — Membalik urutan

Buka `exercises/07/homework/02-balik-array.cpp`. Baca `n` lalu `n`
bilangan. Cetak semuanya dalam urutan terbalik, dipisahkan spasi, tanpa
spasi di akhir baris.

### Soal 3 — Mencari nilai

Buka `exercises/07/homework/03-cari.cpp`. Baca `n`, lalu `n` bilangan, lalu
satu bilangan `target`. Cetak indeks **pertama** tempat `target` muncul
(indeks mulai dari 0), atau `-1` kalau tidak ada.

### Soal 4 — Jumlah tiap baris

Buka `exercises/07/homework/04-matriks.cpp`. Baca `b` dan `k` (banyak baris
dan kolom), lalu `b × k` bilangan. Cetak jumlah setiap baris, satu per
baris keluaran.

### Tantangan — Saringan Eratosthenes

Buka `exercises/07/homework/05-saringan.cpp`. Baca `n` (sampai 1.000.000),
cetak banyaknya bilangan prima dari 1 sampai `n` memakai saringan. Untuk
`n = 1.000.000` jawabannya 78.498, dan programmu harus selesai di bawah
satu detik.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](07-array-dan-vector-solutions.html).
