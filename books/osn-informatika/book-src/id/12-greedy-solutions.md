# 12. Greedy — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/12/homework/solutions/`.

## Soal 1 — Uang kembalian

**Soal.** Lembar paling sedikit untuk membayar `k` dengan pecahan rupiah.

**Cara berpikir.** Greedy langsung: ambil sebanyak mungkin dari pecahan
terbesar, sisanya diteruskan ke pecahan berikutnya. `k / pecahan[i]` memberi
jumlah lembarnya dan `k % pecahan[i]` memberi sisanya — dua operasi yang
sudah dikenal sejak Bab 03.

Greedy benar di sini karena setiap pecahan rupiah habis membagi pecahan di
atasnya atau berkelipatan rapi (1.000 → 2.000 → 5.000 → 10.000 → …). Sifat
itu yang membuat mengambil pecahan besar tidak pernah merugikan.

**Pembahasan.**

```cpp
int pecahan[] = {100000, 50000, 20000, 10000, 5000, 2000, 1000};

long long lembar = 0;
for (int i = 0; i < 7; i++) {
    lembar += k / pecahan[i];
    k %= pecahan[i];
}
cout << lembar << "\n";
```

**Kesalahan umum.**

- Menulis pecahan tidak terurut menurun. Greedy langsung rusak.
- Memakai `int` untuk `k` sampai 10⁹ (masih muat) tetapi lupa bahwa jumlah
  lembarnya bisa besar juga — untuk `k = 10⁹` jawabannya 10.000 lembar,
  masih aman, tetapi biasakan `long long` untuk penampung.

## Soal 2 — Penjadwalan kegiatan

**Soal.** Kegiatan terbanyak yang bisa diikuti.

**Cara berpikir.** Urutkan menurut **waktu selesai**, lalu ambil setiap
kegiatan yang mulainya tidak lebih awal dari selesainya kegiatan terakhir
yang diambil. Alasannya: kegiatan yang selesai paling awal menyisakan waktu
terbanyak untuk sisanya.

Nilai awal `waktu` harus lebih kecil dari semua waktu mulai yang mungkin,
supaya kegiatan pertama pasti terambil.

**Pembahasan.**

```cpp
sort(keg, keg + n, [](Kegiatan a, Kegiatan b) {
    return a.selesai < b.selesai;
});

int banyak = 0, waktu = -1000000000;
for (int i = 0; i < n; i++) {
    if (keg[i].mulai >= waktu) {
        banyak++;
        waktu = keg[i].selesai;
    }
}
```

**Kesalahan umum.**

- Mengurutkan dua array terpisah (`mulai[]` dan `selesai[]`), sehingga
  pasangannya rusak. Pakai `struct`.
- Memakai `>` alih-alih `>=`, sehingga kegiatan yang mulai tepat saat
  kegiatan lain selesai ikut ditolak — padahal soal mengizinkannya.

## Soal 3 — Muatan perahu

**Soal.** Perahu paling sedikit, dua orang per perahu, total berat ≤ `k`.

**Cara berpikir.** Orang terberat pasti harus berangkat dengan suatu perahu.
Pertanyaannya hanya: siapa yang bisa menemaninya? Kalau ada yang bisa, yang
paling menguntungkan adalah yang **paling ringan** — karena kalau yang
paling ringan pun tidak muat, tidak ada yang muat.

Dari situ muncul pola dua penunjuk: `kanan` selalu maju mundur satu langkah
(orang terberat selalu berangkat), dan `kiri` hanya maju kalau ia ikut naik.

**Pembahasan.**

```cpp
sort(b, b + n);

int kiri = 0, kanan = n - 1, perahu = 0;
while (kiri <= kanan) {
    if (b[kiri] + b[kanan] <= k) kiri++;
    kanan--;
    perahu++;
}
```

**Kesalahan umum.**

- Memasangkan dua orang teringan lebih dulu. Untuk `20 30 50 70 90` dengan
  `k = 100`, cara itu memberi 4 perahu, bukan 3.
- Menulis `while (kiri < kanan)`, sehingga orang terakhir yang berangkat
  sendirian tidak pernah terhitung.

## Soal 4 — Greedy yang gagal

**Soal.** Cari `k` yang membuat greedy salah untuk koin `{1, 3, 4}`.

**Cara berpikir.** Fungsi `terbaik` ditulis rekursif: untuk setiap koin yang
muat, coba ambil koin itu dan selesaikan sisanya. Ini brute force, dan cukup
cepat sampai `k = 30`. (Bab 13 memperbaikinya menjadi dynamic programming.)

**Keluarannya.**

    k = 6:  greedy 3, terbaik 2
    k = 10: greedy 4, terbaik 3
    k = 14: greedy 5, terbaik 4
    k = 18: greedy 6, terbaik 5
    ...

Polanya jelas: setiap `k` berbentuk `4m + 2` membuat greedy salah, karena
greedy mengambil koin 4 sampai tersisa 2, lalu terpaksa memakai dua koin 1,
padahal dua koin 3 lebih hemat.

**Pembahasan.**

```cpp
int greedy(int k) {
    int jumlah = 0;
    for (int i = 0; i < 3; i++) { jumlah += k / koin[i]; k %= koin[i]; }
    return jumlah;
}

int terbaik(int k) {
    if (k == 0) return 0;
    int hasil = BESAR;
    for (int i = 0; i < 3; i++) {
        if (k >= koin[i]) {
            int calon = terbaik(k - koin[i]) + 1;
            if (calon < hasil) hasil = calon;
        }
    }
    return hasil;
}
```

**Kesalahan umum.**

- Menyimpulkan "greedy selalu salah untuk soal koin". Yang benar: greedy
  bergantung pada himpunan koinnya.
- Menulis `terbaik` tanpa kasus dasar `k == 0`.

## Tantangan — Ukuran pengurutan yang salah

**Soal.** Tunjukkan kegagalan greedy menurut waktu mulai dan menurut durasi.

**Cara berpikir.** Untuk ukuran pengurutan selain waktu selesai, penelusuran
satu arah tidak cukup — setiap calon harus diperiksa terhadap semua kegiatan
yang sudah diambil. Itu membuat perbandingannya adil: yang diuji adalah
**ukuran pengurutannya**, bukan cara memeriksanya.

Pencari contoh penyangkal membangkitkan kegiatan acak dengan `n` antara 2
dan 5, lalu membandingkan tiap greedy dengan brute force atas semua 2ⁿ
himpunan bagian.

**Contoh penyangkal yang ditemukan.**

*Greedy menurut waktu mulai paling awal* gagal pada lima kegiatan:

    4 7   3 4   1 6   4 6   3 5

Greedy mengambil `1..6` lebih dulu, dan seluruh kegiatan lain bentrok
dengannya — hasilnya 1. Jawaban terbaik 2, misalnya `3..4` bersama `4..7`.

*Greedy menurut durasi terpendek* gagal pada empat kegiatan:

    7 10   9 12   6 10   5 9

Durasi terpendek adalah `7..10`, dan setelah diambil, semua sisanya bentrok
— hasilnya 1. Jawaban terbaik 2: `5..9` bersama `9..12`. Kegiatan pendek
yang terletak persis di tengah bisa menabrak dua kegiatan sekaligus.

Sementara itu, greedy menurut waktu selesai tidak pernah salah pada 20.000
percobaan — sesuai dengan buktinya.

**Kesalahan umum.**

- Menguji dengan `n` besar. Contoh penyangkal yang ditemukan menjadi sulit
  dibaca; data kecil justru lebih berguna.
- Lupa menyalin ulang data sebelum memanggil greedy berikutnya. Setiap
  greedy mengurutkan array, sehingga urutan aslinya hilang dan
  perbandingannya tidak adil.
