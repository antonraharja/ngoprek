# 17. Permutasi dan kombinasi — Pembahasan PR

Soal 1 dikerjakan di kertas. Berkas `.cpp` untuk soal 2 sampai tantangan
ada di <a class="src-link" href="../exercises/17/homework/solutions/" target="_blank" rel="noopener"><code>exercises/17/homework/solutions/</code></a>.

Halaman ini dibuka **sesudah** mencoba sendiri. Untuk soal kertas, tulis
dulu jawabanmu, baru bandingkan — membaca jawaban orang lain terasa jelas
padahal belum tentu bisa diulang sendiri. Bagian **Uji** berisi masukan dan
keluaran yang sudah diperiksa untuk soal berkode.

Menjalankan salah satu jawabannya:

    g++ -std=c++17 -O2 -o jawab exercises/17/homework/solutions/02-pascal.cpp
    ./jawab

## Soal 1 — Hitung di kertas

**a. Susunan huruf `BUKU` → 12.**

Empat huruf dengan `U` muncul dua kali: 4! / 2! = 24 / 2 = 12.

**b. Memilih 3 dari 8 siswa → 336 dan 56.**

Kalau ketiganya punya tugas berbeda, urutan penting:
P(8, 3) = 8 × 7 × 6 = 336. Kalau tugasnya sama, urutan tidak penting:
C(8, 3) = 336 / 3! = 56.

Perhatikan hubungannya: jawaban kedua adalah jawaban pertama dibagi 3!,
karena setiap kelompok yang sama bisa disusun dalam 6 urutan.

**c. Jalur pada papan 3 × 4 → 10.**

Dari pojok kiri atas ke kanan bawah dibutuhkan 2 langkah ke bawah dan 3
langkah ke kanan, seluruhnya 5 langkah. Tinggal memilih 2 posisi di antara 5
untuk langkah bawah: C(5, 2) = 10.

**d. Memilih paling sedikit satu dari 10 siswa → 1.023.**

Seluruh himpunan bagian ada 2¹⁰ = 1.024, termasuk himpunan kosong. Buang
yang kosong: 1.023. Ini pemakaian komplemen dari Bab 16.

## Soal 2 — Segitiga Pascal

**Soal.** Cetak segitiga Pascal baris 0 sampai `n` (≤ 30).

**Cara berpikir.** Setiap baris dibangun dari baris di atasnya dengan
C(n, r) = C(n−1, r−1) + C(n−1, r), dan setiap baris diawali C(n, 0) = 1.
Tidak ada pembagian dan tidak ada faktorial, sehingga tidak ada risiko
pembulatan.

Untuk `n = 30`, nilai terbesarnya C(30, 15) = 155.117.520 — masih muat di
`int`, tetapi pakai `long long` sebagai kebiasaan.

**Pembahasan.**

```cpp
for (int i = 0; i <= n; i++) {
    C[i][0] = 1;
    for (int r = 1; r <= i; r++)
        C[i][r] = C[i - 1][r - 1] + C[i - 1][r];
}
```

**Uji.** Masukan `5` menghasilkan enam baris:

    1
    1 1
    1 2 1
    1 3 3 1
    1 4 6 4 1
    1 5 10 10 5 1

Masukan `0` menghasilkan satu baris berisi `1`. Dua pemeriksaan cepat untuk
tiap baris: angkanya simetris, dan jumlah satu baris sama dengan 2ⁿ —
baris terakhir di atas berjumlah 32 = 2⁵.

**Kesalahan umum.**

- Mengisi `C[i][r]` untuk `r > i`. Nilainya nol dan ikut tercetak.
- Mencetak spasi di akhir baris.
- Memakai rumus faktorial untuk `n = 30`. `30!` tidak muat di `long long`
  walaupun hasil akhirnya muat.

## Soal 3 — Kombinasi modulo

**Soal.** 100.000 pertanyaan C(n, r) mod 10⁹ + 7 dengan `n` sampai sejuta.

**Cara berpikir.** Tabel Pascal berukuran sejuta × sejuta mustahil. Yang
dipakai: tabel faktorial sekali di awal (sejuta sel), lalu setiap pertanyaan
dijawab dengan

    C(n, r) = n! × (r!)⁻¹ × ((n−r)!)⁻¹ mod p

Invers dihitung dengan teorema Fermat kecil, O(log p) per pertanyaan. Total:
10⁶ untuk persiapan + 10⁵ × 30 untuk pertanyaan ≈ 4 juta langkah.

Jangan lupa `ios::sync_with_stdio(false)` untuk masukan sebesar ini.

**Pembahasan.**

```cpp
fakt[0] = 1;
for (int i = 1; i < MAKS; i++) fakt[i] = fakt[i - 1] * i % MOD;

long long kombinasi(int n, int r) {
    if (r < 0 || r > n) return 0;
    long long bawah = fakt[r] * fakt[n - r] % MOD;
    return fakt[n] * pangkat_mod(bawah, MOD - 2, MOD) % MOD;
}
```

Periksa: C(10, 3) = 120, C(30, 15) = 155.117.520 (sama dengan hasil Pascal),
C(1.000.000, 500.000) mod p = 996.692.777.

**Uji.**

| `n` dan `r`         | Keluaran       | Catatan                       |
|---------------------|----------------|-------------------------------|
| `5 0`               | `1`            | memilih nol benda: satu cara  |
| `10 3`              | `120`          | bisa dicek dengan rumus tangan |
| `30 15`             | `155117520`    | masih di bawah MOD, jadi ini nilai sebenarnya |
| `1000000 500000`    | `996692777`    | sudah dilipat modulo          |

Baris ketiga berguna sekali untuk menguji: C(30, 15) = 155.117.520 masih
lebih kecil daripada 10⁹ + 7, jadi kalau jawabanmu berbeda di sini,
kesalahannya pasti pada rumus atau inversnya — bukan pada modulonya.

**Kesalahan umum.**

- Membagi `fakt[n] / bawah` dengan pembagian bulat. Nilai yang tersimpan
  sudah berupa sisa; hasilnya tidak berhubungan dengan jawaban (sering
  malah nol).
- Menyiapkan tabel faktorial di dalam perulangan pertanyaan, sehingga
  dikerjakan 100.000 kali.
- Lupa menangani `r > n`, yang seharusnya bernilai 0.

## Soal 4 — Jalur di papan

**Soal.** Jalur pada papan `b × k` sampai 500.000 × 500.000.

**Cara berpikir.** Setiap jalur adalah barisan langkah: `b − 1` kali ke bawah
dan `k − 1` kali ke kanan, dalam urutan apa pun. Jadi soalnya menjadi
"pilih posisi langkah bawah di antara seluruh langkah":

    C((b−1) + (k−1), b−1)

Ukuran terbesarnya sekitar sejuta, jadi tabel faktorial sejuta sel sudah
cukup.

**Pembahasan.**

```cpp
cout << kombinasi((int)(b - 1 + k - 1), (int)(b - 1)) << "\n";
```

Periksa: `3 4` memberi 10 — sama dengan jawaban kertas soal 1(c).

**Uji.**

| Masukan               | Keluaran       | Catatan                         |
|-----------------------|----------------|---------------------------------|
| `1 1`                 | `1`            | papan satu petak, satu jalur (diam) |
| `2 3`                 | `3`            | bisa didaftar dengan tangan     |
| `3 4`                 | `10`           | sama dengan soal 1c             |
| `500000 500000`       | `738325936`    | batas yang diminta soal         |

Baris terakhir menguji ukuran tabel faktorial: jalur pada papan
500.000 × 500.000 memerlukan C(999.998, 499.999), jadi tabel faktorialnya
harus disiapkan sampai sekitar satu juta — bukan sampai 500.000.

**Kesalahan umum.**

- Memakai DP papan `b × k` (`dp[i][j] = dp[i-1][j] + dp[i][j-1]`). Benar
  untuk papan kecil, tetapi 500.000 × 500.000 sel mustahil disimpan.
- Salah menghitung jumlah langkah: papan `b × k` berisi `b` baris dan `k`
  kolom, sehingga langkahnya `b − 1` dan `k − 1`, bukan `b` dan `k`.

## Tantangan — Periksa rumusmu

**Soal.** Bandingkan segitiga Pascal dengan pencacahan langsung.

**Cara berpikir.** `cacah(n, r)` menelusuri seluruh 2ⁿ himpunan bagian dan
mencacah yang berukuran tepat `r`. Untuk `n = 15` itu 32.768 mask dikali 15
pemeriksaan bit — ringan.

Pemeriksaan ketiga (jumlah satu baris = 2ⁿ) berguna karena sifatnya berbeda:
ia menguji seluruh baris sekaligus, bukan satu nilai.

**Pembahasan.**

```cpp
long long cacah(int n, int r) {
    long long banyak = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int bit = 0;
        for (int i = 0; i < n; i++) if (mask & (1 << i)) bit++;
        if (bit == r) banyak++;
    }
    return banyak;
}
```

Keluarannya: rumus dan cacahan cocok untuk semua `n ≤ 15`, dan jumlah tiap
barisnya sama dengan 2ⁿ.

Kebiasaan ini — menguji rumus kombinatorika dengan pencacahan kecil — adalah
cara paling cepat menemukan salah rumus sebelum jawaban dikirim. Ia sama
dengan penguji pembanding Bab 10, hanya diterapkan pada matematika.

**Uji.** Program jawabannya mencetak kesimpulannya sendiri:

    rumus dan cacahan cocok untuk semua n <= 15
    jumlah tiap baris sama dengan 2^n

Dua pemeriksaan itu saling melengkapi. Yang pertama membandingkan rumus
dengan pencacahan langsung, sehingga menangkap kesalahan rumus. Yang kedua
memeriksa sifat yang harus dipenuhi seluruh baris sekaligus, sehingga
menangkap kesalahan yang kebetulan lolos pada satu nilai `r` tertentu.
Pola dua lapis ini persis penguji pembanding Bab 10, diterapkan pada rumus
alih-alih pada algoritma.

**Kesalahan umum.**

- Menguji dengan `n` besar sehingga pencacahannya sendiri terlalu lambat.
- Menulis `cacah` memakai rumus lagi (misalnya faktorial), sehingga yang
  dibandingkan dua bentuk dari rumus yang sama. Pencacahan harus polos.

## Kalau masih tersendat

- Bingung permutasi atau kombinasi → Bab 17, pertanyaan pembukanya: apakah
  menukar urutan menghasilkan hasil yang berbeda?
- Jawaban `r!` kali terlalu besar → berarti kamu memakai permutasi untuk
  soal kombinasi.
- Kombinasi modulo memberi angka yang salah → Bab 17, peringatan tentang
  pembagian sesudah modulo; pakai invers dari Bab 14.

Dengan bab ini seluruh isi buku sudah dilalui. Langkah berikutnya bukan bab
baru, melainkan soal: kerjakan arsip soal OSN di penilai daring yang kamu
daftari pada Bab 01, dan pakai kembali kebiasaan yang sama — abstraksi,
hitung langkah, uji kasus tepi.
