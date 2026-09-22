# 09. Flowchart dan pseudocode — Pembahasan PR

Soal 1 dan 2 dikerjakan di kertas. Berkas `.cpp` untuk soal 3 sampai
tantangan ada di `exercises/09/homework/solutions/`.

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

**Kesalahan umum.**

- Menaruh `bool prima = true;` di luar perulangan luar. Sekali satu bilangan
  tersusun ditemukan, semua bilangan sesudahnya ikut dianggap bukan prima.
- Memakai `d < x` sebagai batas perulangan dalam. Jawabannya benar, tetapi
  jauh lebih lambat — persis persoalan yang dibahas di Bab 05.
