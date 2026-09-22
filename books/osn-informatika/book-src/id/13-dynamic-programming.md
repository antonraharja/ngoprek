# 13. Dynamic programming

**Dynamic programming** (DP) adalah cara menyelesaikan soal dengan memecahnya
menjadi submasalah yang lebih kecil, menghitung setiap submasalah **tepat
sekali**, dan menyimpan jawabannya untuk dipakai lagi.

Dua syarat sebuah soal bisa diselesaikan dengan DP:

1. **Submasalah tumpang tindih.** Submasalah yang sama muncul berkali-kali —
   seperti `fib(43)` yang dihitung ratusan juta kali di Bab 06.
2. **Substruktur optimal.** Jawaban terbaik untuk soal besar tersusun dari
   jawaban terbaik submasalahnya.

## Dua gaya penulisan

**Top-down (memoization).** Tulis rekursi biasa, lalu tambahkan ingatan.
Sudah kamu kerjakan di tantangan Bab 06.

```cpp
long long ingat[100];

long long fib(int n) {
    if (n <= 1) return n;
    if (ingat[n] != -1) return ingat[n];
    return ingat[n] = fib(n - 1) + fib(n - 2);
}
```

**Bottom-up (tabulasi).** Isi tabel dari submasalah terkecil ke terbesar,
tanpa rekursi.

```cpp
long long dp[100];

dp[0] = 0;
dp[1] = 1;
for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
```

Keduanya menghitung hal yang sama. Top-down lebih mudah ditulis dari rekursi
yang sudah ada; bottom-up lebih cepat dan tidak berisiko kehabisan memori
tumpukan. Buku ini memakai bottom-up untuk contoh-contoh berikutnya.

## Lima langkah menyusun DP

Setiap kali menghadapi soal DP, jawab lima pertanyaan ini **di kertas**
sebelum menulis kode:

1. **Apa keadaannya (*state*)?** Apa arti `dp[i]`? Tulis sebagai kalimat
   lengkap.
2. **Apa kasus dasarnya?** Keadaan terkecil yang jawabannya sudah diketahui.
3. **Apa transisinya?** Bagaimana `dp[i]` dihitung dari keadaan yang lebih
   kecil.
4. **Urutan pengisiannya bagaimana?** Setiap keadaan yang dipakai harus
   sudah terisi lebih dulu.
5. **Jawabannya ada di keadaan mana?**

Langkah 1 adalah yang tersulit, dan sisanya biasanya mengikuti.

## Contoh 1: naik tangga

> Ada tangga dengan `n` anak tangga. Sekali melangkah bisa naik 1 atau 2
> anak tangga. Ada berapa cara berbeda mencapai anak tangga ke-`n`?

1. **Keadaan.** `dp[i]` = banyaknya cara mencapai anak tangga ke-`i`.
2. **Kasus dasar.** `dp[0] = 1` (satu cara: diam di bawah), `dp[1] = 1`.
3. **Transisi.** Untuk sampai di `i`, langkah terakhirnya dari `i − 1` atau
   dari `i − 2`. Jadi `dp[i] = dp[i-1] + dp[i-2]`.
4. **Urutan.** Dari kecil ke besar.
5. **Jawaban.** `dp[n]`.

```cpp
dp[0] = 1;
dp[1] = 1;
for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];
cout << dp[n] << "\n";
```

Hasilnya barisan Fibonacci lagi — pertanda bahwa banyak soal yang kelihatan
berbeda sebenarnya berkeadaan sama.

::: try-this
Buka `exercises/13/01-tangga.cpp` dan ubah agar langkahnya boleh 1, 2,
atau 3 anak tangga. Hanya baris transisinya yang berubah.
:::

## Contoh 2: koin paling sedikit

Ini soal yang membuat greedy gagal di Bab 12.

> Diberikan pecahan koin `c[1..m]` dan nilai `k`. Berapa koin paling sedikit
> untuk mencapai tepat `k`? Cetak `-1` kalau tidak mungkin.

1. **Keadaan.** `dp[v]` = koin paling sedikit untuk membentuk nilai `v`.
2. **Kasus dasar.** `dp[0] = 0`.
3. **Transisi.** `dp[v] = 1 + min(dp[v - c[i]])` untuk setiap koin `c[i]`
   yang tidak melebihi `v`.
4. **Urutan.** `v` dari 1 sampai `k`.
5. **Jawaban.** `dp[k]`, atau `-1` kalau nilainya masih tak terhingga.

```cpp
const int BESAR = 1000000000;

dp[0] = 0;
for (int v = 1; v <= k; v++) {
    dp[v] = BESAR;
    for (int i = 0; i < m; i++) {
        if (v >= c[i] && dp[v - c[i]] + 1 < dp[v])
            dp[v] = dp[v - c[i]] + 1;
    }
}
cout << (dp[k] >= BESAR ? -1 : dp[k]) << "\n";
```

Jumlah langkahnya `k × m`: satu keadaan untuk tiap nilai, dan tiap keadaan
memeriksa `m` koin. Untuk `k = 10⁶` dan `m = 10` itu 10 juta — cepat.

Bandingkan dengan greedy `{1, 3, 4}` dan `k = 6`: DP menjawab 2, greedy
menjawab 3. DP memeriksa semua kemungkinan tanpa mengulang pekerjaan.

## Contoh 3: knapsack 0/1

> Ada `n` barang; barang ke-`i` beratnya `w[i]` dan nilainya `v[i]`. Tas
> hanya kuat menahan berat `W`. Setiap barang boleh diambil paling banyak
> sekali. Berapa nilai terbesar yang bisa dibawa?

1. **Keadaan.** `dp[i][b]` = nilai terbesar memakai `i` barang pertama
   dengan batas berat `b`.
2. **Kasus dasar.** `dp[0][b] = 0` untuk semua `b`.
3. **Transisi.** Dua pilihan untuk barang ke-`i`:
   - tidak diambil: `dp[i-1][b]`
   - diambil (kalau `b >= w[i]`): `dp[i-1][b - w[i]] + v[i]`

   Ambil yang lebih besar.
4. **Urutan.** `i` dari 1 sampai `n`, `b` dari 0 sampai `W`.
5. **Jawaban.** `dp[n][W]`.

```cpp
for (int i = 1; i <= n; i++) {
    for (int b = 0; b <= W; b++) {
        dp[i][b] = dp[i - 1][b];                       // tidak diambil
        if (b >= w[i] && dp[i - 1][b - w[i]] + v[i] > dp[i][b])
            dp[i][b] = dp[i - 1][b - w[i]] + v[i];     // diambil
    }
}
```

Jumlah langkahnya `n × W`. Untuk `n = 100` dan `W = 10.000` itu sejuta.

::: note
Knapsack adalah contoh terbaik kenapa greedy tidak cukup. Mengambil barang
dengan nilai per berat tertinggi terdengar masuk akal, tetapi bisa salah:
dua barang "kurang efisien" sering mengisi tas lebih baik daripada satu
barang "efisien" yang besar. DP mencoba kedua kemungkinan itu untuk setiap
barang.
:::

::: try-this
Buka `exercises/13/03-knapsack.cpp`. Di dalamnya ada versi greedy
(nilai per berat) dan versi DP. Jalankan contoh datanya dan lihat greedy
memberi jawaban lebih kecil.
:::

## Menghitung jumlah langkah DP

Rumusnya selalu:

> jumlah langkah = **banyaknya keadaan** × **biaya satu transisi**

| Soal              | Keadaan       | Transisi | Total     |
|-------------------|---------------|----------|-----------|
| naik tangga       | n             | O(1)     | O(n)      |
| koin paling sedikit | k           | O(m)     | O(k · m)  |
| knapsack 0/1      | n × W         | O(1)     | O(n · W)  |

Gunakan rumus itu bersama tabel batasan Bab 10: kalau banyaknya keadaan saja
sudah 10¹⁰, keadaannya perlu dirancang ulang.

## Kesalahan yang paling sering

- **Keadaan tidak didefinisikan sebagai kalimat.** Kalau `dp[i]` tidak bisa
  dijelaskan dengan satu kalimat, transisinya pasti akan kacau.
- **Kasus dasar salah.** `dp[0] = 0` dan `dp[0] = 1` adalah dua soal
  berbeda: yang satu menghitung jumlah, yang lain mencacah cara.
- **Urutan pengisian salah**, sehingga keadaan yang dipakai belum terisi.
- **Array kurang besar**, sehingga jawaban untuk `k` terakhir tertimpa.

## Pekerjaan rumah

::: homework
### Soal 1 — Naik tangga bertiga

Buka `exercises/13/homework/01-tangga.cpp`. Baca `n` (≤ 1.000.000). Cetak
banyaknya cara mencapai anak tangga ke-`n` bila sekali melangkah boleh naik
1, 2, atau 3 anak tangga. Jawabannya besar, jadi cetak sisa baginya
terhadap 1.000.000.007 (cara kerjanya dibahas di Bab 14; untuk sekarang
cukup ambil `% 1000000007` setiap kali menjumlahkan).

### Soal 2 — Koin paling sedikit

Buka `exercises/13/homework/02-koin.cpp`. Baca `m` dan `k`, lalu `m`
pecahan koin. Cetak jumlah koin paling sedikit untuk mencapai tepat `k`,
atau `-1` kalau tidak mungkin. Uji dengan koin `1 3 4` dan `k = 6`;
jawabannya harus 2.

### Soal 3 — Banyaknya cara

Buka `exercises/13/homework/03-cara-koin.cpp`. Dengan masukan yang sama
seperti soal 2, cetak **banyaknya cara** membentuk nilai `k`, dengan
urutan pengambilan tidak dianggap berbeda (`3 + 1` sama dengan `1 + 3`).
Petunjuk: perulangan luar menelusuri koin, perulangan dalam menelusuri
nilai. Kalau urutannya dibalik, yang terhitung adalah urutan yang berbeda.

### Soal 4 — Knapsack 0/1

Buka `exercises/13/homework/04-knapsack.cpp`. Baca `n` dan `W`, lalu `n`
pasang berat dan nilai. Cetak nilai terbesar yang bisa dibawa.

### Tantangan — Barisan naik terpanjang

Buka `exercises/13/homework/05-lis.cpp`. Baca `n` (≤ 5.000) lalu `n`
bilangan. Cetak panjang barisan naik terpanjang — yaitu banyaknya elemen
terbanyak yang bisa dipilih sambil mempertahankan urutan aslinya dan
nilainya selalu bertambah. Contoh: `3 1 4 1 5 9 2 6` menghasilkan 4
(misalnya `1 4 5 9`). Keadaannya: `dp[i]` = panjang barisan naik terpanjang
yang **berakhir** di elemen ke-`i`.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](13-dynamic-programming-solutions.html).
