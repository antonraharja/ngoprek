# 14. Modulo dan teorema-teoremanya

Operasi `%` sudah dipakai sejak Bab 03 untuk memeriksa ganjil-genap. Bab ini
membahasnya sebagai alat matematika: sifat-sifatnya, cara memakainya pada
bilangan raksasa, dan dua teorema yang sering muncul di soal OSN.

## Sisa bagi

`a % m` adalah sisa ketika `a` dibagi `m`. Untuk `a` dan `m` positif,
hasilnya selalu di antara `0` dan `m − 1`.

```cpp
cout << 17 % 5 << "\n";     // 2
cout << 20 % 5 << "\n";     // 0
cout << 3 % 5 << "\n";      // 3
```

Dua bilangan disebut **kongruen modulo m** kalau sisanya sama:

> 17 ≡ 2 (mod 5), karena keduanya bersisa 2.

Cara membacanya: modulo membagi semua bilangan bulat menjadi `m` kelompok.
Dalam modulo 5, bilangan 2, 7, 12, 17, dan 22 berada di kelompok yang sama.

::: warn
Untuk bilangan negatif, C++ memberi hasil yang **mengikuti tanda bilangan
yang dibagi**: `-7 % 3` bernilai `-1`, bukan `2`. Dalam soal matematika,
yang dimaksud biasanya `2`. Perbaikannya satu baris:

```cpp
int mod_benar(int a, int m) {
    return ((a % m) + m) % m;
}
```
:::

## Sifat-sifat modulo

Inilah alasan modulo begitu berguna: ia "tembus" terhadap penjumlahan,
pengurangan, dan perkalian.

| Sifat                                             | Bentuk                          |
|---------------------------------------------------|---------------------------------|
| penjumlahan                                       | (a + b) mod m = ((a mod m) + (b mod m)) mod m |
| pengurangan                                       | (a − b) mod m = ((a mod m) − (b mod m) + m) mod m |
| perkalian                                         | (a × b) mod m = ((a mod m) × (b mod m)) mod m |
| pemangkatan                                       | aᵇ mod m = ((a mod m)ᵇ) mod m   |

Artinya: kamu boleh mengambil sisa **kapan saja di tengah perhitungan**,
tanpa mengubah jawaban akhir. Inilah yang membuat program bisa menjawab soal
seperti "berapa 2¹⁰⁰⁰ mod 1.000.000.007" tanpa pernah menyimpan bilangan
seribu digit.

::: warn
Pembagian **tidak** punya sifat seperti itu. `(a / b) mod m` bukan
`((a mod m) / (b mod m)) mod m`. Pembagian dalam dunia modulo dikerjakan
dengan *invers modulo*, dibahas di bagian akhir bab ini.
:::

## Kenapa 1.000.000.007

Soal sering meminta jawaban "modulo 10⁹ + 7". Alasannya:

- Jawaban sebenarnya terlalu besar untuk disimpan (bisa ribuan digit).
- 10⁹ + 7 adalah **bilangan prima**, yang membuat pembagian modulo bisa
  dikerjakan dengan teorema Fermat.
- Hasil kali dua bilangan di bawah 10⁹ + 7 masih muat di `long long`
  (sekitar 10¹⁸ < 9,2 × 10¹⁸).

Pola penulisannya:

```cpp
const long long MOD = 1000000007;

long long hasil = 1;
for (int i = 1; i <= n; i++) {
    hasil = hasil * i % MOD;        // ambil sisa setiap kali
}
```

::: warn
`hasil * i` harus bertipe `long long`. Kalau `hasil` bertipe `int`,
perkaliannya dihitung sebagai `int` dan meluap sebelum sempat di-modulo —
jawaban salah tanpa pesan apa pun.
:::

::: try-this
Buka `exercises/14/01-sifat-modulo.cpp`. Program itu menghitung
`123456789 × 987654321 mod 1000000007` dengan dua cara: langsung dan dengan
mengambil sisa lebih dulu. Ubah tipe `long long` menjadi `int` pada salah
satunya dan lihat jawabannya rusak.
:::

## Pangkat modulo cepat

Menghitung aᵇ mod m dengan perulangan `b` kali memerlukan O(b) langkah —
mustahil untuk `b = 10¹⁸`. Caranya dipercepat dengan membelah pangkat:

- kalau `b` genap: aᵇ = (aᵇ⁄²)²
- kalau `b` ganjil: aᵇ = a × aᵇ⁻¹

Setiap langkah membagi `b` dua, jadi jumlah langkahnya O(log b). Untuk
`b = 10¹⁸` itu sekitar 60 langkah.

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

Telusuri `pangkat_mod(3, 5, 1000)`:

| `b` | `b` ganjil? | `hasil`        | `a`         |
|-----|-------------|----------------|-------------|
| 5   | ya          | 1 × 3 = 3      | 9           |
| 2   | tidak       | 3              | 81          |
| 1   | ya          | 3 × 81 = 243   | 6561 mod 1000 = 561 |
| 0   | —           | 243            | —           |

Benar: 3⁵ = 243.

## Teorema Fermat kecil

> Kalau `p` bilangan prima dan `a` tidak habis dibagi `p`, maka
> **aᵖ⁻¹ ≡ 1 (mod p)**.

Contoh: p = 7, a = 3 → 3⁶ = 729 = 104 × 7 + 1, jadi 729 ≡ 1 (mod 7).

Gunanya di OSN ada dua.

**1. Memendekkan pangkat raksasa.** Karena aᵖ⁻¹ ≡ 1, pangkat bisa diambil
modulo `p − 1`:

> a^b mod p = a^(b mod (p−1)) mod p, asalkan `a` tidak habis dibagi `p`.

**2. Pembagian modulo.** Kalikan kedua sisi dengan a⁻¹:

> a⁻¹ ≡ aᵖ⁻² (mod p)

Jadi membagi dengan `a` dalam dunia modulo `p` sama dengan mengalikan dengan
`pangkat_mod(a, p - 2, p)`.

```cpp
long long invers(long long a, long long p) {
    return pangkat_mod(a, p - 2, p);        // hanya kalau p prima
}

// (x / y) mod p
long long bagi_mod(long long x, long long y, long long p) {
    return x % p * invers(y, p) % p;
}
```

Ini yang membuat rumus kombinasi (Bab 17) bisa dihitung modulo 10⁹ + 7,
walaupun rumusnya berisi pembagian faktorial.

::: try-this
Buka `exercises/14/03-fermat.cpp`. Program itu memeriksa aᵖ⁻¹ mod p untuk
banyak nilai `a` dengan `p = 7` dan `p = 1.000.000.007`, lalu memakai invers
untuk membagi. Jalankan, lalu ganti `p` menjadi bilangan bukan prima
(misalnya 12) dan lihat teoremanya gagal.
:::

## Pola soal yang memakai modulo

**Digit terakhir.** Digit satuan suatu bilangan adalah nilainya mod 10.
Digit terakhir 7¹⁰⁰ adalah `pangkat_mod(7, 100, 10)`.

**Siklus dan jam.** Hari ke-`n` dari hari Senin adalah `n % 7`. Jarum jam
setelah `n` jam adalah `(sekarang + n) % 12`.

**Uji habis dibagi.** Sebuah bilangan habis dibagi 3 (atau 9) kalau jumlah
digitnya habis dibagi 3 (atau 9). Alasannya: 10 ≡ 1 (mod 9), jadi setiap
digit menyumbang nilainya sendiri.

**Menghindari luapan.** Soal yang jawabannya besar hampir selalu meminta
hasilnya modulo suatu bilangan, justru supaya bisa dihitung.

## Pekerjaan rumah

::: homework
### Soal 1 — Modulo yang benar

Buka `exercises/14/homework/01-mod-benar.cpp`. Baca `a` dan `m`
(`a` bisa negatif, `m` positif), cetak sisa bagi yang selalu berada di
antara `0` dan `m − 1`.

### Soal 2 — Faktorial modulo

Buka `exercises/14/homework/02-faktorial-mod.cpp`. Baca `n` (≤ 1.000.000),
cetak `n! mod 1.000.000.007`.

### Soal 3 — Pangkat modulo cepat

Buka `exercises/14/homework/03-pangkat-mod.cpp`. Baca `a`, `b`, dan `m`
(`b` bisa sampai 10¹⁸), cetak `aᵇ mod m`. Tulis fungsi `pangkat_mod` dan
uji dengan `2 10 1000` (jawabannya 24) dan `3 0 7` (jawabannya 1).

### Soal 4 — Uji habis dibagi 9

Buka `exercises/14/homework/04-habis-dibagi.cpp`. Baca sebuah bilangan
sangat panjang sebagai `string` (sampai 100.000 digit), cetak `YA` atau
`TIDAK` apakah ia habis dibagi 9. Bilangannya tidak muat di `long long`,
jadi pakai sifat jumlah digit.

### Tantangan — Invers modulo

Buka `exercises/14/homework/05-invers.cpp`. Baca `x`, `y`, dan `p` prima.
Cetak `(x / y) mod p` memakai teorema Fermat kecil. Periksa jawabanmu:
kalikan kembali hasilnya dengan `y` modulo `p` — harus kembali menjadi
`x mod p`. Cetak juga hasil pemeriksaan itu.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](14-modulo-solutions.html).
