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

Array adalah `n` kotak bertipe sama yang berderet rapat di memori. Yang
membuatnya cepat: komputer hanya perlu tahu di mana kotak pertama berada,
lalu kotak ke-`i` dicari dengan satu perhitungan — **letak awal ditambah `i`
kali ukuran satu kotak**. Karena itulah indeks dimulai dari `0`: `a[0]`
berarti "nol kotak dari awal".

```text
indeks:    0     1     2     3     4
        +-----+-----+-----+-----+-----+
b:      |  3  |  1  |  4  |  1  |  5  |
        +-----+-----+-----+-----+-----+
```

Mengambil `b[3]` memerlukan waktu yang sama dengan mengambil `b[0]`, tidak
peduli arraynya berisi lima atau sejuta kotak.

Aturan penting:

- Indeks dimulai dari **0**. Array berukuran `n` punya indeks `0` sampai
  `n - 1`.
- Ukurannya harus diketahui saat compile (angka tetap atau `const int`).
- Membaca atau menulis di luar batas **tidak** dicegah compiler. Programnya
  tetap jalan, dengan nilai sampah, atau berhenti mendadak.

::: warn
Indeks di luar batas adalah penyebab *Runtime Error* nomor satu di OSN.
Menulis `a[n]` pada array berukuran `n` berarti menyentuh kotak milik
variabel lain — kadang programnya berhenti mendadak, kadang jalan terus
dengan jawaban yang salah di komputermu tetapi benar di komputer penilai
(atau sebaliknya). Gejala khasnya: program berjalan benar untuk contoh
kecil, lalu *Runtime Error* pada subsoal besar.

Dua pencegahannya: pakai `for (int i = 0; i < n; i++)` (bukan `<=`), dan
beri array ukuran sedikit lebih besar dari batas soal.
:::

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
datanya negatif, memulai dari `0` memberi jawaban salah. Karena nilai
awalnya sudah `a[0]`, perulangannya mulai dari `i = 1` — memeriksa `a[0]`
lagi tidak salah, hanya mubazir.

Keempat pola di atas punya bentuk yang sama: satu penelusuran, satu
penampung, satu keputusan per elemen. Jumlah langkahnya O(n), jadi semuanya
tetap cepat sampai `n` jutaan. Begitu sebuah soal menuntut membandingkan
setiap elemen dengan **setiap elemen lain**, barulah pekerjaannya melonjak
menjadi n² — dan itu yang dibahas Bab 11.

::: try-this
Buka <a class="src-link" href="../exercises/07/01-array.cpp" target="_blank" rel="noopener"><code>exercises/07/01-array.cpp</code></a>. Tambahkan satu perulangan yang mencetak
isi array dari belakang ke depan, lalu satu lagi yang mencetak hanya elemen
berindeks genap.
:::

::: try-this
Buka <a class="src-link" href="../exercises/07/03-pola-array.cpp" target="_blank" rel="noopener"><code>exercises/07/03-pola-array.cpp</code></a>, jalankan dengan masukan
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

`push_back` menambah satu elemen di belakang, dan `vector` mengurus sendiri
pembesaran memorinya. Biayanya rata-rata tetap kecil, jadi menambah sejuta
elemen satu per satu tetap cepat.

| Pertimbangan               | Array biasa            | `vector`                  |
|----------------------------|------------------------|---------------------------|
| ukuran                     | tetap, diketahui saat compile | bisa berubah saat berjalan |
| ukurannya sendiri          | harus disimpan sendiri di variabel `n` | `v.size()`     |
| dikirim ke fungsi          | butuh ikut mengirim `n`| cukup `vector<int> &v`    |
| array dua dimensi tak beraturan | sulit             | mudah (`vector<vector<int>>`) |
| kecepatan                  | sedikit lebih cepat    | praktis sama              |

Gunakan array biasa kalau ukurannya sudah diketahui dari batas soal, dan
`vector` kalau ukurannya baru ketahuan saat berjalan atau kalau perlu
dikirim ke fungsi.

::: try-this
Buka <a class="src-link" href="../exercises/07/02-vector.cpp" target="_blank" rel="noopener"><code>exercises/07/02-vector.cpp</code></a>. Tambahkan `v.pop_back();` sesudah
beberapa `push_back`, cetak `v.size()` sebelum dan sesudahnya, lalu
perhatikan elemen mana yang hilang.
:::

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

Dua nilai yang diberikan ke `sort` adalah **awal** dan **satu sesudah
akhir**. Jadi `sort(a, a + n)` mengurutkan `a[0]` sampai `a[n-1]`, dan
`sort(a + 2, a + 5)` hanya mengurutkan tiga elemen di tengah. Pola "satu
sesudah akhir" ini dipakai seluruh pustaka standar C++.

Mengurutkan `n` data memerlukan sekitar `n log n` langkah — untuk 100.000
data sekitar 1,7 juta langkah, sangat cepat. Bandingkan dengan mengurutkan
sendiri memakai dua perulangan bersarang, yang memerlukan sekitar 5 miliar
langkah untuk `n` yang sama. Di lomba, mengurutkan sendiri hampir tidak
pernah benar sebagai pilihan.

Mengurutkan sering mengubah soal yang tampak sulit menjadi mudah:
"dua bilangan yang paling mirip" menjadi "dua bilangan bertetangga"
(Bab 08), "ambil yang paling untung" menjadi "ambil dari depan" (Bab 12).
Banyak soal greedy di Bab 12 memang dimulai dengan satu baris `sort`.

::: try-this
Buka <a class="src-link" href="../exercises/07/06-urut.cpp" target="_blank" rel="noopener"><code>exercises/07/06-urut.cpp</code></a>. Jalankan apa adanya, lalu ubah satu
pemanggilan `sort` menjadi versi menurun dengan `greater<int>()` dan
perhatikan perbedaan keluarannya.
:::

## Array dua dimensi

Untuk tabel atau peta:

```cpp
int grid[100][100];

for (int i = 0; i < baris; i++)
    for (int j = 0; j < kolom; j++)
        cin >> grid[i][j];
```

`grid[i][j]` berarti baris `i`, kolom `j` — **baris dulu, baru kolom**.
Urutan ini sumber kebingungan yang sering, karena pada koordinat matematika
biasanya `x` (mendatar) disebut lebih dulu.

```text
            j=0   j=1   j=2
         +-----+-----+-----+
   i=0   |  7  |  2  |  9  |     grid[0][2] bernilai 9
         +-----+-----+-----+
   i=1   |  4  |  1  |  3  |     grid[1][0] bernilai 4
         +-----+-----+-----+
```

Jumlah pekerjaannya `baris × kolom`, jadi peta 1000 × 1000 berarti sejuta
langkah untuk sekali telusur.

Ukuran array dua dimensi cepat menjadi besar: `int grid[1000][1000]` sudah
memakai sekitar 4 MB, dan `int grid[5000][5000]` sekitar 100 MB — melebihi
batas memori sebagian besar soal. Kalau batas barisnya besar sedangkan
kolomnya kecil, tulis `grid[100005][5]`, bukan sebaliknya.

::: try-this
Buka <a class="src-link" href="../exercises/07/04-dua-dimensi.cpp" target="_blank" rel="noopener"><code>exercises/07/04-dua-dimensi.cpp</code></a>. Tambahkan perulangan yang mencetak
jumlah setiap **kolom** (bukan baris). Petunjuk: tukar peran `i` dan `j`
pada perulangan bersarangnya.
:::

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

Telusuri untuk `n = 30`. Mula-mula semua dianggap belum dicoret, lalu:

| `i` | Yang dicoret               | Sisa yang belum dicoret              |
|-----|----------------------------|--------------------------------------|
| 2   | 4, 6, 8, …, 30             | 2 3 5 7 9 11 13 15 17 19 21 23 25 27 29 |
| 3   | 9, 12, 15, …, 30           | 2 3 5 7 11 13 17 19 23 25 29         |
| 4   | dilewati (4 sudah dicoret)  | —                                    |
| 5   | 25, 30                     | 2 3 5 7 11 13 17 19 23 29            |

Perulangan berhenti di `i = 6` karena 6 × 6 melewati 30. Yang tersisa
persis sepuluh bilangan prima sampai 30.

Dua rinciannya layak diperhatikan. Pencoretan dimulai dari `i * i`, bukan
dari `2 * i`, karena kelipatan yang lebih kecil sudah pasti dicoret oleh
bilangan prima yang lebih kecil. Dan bilangan yang sudah dicoret dilewati
seluruhnya, karena kelipatannya pun sudah tercoret.

Sesudah dijalankan, `coret[x] == false` berarti `x` prima. Memeriksa satu
per satu dengan cara akar memerlukan sekitar `n √n` langkah; saringan hanya
sekitar `n log log n` — untuk `n = 10⁶`, itu perbedaan antara beberapa detik
dan beberapa milidetik.

::: try-this
Buka <a class="src-link" href="../exercises/07/05-saringan.cpp" target="_blank" rel="noopener"><code>exercises/07/05-saringan.cpp</code></a> dan jalankan untuk `n = 1000000`.
Bandingkan waktunya dengan cara memeriksa satu per satu dari PR Bab 06.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — Statistik sederhana

Buka <a class="src-link" href="../exercises/07/homework/01-statistik.cpp" target="_blank" rel="noopener"><code>exercises/07/homework/01-statistik.cpp</code></a>. Baca `n` lalu `n` bilangan
bulat. Cetak tiga baris: nilai terkecil, nilai terbesar, dan jumlah
seluruhnya.

### Soal 2 — Membalik urutan

Buka <a class="src-link" href="../exercises/07/homework/02-balik-array.cpp" target="_blank" rel="noopener"><code>exercises/07/homework/02-balik-array.cpp</code></a>. Baca `n` lalu `n`
bilangan. Cetak semuanya dalam urutan terbalik, dipisahkan spasi, tanpa
spasi di akhir baris.

### Soal 3 — Mencari nilai

Buka <a class="src-link" href="../exercises/07/homework/03-cari.cpp" target="_blank" rel="noopener"><code>exercises/07/homework/03-cari.cpp</code></a>. Baca `n`, lalu `n` bilangan, lalu
satu bilangan `target`. Cetak indeks **pertama** tempat `target` muncul
(indeks mulai dari 0), atau `-1` kalau tidak ada.

### Soal 4 — Jumlah tiap baris

Buka <a class="src-link" href="../exercises/07/homework/04-matriks.cpp" target="_blank" rel="noopener"><code>exercises/07/homework/04-matriks.cpp</code></a>. Baca `b` dan `k` (banyak baris
dan kolom), lalu `b × k` bilangan. Cetak jumlah setiap baris, satu per
baris keluaran.

### Tantangan — Saringan Eratosthenes

Buka <a class="src-link" href="../exercises/07/homework/05-saringan.cpp" target="_blank" rel="noopener"><code>exercises/07/homework/05-saringan.cpp</code></a>. Baca `n` (sampai 1.000.000),
cetak banyaknya bilangan prima dari 1 sampai `n` memakai saringan. Untuk
`n = 1.000.000` jawabannya 78.498, dan programmu harus selesai di bawah
satu detik.
:::

## Kesalahan yang paling sering

| Yang ditulis                               | Akibatnya                              |
|--------------------------------------------|----------------------------------------|
| `for (int i = 1; i <= n; i++) a[i]` pada array 0-indeks | melewati `a[0]`, menyentuh `a[n]` |
| `int a[n];` dengan `n` dari `cin`          | ukuran array harus tetap; pakai `vector` atau array global besar |
| `int a[1000000];` di dalam `main`          | memori tumpukan habis, program berhenti mendadak |
| `besar = 0` untuk data yang bisa negatif   | jawaban salah                          |
| `i < v.size() - 1` pada `vector` kosong    | berputar jutaan kali; pakai `(int)v.size()` |
| lupa `sort` sebelum `next_permutation`     | sebagian susunan tidak pernah muncul   |
| `sort(a, a + n)` ditulis `sort(a, a + n - 1)` | elemen terakhir tidak ikut terurut  |

## Ringkasan

- Array menyimpan `n` nilai bertipe sama secara berderet; indeksnya `0`
  sampai `n - 1`, dan mengaksesnya selalu sama cepat.
- Menyentuh indeks di luar batas tidak dicegah compiler dan merupakan
  penyebab *Runtime Error* yang paling sering.
- Array besar dibuat global dengan ukuran sedikit di atas batas soal.
- `vector` dipakai bila ukurannya baru diketahui saat berjalan;
  `v.size()` bertipe tak bertanda, jadi beri `(int)` sebelum dikurangi.
- `sort` bekerja pada rentang awal sampai **satu sesudah akhir**, memerlukan
  sekitar `n log n` langkah, dan sering mengubah soal sulit menjadi mudah.
- Array dua dimensi diakses `grid[baris][kolom]`; ukurannya cepat
  menghabiskan memori.
- Array penanda (`bool`) adalah alat serbaguna; saringan Eratosthenes adalah
  contoh terpentingnya.

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](07-array-dan-vector-solutions.html).
