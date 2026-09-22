# 08. Apa itu berpikir komputasional — Pembahasan PR

Soal 1 sampai 3 dikerjakan di kertas. Berkas `.cpp` untuk soal 4 dan
tantangan ada di `exercises/08/homework/solutions/`.

## Soal 1 — Abstraksi

**Soal.** Tulis ulang tiga soal cerita dalam satu kalimat "diberikan ...
cetak ...".

**Cara berpikir.** Buang nama tokoh, benda, dan satuan. Sisakan: apa yang
diberikan (bentuk datanya) dan apa yang diminta (bentuk jawabannya).

**Jawaban.**

a. Diberikan `n` bilangan, cetak jumlah seluruhnya dikurangi nilai
   terbesarnya.

b. Diberikan `n` pasang bilangan `naik[i]` dan `turun[i]`, cetak nilai
   terbesar yang pernah dicapai oleh jumlah berjalan
   `(naik − turun)` setelah setiap pasangan diproses.

c. Diberikan `n`, cetak banyaknya bilangan 1 sampai `n` yang jumlah
   pembaginya ganjil.

Bentuk (c) sengaja masih setengah jalan: "sakelar ditekan sekali untuk
setiap pembagi" adalah hasil abstraksi pertama. Abstraksi kedua — bahwa
jumlah pembagi ganjil hanya terjadi pada bilangan kuadrat — dikerjakan di
tantangan.

**Kesalahan umum.**

- Menyimpan ceritanya ("ayam", "halte") di dalam kalimat baru. Kalau kata
  benda masih ada, abstraksinya belum selesai.
- Menjawab dengan kode. Pada tahap ini jawabannya masih berupa kalimat.

## Soal 2 — Dekomposisi

**Soal.** Pecah soal bus menjadi langkah-langkah.

**Cara berpikir.** Setiap langkah harus cukup kecil untuk ditulis dalam
beberapa baris kode, dan cukup jelas untuk diuji sendiri.

**Jawaban.**

1. Baca `n`.
2. Siapkan dua penampung: `di_dalam` (penumpang sekarang) dan `terbanyak`
   (rekor tertinggi), keduanya bernilai 0.
3. Ulangi `n` kali: baca sepasang `naik` dan `turun`.
4. Di setiap halte: kurangi `di_dalam` dengan `turun`, lalu tambah dengan
   `naik` — urutannya sesuai soal.
5. Bandingkan `di_dalam` dengan `terbanyak`; kalau lebih besar, perbarui
   rekornya.
6. Setelah semua halte, cetak `terbanyak`.

Perhatikan langkah 4 dan 5 adalah dua pola yang sudah dikenal: akumulasi dan
juara bertahan.

**Kesalahan umum.**

- Menyimpan seluruh data ke array lebih dulu. Boleh, tetapi tidak perlu:
  jawabannya bisa dihitung sambil membaca.
- Memeriksa rekor sebelum memperbarui `di_dalam`, sehingga halte terakhir
  tidak pernah terhitung.

## Soal 3 — Pengenalan pola

**Jawaban.**

a. "berapa banyak ... habis dibagi 7" → perulangan + penghitung, dengan
   syarat `% 7 == 0`.

b. "dua bilangan yang hasil kalinya terbesar" → perulangan bersarang untuk
   semua pasangan. Kalau `n` besar, `sort` dulu lalu bandingkan hasil kali
   dua terbesar dengan hasil kali dua terkecil (dua bilangan negatif besar
   bisa menang).

c. "berapa banyak angka 7 pada digit 1 sampai n" → perulangan `1..n` yang di
   dalamnya memproses digit dengan `% 10` dan `/ 10`.

d. "lomba terbanyak tanpa jadwal bertabrakan" → `sort` + greedy. Ini soal
   *penjadwalan kegiatan* yang dibahas di Bab 12.

**Kesalahan umum.**

- Pada (b), langsung menjawab "ambil dua bilangan terbesar". Untuk data yang
  boleh negatif, jawaban itu salah.

## Soal 4 — Penumpang bus

**Soal.** Cetak jumlah penumpang terbanyak yang pernah ada di dalam bus.

**Cara berpikir.** Ikuti hasil dekomposisi soal 2. Tidak ada array yang
dibutuhkan: dua variabel sudah cukup, karena rekor bisa diperbarui sambil
membaca.

**Pembahasan.**

```cpp
int di_dalam = 0, terbanyak = 0;

for (int i = 0; i < n; i++) {
    int naik, turun;
    cin >> naik >> turun;

    di_dalam -= turun;
    di_dalam += naik;
    if (di_dalam > terbanyak) terbanyak = di_dalam;
}

cout << terbanyak << "\n";
```

Periksa dengan contoh: `5 0` → 5, `3 2` → 6, `1 4` → 3. Rekornya 6.

**Kesalahan umum.**

- Menaikkan dulu baru menurunkan, sehingga rekornya terlalu besar.
- Mencetak `di_dalam` di akhir, bukan `terbanyak`.

## Tantangan — Lampu

**Soal.** Cacah lampu yang menyala, lalu cari polanya.

**Cara berpikir.** Versi langsungnya sederhana: untuk setiap `i`, balik
keadaan semua kelipatannya. Jumlah pekerjaannya
`n/1 + n/2 + n/3 + ... ≈ n ln n`, jadi untuk `n = 1.000.000` masih selesai
cepat.

**Pembahasan.**

```cpp
for (int i = 1; i <= n; i++)
    for (int j = i; j <= n; j += i)
        nyala[j] = !nyala[j];

int banyak = 0;
for (int i = 1; i <= n; i++) if (nyala[i]) banyak++;
cout << banyak << "\n";
```

Hasilnya:

| `n`    | jawaban |
|--------|---------|
| 100    | 10      |
| 1000   | 31      |
| 10000  | 100     |

Polanya: jawabannya bagian bulat dari √n.

**Kenapa begitu.** Lampu bernomor `x` ditekan sekali untuk setiap pembagi
`x`. Pembagi selalu berpasangan: kalau `a` membagi `x`, maka `x / a` juga.
Jadi jumlah pembaginya genap — **kecuali** ketika `a = x / a`, yaitu ketika
`x` bilangan kuadrat. Hanya lampu bernomor kuadrat yang ditekan sebanyak
bilangan ganjil dan berakhir menyala. Banyaknya bilangan kuadrat dari 1
sampai `n` adalah ⌊√n⌋.

Setelah pola itu ditemukan, seluruh program menjadi satu baris:

```cpp
cout << (int)sqrt((double)n) << "\n";
```

Inilah bentuk paling murni dari bab ini: pengamatan pola menggantikan
perhitungan. Di OSN, selisih antara jawaban `n log n` dan jawaban O(1)
sering berupa satu kalimat pengamatan seperti ini.

**Kesalahan umum.**

- Memakai `sqrt` tanpa berhati-hati pada bilangan besar. Untuk `n` sangat
  besar, `(int)sqrt(...)` bisa meleset satu; periksa dengan
  `while ((long long)(akar + 1) * (akar + 1) <= n) akar++;`.
- Menyimpulkan pola hanya dari satu nilai `n`. Tiga titik data minimal, dan
  polanya tetap harus dibuktikan dengan alasan.
