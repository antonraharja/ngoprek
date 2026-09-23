# 09. Flowchart dan pseudocode — Pembahasan PR

Soal 1 dan 2 dikerjakan di kertas. Berkas `.cpp` untuk soal 3 sampai
tantangan ada di <a class="src-link" href="../exercises/09/homework/solutions/" target="_blank" rel="noopener"><code>exercises/09/homework/solutions/</code></a>.

Halaman ini dibuka **sesudah** mencoba sendiri. Untuk soal kertas, tulis
dulu jawabanmu, baru bandingkan — membaca jawaban orang lain terasa jelas
padahal belum tentu bisa diulang sendiri. Bagian **Uji** berisi masukan dan
keluaran yang sudah diperiksa untuk soal berkode.

Menjalankan salah satu jawabannya:

    g++ -std=c++17 -O2 -o jawab exercises/09/homework/solutions/03-dari-flowchart.cpp
    ./jawab

## Soal 1 — Gambar flowchart

**Soal.** Baca `n`, baca `n` bilangan, cetak berapa banyak yang negatif.

**Cara berpikir.** Dua hal yang harus ada sebelum perulangan: pencacah
posisi (`i`) dan penampung jawaban (`negatif`). Belah ketupat pertama
mengurus "masih ada data?", belah ketupat kedua mengurus "data ini
negatif?". Cabang `tidak` dari belah ketupat kedua tetap harus digambar —
ia langsung menuju langkah penambahan `i`.

**Jawaban.**

```flowchart
N a oval 0 1 Mulai
N b action 1 1 baca n
N c action 2 1 i = 1, negatif = 0
N d decision 3 1 i <= n?
N e action 4 1 baca x
N f decision 5 1 x < 0?
N g action 6 0 negatif = negatif + 1
N h action 7 1 i = i + 1
N i action 4 2 cetak negatif
N j oval 5 2 Selesai
E a b
E b c
E c d
E d e label=ya
E d i label=tidak
E e f
E f g label=ya
E f h label=tidak
E g h
E h d route=back
E i j
```

**Kesalahan umum.**

- Belah ketupat `x < 0?` hanya diberi satu panah keluar.
- Panah balik menuju `baca x`, bukan ke belah ketupat `i <= n?`. Akibatnya
  pemeriksaan batas dilewati dan perulangannya tidak pernah berhenti.
- Lupa menaikkan `i`.

## Soal 2 — Tulis pseudocode

**Soal.** Cetak semua pembagi `n`, lalu jumlahnya.

**Cara berpikir.** Satu perulangan dari 1 sampai `n`, satu pemeriksaan
`n habis dibagi i`, dan satu penampung. Dua pekerjaan (mencetak dan
menjumlahkan) terjadi di dalam pemeriksaan yang sama, jadi cukup satu
perulangan.

**Jawaban.**

```text
BACA n
jumlah <- 0
UNTUK i DARI 1 SAMPAI n
    JIKA n habis dibagi i
        CETAK i
        jumlah <- jumlah + i
CETAK jumlah
```

**Kesalahan umum.**

- Menulis dua perulangan terpisah — satu untuk mencetak, satu untuk
  menjumlahkan. Jawabannya benar, tetapi pekerjaannya dua kali lipat.
- Memulai perulangan dari 2, sehingga pembagi 1 hilang.

## Soal 3 — Baca flowchart, tulis kodenya

**Soal.** Terjemahkan flowchart menjadi kode.

**Cara berpikir.** Kenali dulu apa yang dikerjakan flowchart itu sebelum
menerjemahkan: `hasil` dimulai dari 1 dan dikalikan `i` untuk setiap `i`
dari 1 sampai `n`. Itu faktorial.

Bentuk `< i <= n? >` dengan panah balik adalah `while`; boleh juga ditulis
sebagai `for`, dan keduanya diterima.

**Pembahasan.**

```cpp
long long hasil = 1;
int i = 1;
while (i <= n) {
    hasil = hasil * i;
    i = i + 1;
}
cout << hasil << "\n";
```

**Uji.**

| Masukan | Keluaran | Catatan                   |
|---------|----------|---------------------------|
| `5`     | `120`    | 5! = 120                  |
| `1`     | `1`      | 1! = 1                    |
| `0`     | `1`      | 0! = 1, perulangan tidak berjalan sama sekali |

Baris terakhir adalah kasus tepi yang langsung terlihat pada flowchart:
belah ketupat `i <= n` bernilai salah sejak pemeriksaan pertama, sehingga
isi perulangannya dilewati dan `hasil` tetap bernilai awalnya, yaitu 1.

**Kesalahan umum.**

- Memulai `hasil` dari 0. Semua perkalian berikutnya menjadi nol.
- Memakai `int` untuk `hasil`. Sudah meluap di `13!`.

## Soal 4 — Baca pseudocode, ramalkan keluarannya

**Jawaban.**

**A → `3 5`.** Tiga baris itu menukar isi dua variabel tanpa variabel bantu.
Telusuri: `x = 8`, lalu `y = 8 − 3 = 5`, lalu `x = 8 − 5 = 3`.

**B → `15`.** Perulangan dalam berjalan sebanyak `i` kali untuk setiap `i`,
jadi totalnya 1 + 2 + 3 + 4 + 5. Bentuk ini muncul lagi di Bab 10 saat
menghitung jumlah langkah perulangan bersarang.

**C → `111`.** Ini barisan Collatz: bilangan genap dibagi dua, bilangan
ganjil dikali tiga tambah satu. Dari 27 dibutuhkan 111 langkah untuk sampai
di 1 — jauh lebih panjang daripada dugaan kebanyakan orang, dan itulah
gunanya menjalankan program untuk memeriksa tebakan.

**Uji.** Program jawabannya mencetak ketiga hasilnya sekaligus:

    3 5
    15
    111

Potongan C adalah yang paling mudah salah ditebak: barisan Collatz untuk 27
memerlukan 111 langkah, dan nilainya sempat naik sampai di atas 9.000
sebelum akhirnya turun ke 1. Menebaknya tanpa menjalankan hampir mustahil —
dan itu pelajarannya: untuk pseudocode dengan perulangan bersyarat, tabel
penelusuran (Bab 10) lebih bisa diandalkan daripada firasat.

**Kesalahan umum.**

- Pada A, menjawab `5 3` karena mengira penukarannya gagal.
- Pada C, mencoba menelusuri 111 langkah dengan tangan. Cukup telusuri lima
  langkah pertama untuk memastikan kodenya benar, lalu biarkan program
  menyelesaikan sisanya.

## Tantangan — Perbaiki flowchart yang salah

**Jawaban.**

1. Cabang dari `< d * d <= x? >` menuju `[ cetak x jika prima ]` adalah
   cabang **tidak** dan harus diberi label. Belah ketupat tanpa label
   membuat pembaca menebak arah, dan di lembar jawaban OSN dianggap salah.
2. Langkah `[ d = d + 1 ]` hilang. Tanpa itu, `d` tidak pernah berubah dan
   perulangan dalam berputar selamanya.
3. Panah balik dari `[ cetak x jika prima ]` harus menuju `[ x = x + 1 ]`
   lalu ke `< x <= n? >`. Pada gambar aslinya ia kembali ke
   `[ d = 2, prima = benar ]`, yang mengulang pemeriksaan bilangan yang sama
   tanpa henti.

Setelah diperbaiki, bentuk benarnya:

```flowchart
N a oval 0 1 Mulai
N b action 1 1 baca n
N c action 2 1 x = 2
N d decision 3 1 x <= n?
N e action 4 1 d = 2, prima = benar
N f decision 5 1 d * d <= x?
N g decision 6 1 x habis dibagi d?
N h action 7 0 prima = salah
N i action 8 1 d = d + 1
N j action 6 2 cetak x jika prima
N k action 7 2 x = x + 1
N l oval 4 2 Selesai
E a b
E b c
E c d
E d e label=ya
E d l label=tidak
E e f
E f g label=ya
E f j label=tidak
E g h label=ya
E g i label=tidak
E h i
E i f route=back
E j k
E k d route=back
```

**Pembahasan (kode).**

```cpp
for (int x = 2; x <= n; x++) {
    bool prima = true;
    for (int d = 2; d * d <= x; d++) {
        if (x % d == 0) prima = false;
    }
    if (prima) cout << x << " ";
}
cout << "\n";
```

**Uji.**

| Masukan | Keluaran                       |
|---------|--------------------------------|
| `2`     | `2`                            |
| `20`    | `2 3 5 7 11 13 17 19`          |

Kalau flowchart-nya diperbaiki dengan benar, keluarannya persis daftar itu.
Dua gejala kalau salah satu perbaikan terlewat: program menggantung (langkah
`d = d + 1` masih hilang) atau mencetak bilangan bukan prima seperti `4`
dan `9` (panah baliknya masih menuju kotak yang keliru).

**Kesalahan umum.**

- Menaruh `bool prima = true;` di luar perulangan luar. Sekali satu bilangan
  tersusun ditemukan, semua bilangan sesudahnya ikut dianggap bukan prima.
- Memakai `d < x` sebagai batas perulangan dalam. Jawabannya benar, tetapi
  jauh lebih lambat — persis persoalan yang dibahas di Bab 05.

## Kalau masih tersendat

- Perulangan pada gambar tidak pernah berhenti → Bab 09, tabel susunan
  tetap sebuah perulangan.
- Pseudocode terbaca ambigu → Bab 09, bagian tentang indentasi dan contoh
  dua pseudocode yang hanya berbeda satu tingkat.
- Terjemahan ke C++ meleset satu langkah → Bab 09, bagian
  *Dari pseudocode ke C++* dan dua cara menangani pergeseran indeks.

Sebelum lanjut ke Bab 10, pastikan kamu bisa membaca pseudocode orang lain
dan meramalkan keluarannya tanpa menjalankannya.
