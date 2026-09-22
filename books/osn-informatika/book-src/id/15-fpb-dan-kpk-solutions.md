# 15. FPB dan KPK — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/15/homework/solutions/`.

## Soal 1 — FPB dan KPK

**Soal.** Cetak FPB lalu KPK dari dua bilangan sampai 10¹⁸.

**Cara berpikir.** FPB dengan algoritma Euclid, KPK dari sifat
FPB × KPK = a × b. Yang diuji di sini adalah urutan operasinya: `a / g * b`,
bukan `a * b / g`.

**Pembahasan.**

```cpp
long long g = fpb(a, b);
cout << g << "\n";
cout << a / g * b << "\n";
```

**Kesalahan umum.**

- Menulis `a * b / g`. Untuk `a` dan `b` berukuran 4 × 10⁹, perkaliannya
  sudah 1,6 × 10¹⁹ dan meluap sebelum dibagi.
- Memakai faktorisasi prima. Untuk 10¹⁸, memfaktorkan saja sudah terlalu
  lama; Euclid selesai dalam puluhan langkah.

## Soal 2 — Sederhanakan pecahan

**Soal.** Cetak `p/q` dalam bentuk paling sederhana.

**Cara berpikir.** Bagi keduanya dengan FPB-nya. Satu pembagian saja sudah
menghasilkan bentuk paling sederhana — tidak perlu diulang, karena setelah
dibagi FPB, pembilang dan penyebutnya pasti saling prima.

**Pembahasan.**

```cpp
long long g = fpb(p, q);
cout << p / g << "/" << q / g << "\n";
```

**Kesalahan umum.**

- Membagi berulang dengan 2, 3, 5, … sampai tidak bisa lagi. Benar, tetapi
  jauh lebih panjang dan mudah salah.
- Lupa bahwa `fpb(p, q)` tidak pernah nol selama salah satunya positif.

## Soal 3 — FPB sederet bilangan

**Soal.** FPB dari `n` bilangan.

**Cara berpikir.** FPB bersifat beruntun: FPB(a, b, c) = FPB(FPB(a, b), c).
Nilai awal yang paling rapi adalah `0`, karena FPB(0, x) = x — jadi tidak
perlu memperlakukan elemen pertama secara khusus.

Data bisa langsung diproses sambil dibaca; array tidak diperlukan.

**Pembahasan.**

```cpp
long long g = 0;
for (int i = 0; i < n; i++) {
    long long x;
    cin >> x;
    g = fpb(g, x);
}
cout << g << "\n";
```

**Kesalahan umum.**

- Memulai dengan `g = 1`. Hasilnya selalu 1.
- Menyimpan seluruh data ke array padahal tidak perlu — bukan kesalahan
  jawaban, tetapi membuang memori.

## Soal 4 — Lampu berkedip

**Soal.** Detik berikutnya saat semua lampu berkedip bersamaan.

**Cara berpikir.** Jawabannya KPK dari seluruh selang waktu, dihitung
beruntun. Nilai awal `1` tepat di sini, karena KPK(1, x) = x.

Perhatikan bahaya luapan: KPK beruntun membesar dengan cepat. Soal ini
membatasi `n ≤ 15` dan nilai ≤ 1.000 justru supaya jawabannya tetap muat.

**Pembahasan.**

```cpp
long long k = 1;
for (int i = 0; i < n; i++) {
    long long x;
    cin >> x;
    k = kpk(k, x);
}
cout << k << "\n";
```

Periksa `12 18 8`: KPK(1, 12) = 12, KPK(12, 18) = 36, KPK(36, 8) = 72.

**Kesalahan umum.**

- Memulai `k = 0`. KPK(0, x) tidak berarti, dan pembagian dengan FPB
  menghasilkan nol terus.
- Memakai `int` untuk `k`.

## Tantangan — Invers modulo tanpa Fermat

**Soal.** Invers `a` modulo `m` untuk `m` sembarang.

**Cara berpikir.** Teorema Fermat kecil hanya berlaku untuk modulus prima.
Untuk `m` sembarang, pakai Euclid diperluas: ia memberi `x` dan `y` dengan

    a·x + m·y = FPB(a, m)

Kalau FPB-nya 1, maka modulo `m` seluruh suku `m·y` hilang, sehingga
`a·x ≡ 1 (mod m)` — artinya `x` adalah inversnya. Kalau FPB-nya bukan 1,
inversnya memang tidak ada.

`x` yang dikembalikan bisa negatif, jadi rapikan dengan
`((x % m) + m) % m` — persis soal 1 Bab 14.

**Pembahasan.**

```cpp
long long g = fpb_luas(a, m, x, y);

if (g != 1) {
    cout << "TIDAK ADA\n";
    return 0;
}

long long inv = ((x % m) + m) % m;
cout << inv << "\n";
cout << a % m * inv % m << "\n";
```

Periksa `3 10`: inversnya 7, dan 3 × 7 = 21 ≡ 1 (mod 10). Untuk `4 10`
jawabannya `TIDAK ADA`, karena FPB(4, 10) = 2.

**Kesalahan umum.**

- Memakai `pangkat_mod(a, m - 2, m)` untuk `m` bukan prima. Hasilnya angka
  yang kelihatan wajar tetapi salah — dan tidak ada pesan error apa pun.
  Selalu periksa dengan mengalikan kembali.
- Lupa merapikan `x` yang negatif.
