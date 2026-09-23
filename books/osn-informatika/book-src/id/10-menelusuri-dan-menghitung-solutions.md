# 10. Menelusuri dan menghitung langkah — Pembahasan PR

Soal 1 dan 2 dikerjakan di kertas. Berkas `.cpp` untuk soal 3 sampai
tantangan ada di <a class="src-link" href="../exercises/10/homework/solutions/" target="_blank" rel="noopener"><code>exercises/10/homework/solutions/</code></a>.

Halaman ini dibuka **sesudah** mencoba sendiri. Untuk soal kertas, tulis
dulu jawabanmu, baru bandingkan — membaca jawaban orang lain terasa jelas
padahal belum tentu bisa diulang sendiri. Bagian **Uji** berisi masukan dan
keluaran yang sudah diperiksa untuk soal berkode.

Menjalankan salah satu jawabannya:

    g++ -std=c++17 -O2 -o jawab exercises/10/homework/solutions/03-kasus-tepi.cpp
    ./jawab

## Soal 1 — Tabel penelusuran

**Soal.** Telusuri algoritma tiga baris di dalam perulangan untuk `n = 5`.

**Cara berpikir.** Ada tiga variabel yang berubah, dan urutannya penting:
`c` dihitung dulu dari nilai `a` dan `b` yang **lama**, baru `a` dan `b`
digeser. Karena itu tabelnya perlu kolom `c`.

**Jawaban.**

| `i`   | `c = a + b` | `a` | `b` |
|-------|-------------|-----|-----|
| awal  | —           | 0   | 1   |
| 1     | 1           | 1   | 1   |
| 2     | 2           | 1   | 2   |
| 3     | 3           | 2   | 3   |
| 4     | 5           | 3   | 5   |
| 5     | 8           | 5   | 8   |

Keluarannya `5`. Algoritma ini menghitung suku ke-`n` barisan Fibonacci —
sama dengan `fib_cepat` di Bab 06.

**Kesalahan umum.**

- Memperbarui `a` lebih dulu, lalu memakai `a` yang baru untuk menghitung
  `b`. Hasilnya menjadi deret pangkat dua, bukan Fibonacci.
- Mencetak `b`, bukan `a`. Nilainya selalu satu suku terlalu jauh.

## Soal 2 — Pilih algoritma

**Cara berpikir.** Pakai tabel di bab ini terbalik: dari batasan `n`, cari
jumlah langkah yang masih di bawah kira-kira 10⁸.

**Jawaban.**

a. **`n ≤ 18`** → aman sampai O(2ⁿ) (2¹⁸ ≈ 262.000), bahkan O(n · 2ⁿ).
   Contoh: mencoba semua himpunan bagian dari 18 barang untuk mencari
   kombinasi terbaik (Bab 11).

b. **`n ≤ 2.000`** → aman sampai O(n²) (4 juta). Contoh: memeriksa semua
   pasangan, atau tabel dynamic programming berukuran `n × n` (Bab 13).

c. **`n ≤ 300.000`** → aman sampai O(n log n) (sekitar 5,5 juta). Contoh:
   `sort` lalu satu penelusuran, seperti penyelesaian greedy di Bab 12.
   O(n²) berarti 9 × 10¹⁰ langkah: jauh terlalu lambat.

d. **`n ≤ 10¹²`** → nilainya terlalu besar untuk ditelusuri satu per satu.
   Yang aman O(√n) (10⁶ langkah, misalnya uji prima dengan cara akar) atau
   O(log n) (pangkat modulo cepat, Bab 14).

**Kesalahan umum.**

- Menjawab berdasarkan besarnya angka `n` saja tanpa mengalikan dengan
  jumlah langkah per elemen. `n ≤ 300.000` dengan O(n) **di dalam** setiap
  kasus uji, dan ada 100 kasus uji, berarti 3 × 10⁷ — masih aman, tetapi
  perlu dihitung.

## Soal 3 — Perbaiki kasus tepi

**Soal.** Program rata-rata bilangan positif yang gagal di tiga kasus tepi.

**Cara berpikir.** Jalankan dulu tiga kasus tepi itu sebelum membaca kode:
hasilnya langsung menunjukkan letak masalahnya. `n = 1` memberi jawaban yang
jelas salah, data tanpa bilangan positif memberi `nan` atau `inf`.

**Jawaban.**

1. Perulangan dimulai dari `i = 1`, sehingga `a[0]` tidak pernah diperiksa.
   Untuk `n = 1`, tidak ada data yang diproses sama sekali.
2. Pembagian dengan `banyak` tanpa memeriksa `banyak == 0`. Pembagian nol
   pada `double` menghasilkan `nan` atau `inf`, bukan pesan error.
3. Penampung `jumlah` bertipe `int`. Untuk 100.000 bilangan bernilai 10⁹,
   jumlahnya 10¹⁴ dan meluap.

**Pembahasan.**

```cpp
long long jumlah = 0;
int banyak = 0;

for (int i = 0; i < n; i++) {
    if (a[i] > 0) {
        jumlah += a[i];
        banyak++;
    }
}

double rata = (banyak == 0) ? 0.0 : (double)jumlah / banyak;
cout << fixed << setprecision(2) << rata << "\n";
```

**Uji.**

| Masukan                    | Keluaran | Yang diuji                     |
|----------------------------|----------|--------------------------------|
| `5` / `3 -1 4 -5 8`        | `5.00`   | biasa: (3 + 4 + 8) / 3         |
| `1` / `7`                  | `7.00`   | `n = 1`, dan `a[0]` ikut terbaca |
| `3` / `-1 -2 -3`           | `0.00`   | tidak ada bilangan positif     |

Baris ketiga adalah kesalahan yang paling berbahaya dari ketiganya: tanpa
pemeriksaan `banyak == 0`, programnya membagi dengan nol dan mencetak `nan`
atau `inf` — dan di penilai daring itu dinilai salah, bukan *Runtime Error*,
sehingga penyebabnya lebih sulit dilacak.

**Kesalahan umum.**

- Memperbaiki hanya satu dari tiga. Kasus tepi diperiksa satu per satu,
  bukan sekaligus.
- Memakai `if (banyak > 0)` untuk mencetak, tetapi lupa mencetak apa pun
  ketika `banyak == 0`. Penilai menganggap keluaran kosong sebagai salah.

## Soal 4 — Hitung langkahnya

**Jawaban.**

| Potongan | Notasi      | `n = 100` | `n = 200` | Perbandingan        |
|----------|-------------|-----------|-----------|---------------------|
| A        | O(n)        | 100       | 200       | dua kali lipat      |
| B        | O(n²)       | 10.000    | 40.000    | empat kali lipat    |
| C        | O(log n)    | 7         | 8         | bertambah satu      |
| D        | O(n log n)  | 700       | 1.600     | sedikit di atas dua kali |

Perbandingan inilah cara memeriksa dugaan tanpa menghitung rumus: kalau `n`
digandakan dan jumlah langkahnya ikut dua kali lipat, bentuknya linear;
kalau menjadi empat kali, kuadratik; kalau hanya bertambah satu,
logaritmik.

**Uji.** Jalankan untuk `n = 100` lalu `n = 200`:

    A O(n)       : 100        A O(n)       : 200
    B O(n^2)     : 10000      B O(n^2)     : 40000
    C O(log n)   : 7          C O(log n)   : 8
    D O(n log n) : 700        D O(n log n) : 1600

Bandingkan kolom kiri dan kanan: A menjadi dua kali lipat, B empat kali
lipat, C bertambah satu, dan D sedikit di atas dua kali lipat. Inilah
tabel "kalau `n` digandakan" di Bab 10, tetapi kali ini dihitung oleh
programnya sendiri, bukan diperkirakan.

**Kesalahan umum.**

- Menebak potongan D sebagai O(n²). Perulangan dalamnya mengali dua, bukan
  menambah satu, sehingga hanya berjalan log₂ n kali.
- Memakai `int` untuk pencacah O(n²) dengan `n` besar.

## Tantangan — Penguji pembanding

**Soal.** Temukan bug di fungsi cepat memakai penguji acak.

**Cara berpikir.** Inti cara ini adalah data **kecil**. Kalau `n` dibatasi
sampai 6 dan nilainya −10 sampai 10, contoh kasus yang gagal cukup kecil
untuk ditelusuri dengan tangan. Membuat data acak berukuran 100.000 memang
lebih mirip soal sungguhan, tetapi tidak membantu mencari bug.

`srand(12345)` membuat urutan angka acaknya sama setiap kali dijalankan,
sehingga kasus yang gagal bisa diulang.

**Bug-nya.** Batas perulangan `i < n - 1` di `cepat()` melewatkan elemen
terakhir. Penguji menemukannya pada percobaan pertama dengan data
`4 4 0 -4`: jawaban benar 8, jawaban `cepat()` 4, karena `-4` tidak pernah
diperiksa.

**Pembahasan.**

```cpp
for (int uji = 1; uji <= 1000; uji++) {
    int n = rand() % 6 + 1;
    int a[10];
    for (int i = 0; i < n; i++) a[i] = rand() % 21 - 10;

    if (lambat(a, n) != cepat(a, n)) {
        cout << "berbeda: n = " << n << "\n";
        for (int i = 0; i < n; i++) cout << a[i] << " ";
        cout << "\n";
        break;
    }
}
```

Perbaikannya satu karakter: `i < n - 1` menjadi `i < n`.

**Uji.** Program jawabannya mencetak:

    versi lama gagal pada uji ke-1, n = 4
    4 4 0 -4
    lambat = 8, cepat_bug = 4
    versi perbaikan cocok pada 1000 uji

Perhatikan betapa kecil kasus penyangkalnya: empat angka. Itu memang tujuan
penguji pembanding — bukan sekadar memberi tahu bahwa ada bug, melainkan
memberi kasus terkecil yang bisa ditelusuri dengan tangan.

Telusuri sendiri `4 4 0 -4`. Nilai terbesarnya 4, terkecilnya −4, jadi
selisih terbesarnya 4 − (−4) = **8**. Versi ber-bug berhenti di `i < n - 1`
sehingga hanya melihat `4 4 0`: terbesar 4, terkecil 0, selisih **4**.
Sekali dilihat pada data sekecil ini, letak kesalahannya langsung jelas —
sedangkan pada data berisi seratus ribu angka, yang terlihat hanya dua
bilangan besar yang berbeda tanpa petunjuk apa pun.

**Kesalahan umum.**

- Membandingkan dua fungsi yang **sama-sama** ditulis dengan asumsi yang
  sama. Versi lambat harus ditulis sepolos mungkin — periksa semua
  kemungkinan — supaya kebenarannya tidak diragukan.
- Lupa `break` setelah menemukan perbedaan, sehingga layar penuh keluaran
  dan kasus pertamanya tidak terlihat.

## Kalau masih tersendat

- Tidak tahu di baris mana kesalahannya → Bab 10, bagian *Menelusuri dengan
  tabel* dan keempat aturannya.
- Jawaban benar tetapi *Time Limit Exceeded* → Bab 10, tabel
  *Dari batasan ke pilihan algoritma*.
- Jawaban benar di komputermu tetapi salah di penilai → Bab 10, tabel kasus
  tepi.

Dua keterampilan bab ini dipakai di seluruh sisa buku: menelusuri untuk
memeriksa kebenaran, dan menghitung langkah untuk memeriksa kecepatan.
