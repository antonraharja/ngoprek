# 11. Brute force — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/11/homework/solutions/`.

## Soal 1 — Pasangan berjumlah k

**Soal.** Cacah pasangan `(i, j)`, `i < j`, dengan `a[i] + a[j] == k`.

**Cara berpikir.** Hitung dulu: `n ≤ 2.000` berarti n²/2 = 2 juta pasangan.
Aman. Brute force dua perulangan sudah merupakan jawaban penuh.

Kunci kebenarannya ada pada `j = i + 1`. Kalau ditulis `j = 0`, setiap
pasangan terhitung dua kali dan elemen ikut dipasangkan dengan dirinya
sendiri.

**Pembahasan.**

```cpp
int banyak = 0;
for (int i = 0; i < n; i++)
    for (int j = i + 1; j < n; j++)
        if (a[i] + a[j] == k) banyak++;
```

**Kesalahan umum.**

- Memakai `int` untuk pencacah ketika soal memungkinkan jawaban lebih dari
  2 × 10⁹ (misalnya semua elemen sama dan `k` pas). Untuk `n = 2.000`
  maksimalnya sekitar 2 juta, jadi `int` cukup di sini — tetapi periksa
  batasnya setiap kali.
- Menjumlahkan `a[i] + a[j]` dalam `int` ketika elemennya mendekati 10⁹.
  Dua elemen sebesar itu sudah melewati batas.

## Soal 2 — Tripel Pythagoras

**Soal.** Cacah tripel `a < b < c ≤ n` dengan `a² + b² = c²`.

**Cara berpikir.** Tiga perulangan bersarang dengan syarat `a < b < c`
memberi sekitar n³/6 langkah. Untuk `n = 300` itu 4,5 juta — masuk dengan
mudah.

Tetapi ini juga contoh pemangkasan dari bab: `c` tidak perlu dicari.
Setelah `a` dan `b` dipilih, `c` **dihitung** sebagai akar dari
`a² + b²`, lalu diperiksa apakah bilangan bulat. Jumlah langkahnya turun
menjadi n²/2 = 45.000.

**Pembahasan (tiga perulangan).**

```cpp
int banyak = 0;
for (int a = 1; a <= n; a++)
    for (int b = a + 1; b <= n; b++)
        for (int c = b + 1; c <= n; c++)
            if (a * a + b * b == c * c) banyak++;
```

**Pembahasan (dua perulangan).**

```cpp
int kuadrat = a * a + b * b;
int c = (int)sqrt((double)kuadrat);
for (int d = c - 1; d <= c + 1; d++)
    if (d > b && d <= n && d * d == kuadrat) banyak++;
```

Pemeriksaan `c − 1` sampai `c + 1` ada karena `sqrt` bekerja dengan
`double` dan bisa meleset satu. Kebiasaan ini menyelamatkan banyak jawaban.

Untuk `n = 20` jawabannya 6, untuk `n = 300` jawabannya 209.

**Kesalahan umum.**

- Menulis `b = 1` dan `c = 1` sebagai batas bawah, lalu menghitung tripel
  yang sama beberapa kali dalam urutan berbeda.
- Mempercayai `(int)sqrt(...)` tanpa memeriksa tetangganya.

## Soal 3 — Himpunan bagian berjumlah k

**Soal.** Cacah himpunan bagian yang jumlahnya `k`, `n ≤ 20`.

**Cara berpikir.** 2²⁰ ≈ 1 juta kemungkinan, masing-masing butuh 20 langkah
penjumlahan: 21 juta. Masuk.

Setiap bilangan `mask` dari 0 sampai 2ⁿ − 1 adalah satu himpunan bagian.
`mask & (1 << i)` memeriksa apakah barang ke-`i` ikut terpilih.

**Pembahasan.**

```cpp
int banyak = 0;
for (int mask = 0; mask < (1 << n); mask++) {
    long long jumlah = 0;
    for (int i = 0; i < n; i++)
        if (mask & (1 << i)) jumlah += a[i];
    if (jumlah == k) banyak++;
}
```

**Kesalahan umum.**

- Menulis `1 << n` dengan `n` sampai 31 atau lebih; hasilnya meluap. Untuk
  `n` besar gunakan `1LL << n`.
- Memakai `int` untuk `jumlah`. Dua puluh elemen bernilai 10⁹ menghasilkan
  2 × 10¹⁰.
- Lupa bahwa `mask = 0` adalah himpunan kosong dengan jumlah 0 — yang
  memang harus ikut terhitung ketika `k = 0`.

## Soal 4 — Urutan terbaik

**Soal.** Jalur terpendek mengunjungi semua kota, mulai dari kota 0,
`n ≤ 8`.

**Cara berpikir.** Kota 0 tetap di awal, jadi yang diatur urutannya hanya
`n − 1` kota sisanya: paling banyak 7! = 5.040 urutan. Setiap urutan
memerlukan `n` langkah untuk menjumlahkan jaraknya. Sangat ringan.

`next_permutation` menghasilkan urutan berikutnya dan mengembalikan `false`
setelah urutan terakhir — karena itu datanya harus **terurut** sebelum
perulangan `do ... while` dimulai.

**Pembahasan.**

```cpp
int kota[16];
int m = 0;
for (int i = 1; i < n; i++) kota[m++] = i;
sort(kota, kota + m);

int terpendek = 2000000000;
do {
    int panjang = 0, sekarang = 0;
    for (int i = 0; i < m; i++) {
        panjang += jarak[sekarang][kota[i]];
        sekarang = kota[i];
    }
    if (panjang < terpendek) terpendek = panjang;
} while (next_permutation(kota, kota + m));
```

Untuk contoh 4 kota pada berkas PR, jawabannya 65 (jalur 0 → 2 → 1 → 3:
15 + 35 + 25 = 75; jalur 0 → 1 → 3 → 2: 10 + 25 + 30 = 65).

**Kesalahan umum.**

- Ikut mempermutasikan kota 0, sehingga jalur yang tidak berawal di kota 0
  ikut dihitung.
- Lupa `sort` sebelum `do ... while`, sehingga sebagian urutan terlewat.
- Lupa kasus `n = 1`, ketika tidak ada perpindahan sama sekali.

## Tantangan — Nilai sebagian

**Soal.** Tulis versi O(n²) dan O(n) untuk selisih terbesar `a[j] − a[i]`
dengan `i < j`, lalu bandingkan.

**Cara berpikir.** Versi lambat adalah definisi soal yang ditulis apa
adanya. Versi cepat berasal dari satu pengamatan: saat berada di posisi
`j`, nilai `a[i]` terbaik adalah yang **terkecil di antara semua posisi
sebelum `j`**. Jadi cukup satu variabel `terkecil` yang diperbarui sambil
berjalan.

Urutan di dalam perulangan penting: hitung dulu selisih memakai `terkecil`
yang lama (yang pasti berasal dari indeks lebih kecil), baru perbarui
`terkecil`. Kalau dibalik, `a[j] − a[j]` ikut terhitung dan syarat `i < j`
dilanggar.

**Pembahasan.**

```cpp
int cepat(int a[], int n) {
    int terbaik = -2000000000;
    int terkecil = a[0];
    for (int j = 1; j < n; j++) {
        if (a[j] - terkecil > terbaik) terbaik = a[j] - terkecil;
        if (a[j] < terkecil) terkecil = a[j];
    }
    return terbaik;
}
```

Hasil pengukuran pada `n = 50.000` (komputer penulis):

| Versi   | Waktu         |
|---------|---------------|
| O(n²)   | 0,57 detik    |
| O(n)    | 0,000024 detik |

Untuk `n = 200.000`, versi O(n²) memerlukan sekitar 16 kali lipat dari 0,57
detik — sekitar 9 detik, jauh melewati batas waktu. Versi O(n) tetap
sepersekian milidetik. Inilah bentuk nyata tabel batasan Bab 10.

**Kesalahan umum.**

- Memperbarui `terkecil` sebelum menghitung selisih.
- Memberi nilai awal `terbaik = 0`. Untuk data menurun seperti `5 3 1`,
  jawabannya negatif dan versi itu salah.
