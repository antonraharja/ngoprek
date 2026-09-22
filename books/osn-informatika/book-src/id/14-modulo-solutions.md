# 14. Modulo dan teorema-teoremanya — Pembahasan PR

Berkas `.cpp` jawabannya ada di `exercises/14/homework/solutions/`.

## Soal 1 — Modulo yang benar

**Soal.** Sisa bagi yang selalu di antara `0` dan `m − 1`, termasuk untuk
`a` negatif.

**Cara berpikir.** `a % m` di C++ bisa negatif. Menambahkan `m` sekali sudah
cukup untuk membuatnya positif, karena `a % m` tidak pernah lebih kecil dari
`−(m − 1)`. Sisa `% m` terakhir mengembalikannya ke rentang bila
penambahannya membuat nilainya mencapai `m`.

**Pembahasan.**

```cpp
cout << ((a % m) + m) % m << "\n";
```

**Kesalahan umum.**

- Menulis `if (a < 0) a = -a;`. Itu mengubah soalnya: `−7 mod 3` bukan
  `7 mod 3`.
- Menambahkan `m` tanpa `% m` terakhir, sehingga `a = 0` memberi jawaban
  `m`, bukan `0`.

## Soal 2 — Faktorial modulo

**Soal.** `n! mod 10⁹ + 7` untuk `n` sampai sejuta.

**Cara berpikir.** 1.000.000! punya lebih dari lima juta digit — mustahil
disimpan. Sifat perkalian modulo menyelamatkannya: ambil sisa di **setiap**
langkah perkalian, bukan di akhir.

**Pembahasan.**

```cpp
long long hasil = 1;
for (int i = 2; i <= n; i++) hasil = hasil * i % MOD;
cout << hasil << "\n";
```

Untuk `n = 10` hasilnya 3.628.800 (masih di bawah MOD, jadi terlihat utuh);
untuk `n = 1.000.000` hasilnya 641.102.369.

**Kesalahan umum.**

- Menyimpan `hasil` sebagai `int`. `hasil * i` langsung meluap.
- Mengambil modulo hanya sekali di akhir. Nilai di tengah sudah rusak jauh
  sebelum itu.
- Memakai `double` untuk menampung faktorial besar. `double` kehilangan
  ketepatan setelah sekitar 15 digit.

## Soal 3 — Pangkat modulo cepat

**Soal.** `aᵇ mod m` dengan `b` sampai 10¹⁸.

**Cara berpikir.** Kunci pemercepatnya: setiap langkah membagi `b` dua,
sambil mengkuadratkan `a`. Kalau bit terendah `b` menyala, `a` sekarang ikut
dikalikan ke hasil.

Baris `a %= m;` di awal penting untuk `a` yang lebih besar dari `m`.

**Pembahasan.**

```cpp
long long pangkat_mod(long long a, long long b, long long m) {
    long long hasil = 1;
    a %= m;
    while (b > 0) {
        if (b % 2 == 1) hasil = hasil * a % m;
        a = a * a % m;
        b /= 2;
    }
    return hasil;
}
```

Periksa: `2 10 1000` memberi 24 (2¹⁰ = 1024), dan `3 0 7` memberi 1 —
pangkat nol selalu 1.

**Kesalahan umum.**

- Memakai perulangan `b` kali. Untuk `b = 10¹⁸` programnya tidak akan pernah
  selesai.
- Menulis `int` untuk `a` atau `hasil`. `a * a` dengan `a` mendekati 10⁹
  membutuhkan `long long`.
- Lupa bahwa untuk `m = 1` jawabannya selalu 0; rumus di atas sudah
  menanganinya karena `hasil * a % 1` selalu 0.

## Soal 4 — Uji habis dibagi 9

**Soal.** Bilangan sampai 100.000 digit, habis dibagi 9 atau tidak.

**Cara berpikir.** Bilangannya tidak muat di tipe apa pun, jadi dibaca
sebagai `string`. Sifat yang dipakai: 10 ≡ 1 (mod 9), sehingga
10ᵏ ≡ 1 untuk semua `k`. Artinya setiap digit menyumbang nilainya sendiri,
dan bilangan itu kongruen dengan **jumlah digitnya** modulo 9.

Karakter digit diubah menjadi angka dengan `s[i] - '0'`.

**Pembahasan.**

```cpp
string s;
cin >> s;

long long jumlah = 0;
for (int i = 0; i < (int)s.size(); i++) jumlah += s[i] - '0';

if (jumlah % 9 == 0) cout << "YA\n";
else cout << "TIDAK\n";
```

**Kesalahan umum.**

- Mencoba `long long n; cin >> n;` untuk bilangan 100.000 digit.
- Menjumlahkan `s[i]` tanpa `- '0'`, sehingga yang dijumlahkan kode
  karakternya (48 sampai 57).
- Memakai aturan ini untuk pembagi selain 3 dan 9. Untuk 11 aturannya
  berbeda (jumlah digit berselang-seling), karena 10 ≡ −1 (mod 11).

## Tantangan — Invers modulo

**Soal.** `(x / y) mod p` dengan `p` prima.

**Cara berpikir.** Pembagian tidak punya sifat modulo. Yang dipakai adalah
**invers**: bilangan `y⁻¹` yang memenuhi `y × y⁻¹ ≡ 1 (mod p)`. Teorema
Fermat kecil memberikannya langsung: `y⁻¹ ≡ yᵖ⁻² (mod p)`.

Setelah invers didapat, pembagian menjadi perkalian:

    (x / y) mod p = x × y^(p−2) mod p

Pemeriksaan di akhir adalah kebiasaan bagus: kalikan kembali hasilnya dengan
`y`; kalau benar, hasilnya kembali menjadi `x mod p`.

**Pembahasan.**

```cpp
long long invers(long long a, long long p) {
    return pangkat_mod(a, p - 2, p);
}

long long hasil = x % p * invers(y, p) % p;
cout << hasil << "\n";
cout << hasil * (y % p) % p << "\n";
```

Untuk `10 3 1000000007`, hasilnya 333.333.339 — dan 333.333.339 × 3 mod
10⁹ + 7 = 10, sesuai.

**Kesalahan umum.**

- Memakai rumus ini untuk `p` yang bukan prima. Teorema Fermat kecil tidak
  berlaku; yang dibutuhkan algoritma Euclid diperluas (Bab 15).
- Mencari invers dari `y` yang habis dibagi `p`. Invers itu tidak ada, dan
  rumusnya memberi jawaban yang tidak berarti.
- Menulis `x / y % p` dengan pembagian bulat biasa. Untuk `x = 10`, `y = 3`
  itu memberi 3 — jawaban yang sama sekali berbeda.
