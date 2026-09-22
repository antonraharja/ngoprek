# 17. Permutasi dan kombinasi

Bab sebelumnya mencacah dengan dua aturan dasar. Bab ini memberi nama dan
rumus untuk dua pola yang paling sering muncul: memilih **dengan**
memperhatikan urutan (permutasi) dan **tanpa** memperhatikan urutan
(kombinasi).

Satu pertanyaan memisahkan keduanya:

> Apakah menukar urutan menghasilkan hasil yang berbeda?

- Menyusun tiga orang sebagai ketua, sekretaris, bendahara → **ya**, urutan
  penting → permutasi.
- Memilih tiga orang untuk masuk tim → **tidak**, urutan tidak penting →
  kombinasi.

## Faktorial

`n!` adalah hasil kali 1 sampai `n`, dan `0! = 1`.

| `n` | `n!`      |
|-----|-----------|
| 0   | 1         |
| 1   | 1         |
| 5   | 120       |
| 10  | 3.628.800 |
| 20  | 2,4 × 10¹⁸ (batas `long long`) |

Faktorial membesar sangat cepat: `21!` sudah tidak muat di `long long`.
Karena itu soal yang memakai faktorial hampir selalu meminta jawabannya
modulo 10⁹ + 7.

## Permutasi

**Menyusun seluruh `n` benda** ada `n!` cara: pilihan pertama `n`, berikutnya
`n − 1`, dan seterusnya — aturan perkalian menurun dari Bab 16.

**Menyusun `r` dari `n` benda** (urutan penting):

> P(n, r) = n! / (n − r)! = n × (n−1) × … × (n−r+1)

Contoh: dari 10 siswa dipilih ketua, sekretaris, dan bendahara:
P(10, 3) = 10 × 9 × 8 = 720.

**Permutasi dengan unsur yang sama.** Kalau ada benda yang tidak bisa
dibedakan, bagi dengan faktorial banyaknya masing-masing:

> n! / (n₁! × n₂! × … )

Contoh: susunan huruf pada kata `OSNOSN` (6 huruf: O×2, S×2, N×2):
6! / (2! × 2! × 2!) = 720 / 8 = **90**.

::: try-this
Buka `exercises/17/01-permutasi.cpp`. Program itu menghitung susunan huruf
`OSNOSN` dengan rumus, lalu memeriksanya dengan `next_permutation` yang
mencacah susunan berbeda satu per satu. Ubah katanya menjadi `AAB` dan
periksa jawabannya 3.
:::

## Kombinasi

**Memilih `r` dari `n` benda** tanpa memperhatikan urutan:

> C(n, r) = n! / (r! × (n − r)!)

Hubungannya dengan permutasi: setiap kelompok berisi `r` benda bisa disusun
dalam `r!` urutan, jadi C(n, r) = P(n, r) / r!.

Contoh: dari 10 siswa dipilih 3 untuk tim: C(10, 3) = 720 / 6 = **120**.

Sifat yang sering dipakai:

| Sifat                                    | Arti                                   |
|------------------------------------------|----------------------------------------|
| C(n, 0) = C(n, n) = 1                    | satu cara memilih semua atau tidak satu pun |
| C(n, r) = C(n, n − r)                    | memilih `r` sama dengan membuang `n−r` |
| C(n, r) = C(n−1, r−1) + C(n−1, r)        | segitiga Pascal                        |
| C(n,0) + C(n,1) + … + C(n,n) = 2ⁿ        | seluruh himpunan bagian                |

Baris ketiga adalah yang paling berguna untuk program: ia mengubah
kombinasi menjadi dynamic programming. Bacanya: benda ke-`n` ikut dipilih
(sisa `r−1` dari `n−1`) atau tidak ikut (`r` dari `n−1`).

## Segitiga Pascal

```text
n=0             1
n=1           1   1
n=2         1   2   1
n=3       1   3   3   1
n=4     1   4   6   4   1
n=5   1   5  10  10   5   1
```

Setiap angka adalah jumlah dua angka di atasnya. Dalam kode:

```cpp
long long C[1005][1005];

for (int n = 0; n <= batas; n++) {
    C[n][0] = 1;
    for (int r = 1; r <= n; r++)
        C[n][r] = (C[n-1][r-1] + C[n-1][r]) % MOD;
}
```

Cara ini O(n²) dan tidak memerlukan pembagian sama sekali — cocok untuk
`n` sampai beberapa ribu.

## Kombinasi modulo untuk `n` besar

Untuk `n` sampai sejuta, tabel Pascal terlalu besar (10¹² sel). Yang dipakai
adalah rumus faktorial, dengan pembagian diganti perkalian invers modulo
(Bab 14):

```cpp
long long fakt[1000005];

void siapkan(int n) {
    fakt[0] = 1;
    for (int i = 1; i <= n; i++) fakt[i] = fakt[i-1] * i % MOD;
}

long long kombinasi(int n, int r) {
    if (r < 0 || r > n) return 0;
    long long atas = fakt[n];
    long long bawah = fakt[r] * fakt[n-r] % MOD;
    return atas * pangkat_mod(bawah, MOD - 2, MOD) % MOD;
}
```

Inilah pemakaian teorema Fermat kecil yang paling sering di OSN: tanpa
invers modulo, rumus kombinasi tidak bisa dihitung.

::: warn
Jangan menghitung `fakt[n] / (fakt[r] * fakt[n-r])` dengan pembagian biasa
setelah di-modulo. Nilai `fakt` yang tersimpan sudah berupa sisa, dan
pembagian bulat atasnya menghasilkan angka yang sama sekali tidak
berhubungan dengan jawaban.
:::

::: try-this
Buka `exercises/17/03-kombinasi-mod.cpp`. Program itu menghitung C(n, r)
dengan tiga cara — Pascal, faktorial + invers, dan pembagian biasa yang
salah — lalu membandingkannya. Jalankan untuk `n = 30, r = 15`.
:::

## Pola soal

**Jalur di papan.** Dari pojok kiri atas ke pojok kanan bawah papan
`b × k`, hanya boleh melangkah ke kanan atau ke bawah. Setiap jalur terdiri
dari `b−1` langkah bawah dan `k−1` langkah kanan; jawabannya tinggal memilih
posisi langkah bawah di antara seluruh langkah:

> C((b−1) + (k−1), b−1)

**Memilih tim.** "Berapa cara memilih 5 dari 12 pemain" → C(12, 5).

**Membagi menjadi dua kelompok.** "Berapa cara membagi 10 orang menjadi dua
kelompok berisi 4 dan 6" → C(10, 4).

**Himpunan bagian.** "Berapa himpunan bagian dari `n` benda" → 2ⁿ, yang juga
merupakan jumlah satu baris segitiga Pascal.

## Pekerjaan rumah

::: homework
### Soal 1 — Hitung di kertas

Tulis jawaban dan caranya:

a. Berapa susunan berbeda dari huruf-huruf kata `BUKU`?
b. Dari 8 siswa dipilih 3 untuk lomba. Berapa cara kalau ketiganya punya
   tugas berbeda? Berapa kalau tugasnya sama?
c. Berapa jalur dari pojok kiri atas ke pojok kanan bawah papan 3 × 4 kalau
   hanya boleh ke kanan dan ke bawah?
d. Sebuah kelas berisi 10 siswa. Berapa cara memilih paling sedikit satu
   siswa (kelompok boleh berapa pun ukurannya)?

### Soal 2 — Segitiga Pascal

Buka `exercises/17/homework/02-pascal.cpp`. Baca `n` (≤ 30), cetak
segitiga Pascal baris 0 sampai `n`, satu baris per baris keluaran, angka
dipisahkan spasi tanpa spasi di akhir.

### Soal 3 — Kombinasi modulo

Buka `exercises/17/homework/03-kombinasi.cpp`. Baca `q` (≤ 100.000)
pertanyaan, masing-masing berisi `n` dan `r` (`n` ≤ 1.000.000). Cetak
C(n, r) mod 1.000.000.007 untuk setiap pertanyaan. Siapkan tabel faktorial
sekali di awal.

### Soal 4 — Jalur di papan

Buka `exercises/17/homework/04-jalur.cpp`. Baca `b` dan `k` (masing-masing
≤ 500.000). Cetak banyaknya jalur dari pojok kiri atas ke pojok kanan bawah
modulo 1.000.000.007.

### Tantangan — Periksa rumusmu

Buka `exercises/17/homework/05-periksa-rumus.cpp`. Tulis dua fungsi:
`rumus(n, r)` memakai segitiga Pascal, dan `cacah(n, r)` yang mencacah
langsung seluruh himpunan bagian berukuran `r` dari `n` benda memakai
`mask` (Bab 11). Bandingkan keduanya untuk semua `n ≤ 15` dan
`0 ≤ r ≤ n`. Lalu tambahkan pemeriksaan ketiga: jumlah seluruh C(n, r)
untuk satu `n` harus sama dengan 2ⁿ.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](17-permutasi-dan-kombinasi-solutions.html).
