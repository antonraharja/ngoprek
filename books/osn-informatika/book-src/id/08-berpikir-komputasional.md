# 08. Apa itu berpikir komputasional

Bagian 1 melatih tangan: sintaks, compile, array. Bagian ini melatih kepala.
**Berpikir komputasional** adalah cara menyusun sebuah persoalan sehingga
komputer bisa menyelesaikannya — dan di OSN, bagian inilah yang menentukan
nilai, bukan kecepatan mengetik.

Ada empat kebiasaan yang membentuknya.

## 1. Dekomposisi: memecah menjadi bagian kecil

Persoalan besar jarang bisa diselesaikan sekaligus. Pecah menjadi
langkah-langkah yang masing-masing bisa diuji sendiri.

Contoh soal: *diberikan `n` bilangan, cetak berapa banyak pasangan berbeda
yang jumlahnya sama dengan `k`.*

Pecahannya:

1. Baca `n`, `k`, dan `n` bilangan. (Sudah bisa sejak Bab 07.)
2. Tentukan apa arti "pasangan berbeda" — apakah `(i, j)` dan `(j, i)`
   dihitung sekali atau dua kali?
3. Periksa semua pasangan dan cacah yang jumlahnya `k`.
4. Cetak hasil cacahan.

Setelah dipecah, tidak satu pun langkah yang sulit. Kesulitan soal biasanya
terletak pada langkah 2 dan 3, bukan pada kodenya.

## 2. Pengenalan pola: mencari yang berulang

Setelah mengerjakan banyak soal, bentuk yang sama muncul berkali-kali:

| Bentuk yang terlihat di soal                  | Pola yang cocok             |
|-----------------------------------------------|------------------------------|
| "berapa banyak yang memenuhi ..."             | perulangan + penghitung      |
| "nilai terbesar/terkecil dari ..."            | pola juara bertahan          |
| "semua pasangan", "semua kombinasi"           | perulangan bersarang         |
| "digit-digit sebuah bilangan"                 | `% 10` dan `/ 10`            |
| "apakah bisa dibagi habis ..."                | `%`                          |
| "urutkan dulu, lalu ambil yang paling untung" | `sort` + greedy (Bab 12)     |

Mengenali pola bukan berarti menghafal kode. Artinya, ketika membaca soal
baru, kamu langsung teringat pada soal lama yang bentuknya sama.

## 3. Abstraksi: membuang yang tidak penting

Soal OSN sering dibungkus cerita: pedagang, kue, kereta api, tanaman. Tugas
pertama adalah membuang ceritanya dan menyisakan intinya.

> Bu Dengklek punya `n` ember berisi ikan. Ember ke-`i` berisi `a[i]` ikan.
> Ia ingin memindahkan seluruh ikan ke satu ember, dan setiap perpindahan
> satu ikan memerlukan satu detik. Berapa detik paling sedikit yang
> dibutuhkan?

Buang ceritanya: *diberikan `n` bilangan, berapa jumlah seluruhnya dikurangi
nilai terbesar?* Setelah diabstraksikan, jawabannya dua baris kode.

::: note
Kebiasaan yang membantu: setelah membaca soal, tuliskan ulang dalam satu
kalimat memakai kata "diberikan ... cetak ...". Kalau kalimat itu tidak bisa
ditulis, berarti soalnya belum benar-benar dipahami, dan menulis kode saat
itu hanya membuang waktu.
:::

## 4. Algoritma: urutan langkah yang pasti

Algoritma adalah urutan langkah yang **jelas**, **berhingga**, dan
**menghasilkan jawaban yang sama** setiap kali dijalankan pada masukan yang
sama. "Cari yang paling bagus" bukan algoritma. "Telusuri seluruh data,
simpan nilai terbesar yang pernah dilihat, cetak nilai itu" adalah algoritma.

Cara menuliskannya dibahas di Bab 09 (flowchart dan pseudocode), dan cara
memeriksanya di Bab 10.

## Membaca soal OSN

Soal lomba hampir selalu punya bagian yang sama. Biasakan membacanya dengan
urutan berikut — bukan dari atas ke bawah:

1. **Format masukan dan keluaran.** Ini menentukan bentuk kodemu.
2. **Batasan.** Ini menentukan algoritma apa yang boleh dipakai. `n ≤ 1000`
   dan `n ≤ 1.000.000` adalah dua soal yang berbeda.
3. **Contoh kasus.** Ini memastikan pemahamanmu benar. Kerjakan dengan tangan
   sebelum menulis kode.
4. **Ceritanya.** Dibaca terakhir, untuk mengisi detail yang belum jelas.

::: warn
Batasan adalah petunjuk yang paling sering diabaikan pemula. Kalau soal
menulis `n ≤ 100.000` dan rencanamu memakai perulangan bersarang (n²), itu
sepuluh miliar langkah — tidak akan selesai. Batasan memberi tahu jenis
penyelesaian yang dicari **sebelum** kamu menulis satu baris pun. Bab 10
membahas cara menghitungnya.
:::

## Contoh lengkap: dari soal ke rencana

> **Kue Bu Dengklek.** Bu Dengklek membuat `n` kue dengan tingkat kemanisan
> `a[1..n]`. Ia ingin memilih dua kue berbeda sehingga selisih kemanisannya
> sekecil mungkin. Cetak selisih terkecil itu.
> Batasan: `2 ≤ n ≤ 200.000`, `1 ≤ a[i] ≤ 10⁹`.

**Abstraksi.** Diberikan `n` bilangan, cetak selisih terkecil antara dua
bilangan yang berbeda posisi.

**Rencana pertama (langsung).** Periksa semua pasangan, catat selisih
terkecil. Jumlah pasangannya sekitar n²/2 — untuk n = 200.000 itu 2 × 10¹⁰
langkah. Terlalu lambat.

**Pengenalan pola.** "Selisih terkecil" mengingatkan pada data yang
berurutan: pada barisan terurut, dua bilangan yang paling mirip pasti
bertetangga. Kalau tidak bertetangga, pasti ada bilangan di antaranya yang
lebih mirip dengan salah satunya.

**Rencana kedua.** Urutkan (`n log n`), lalu telusuri sekali sambil
membandingkan tiap elemen dengan tetangga di depannya (`n`). Total sekitar
3,5 juta langkah untuk n = 200.000. Cukup cepat.

**Dekomposisi.** (1) baca data, (2) `sort`, (3) telusuri pasangan
bertetangga sambil menyimpan selisih terkecil, (4) cetak.

Perhatikan bahwa seluruh pemikiran di atas terjadi **sebelum** menulis kode,
dan kodenya sendiri hanya sepuluh baris.

::: try-this
Buka `exercises/08/02-selisih-terkecil.cpp`. Di dalamnya ada dua fungsi:
cara semua pasangan dan cara urutkan-dulu. Jalankan untuk `n = 2000`
(keduanya cepat), lalu untuk `n = 200000` — dan lihat cara pertama tidak
selesai-selesai.
:::

## Pekerjaan rumah

::: homework
Tiga soal pertama dikerjakan **di kertas**, tanpa komputer. Tulis jawabannya
sebagai kalimat atau langkah-langkah, lalu bandingkan dengan halaman
pembahasan.

### Soal 1 — Abstraksi

Tuliskan ulang tiga soal berikut dalam satu kalimat "diberikan ... cetak
...", tanpa cerita:

a. *Pak Dengklek punya `n` ayam dengan berat berbeda. Ia menjual ayam
   terberat ke pasar. Berapa total berat ayam yang tersisa?*

b. *Sebuah bus punya `n` halte. Di halte ke-`i`, `naik[i]` orang naik dan
   `turun[i]` orang turun. Berapa jumlah penumpang terbanyak yang pernah
   berada di dalam bus?*

c. *Ada `n` lampu berjajar, semuanya mati. Untuk setiap `i` dari 1 sampai
   `n`, semua lampu yang nomornya kelipatan `i` ditekan sakelarnya. Berapa
   lampu yang menyala di akhir?*

### Soal 2 — Dekomposisi

Pecah soal (b) di atas menjadi langkah-langkah yang masing-masing bisa
ditulis sebagai beberapa baris kode. Tulis langkahnya sebagai daftar
bernomor.

### Soal 3 — Pengenalan pola

Untuk setiap potongan kalimat soal berikut, sebutkan pola dari tabel di bab
ini yang paling mungkin dipakai:

a. "berapa banyak bilangan pada barisan yang habis dibagi 7"
b. "cetak dua bilangan yang hasil kalinya terbesar"
c. "berapa banyak angka 7 pada seluruh digit bilangan dari 1 sampai n"
d. "berapa lomba terbanyak yang bisa diikuti kalau jadwalnya tidak boleh
   bertabrakan"

### Soal 4 — Terjemahkan ke kode

Buka `exercises/08/homework/04-penumpang.cpp`. Selesaikan soal (b):
baca `n`, lalu `n` pasang bilangan `naik[i]` dan `turun[i]`, cetak jumlah
penumpang terbanyak yang pernah ada di dalam bus. Anggap di setiap halte
penumpang turun dulu, baru naik.

### Tantangan — Lampu

Buka `exercises/08/homework/05-lampu.cpp`. Selesaikan soal (c) untuk
`n ≤ 1.000.000` dengan cara langsung: sebuah array `bool`, perulangan
bersarang menekan tiap kelipatan, lalu cacah yang menyala. Jalankan untuk
`n = 100`, `n = 1000`, dan `n = 10000`, tuliskan hasilnya sebagai komentar,
lalu perhatikan barisan angka yang muncul. Apa polanya? (Jawabannya membuat
program ini bisa diganti satu baris.)
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](08-berpikir-komputasional-solutions.html).
