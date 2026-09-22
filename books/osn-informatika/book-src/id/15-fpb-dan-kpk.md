# 15. FPB dan KPK

**FPB** (faktor persekutuan terbesar) dan **KPK** (kelipatan persekutuan
terkecil) muncul di soal OSN dalam banyak samaran: membagi barang sama rata,
menyederhanakan pecahan, mencari kapan dua kejadian berulang bersamaan.
Bab ini membahas cara menghitungnya dengan cepat.

## Pengertian

- **FPB(a, b)** adalah bilangan terbesar yang membagi habis `a` dan `b`.
- **KPK(a, b)** adalah bilangan positif terkecil yang habis dibagi `a` dan
  `b`.

Contoh untuk 12 dan 18:

| Bilangan | Pembagi                | Kelipatan            |
|----------|------------------------|----------------------|
| 12       | 1, 2, 3, 4, 6, 12      | 12, 24, 36, 48, …    |
| 18       | 1, 2, 3, 6, 9, 18      | 18, 36, 54, …        |

Pembagi bersama terbesar: **6**. Kelipatan bersama terkecil: **36**.

Cara sekolah dasar — faktorkan menjadi bilangan prima, ambil pangkat
terkecil untuk FPB dan terbesar untuk KPK — benar, tetapi lambat: untuk
`a` sampai 10¹⁸, memfaktorkan saja sudah memakan waktu terlalu lama.

## Algoritma Euclid

Cara cepatnya berumur lebih dari dua ribu tahun dan hanya memakai satu
sifat:

> FPB(a, b) = FPB(b, a mod b), dan FPB(a, 0) = a.

Alasannya: setiap pembagi bersama `a` dan `b` juga membagi `a − b`, dan
karena itu juga membagi `a mod b`. Jadi himpunan pembagi bersamanya tidak
berubah, sementara angkanya mengecil dengan cepat.

Telusuri FPB(48, 18):

| `a` | `b` | `a mod b` |
|-----|-----|-----------|
| 48  | 18  | 12        |
| 18  | 12  | 6         |
| 12  | 6   | 0         |
| 6   | 0   | —         |

Jawabannya 6.

**Versi rekursif:**

```cpp
long long fpb(long long a, long long b) {
    if (b == 0) return a;
    return fpb(b, a % b);
}
```

**Versi perulangan:**

```cpp
long long fpb(long long a, long long b) {
    while (b != 0) {
        long long sisa = a % b;
        a = b;
        b = sisa;
    }
    return a;
}
```

Jumlah langkahnya O(log min(a, b)) — untuk bilangan sebesar 10¹⁸ pun kurang
dari 90 langkah.

::: note
C++ menyediakan `__gcd(a, b)` (dari `<algorithm>`) dan `gcd(a, b)`
(dari `<numeric>`, sejak C++17). Keduanya boleh dipakai di lomba. Tetap
pahami cara kerjanya: soal sering meminta variasi yang tidak tersedia di
pustaka, seperti FPB diperluas di akhir bab ini.
:::

::: try-this
Buka `exercises/15/01-fpb.cpp`. Program itu mencetak setiap langkah
algoritma Euclid. Jalankan untuk `48 18`, lalu untuk dua bilangan Fibonacci
berurutan yang besar seperti `1134903170 701408733` — pasangan itulah yang
membuat Euclid bekerja paling lama.
:::

## KPK dari FPB

Sifat yang menghubungkan keduanya:

> FPB(a, b) × KPK(a, b) = a × b

Jadi:

```cpp
long long kpk(long long a, long long b) {
    return a / fpb(a, b) * b;        // bagi dulu, baru kali
}
```

::: warn
Urutan operasinya penting. `a * b / fpb(a, b)` memberi jawaban yang sama
secara matematika, tetapi `a * b` bisa meluap sebelum dibagi. Dengan
membagi lebih dulu, hasil antaranya tetap kecil. Pembagian itu selalu tepat
karena FPB pasti membagi habis `a`.
:::

## FPB dan KPK banyak bilangan

Keduanya bisa dihitung beruntun:

```cpp
long long g = a[0];
for (int i = 1; i < n; i++) g = fpb(g, a[i]);

long long k = a[0];
for (int i = 1; i < n; i++) k = kpk(k, a[i]);
```

FPB beruntun aman. **KPK beruntun cepat meluap**: KPK dari 1 sampai 20 saja
sudah 232.792.560, dan KPK dari 1 sampai 50 melewati batas `long long`.
Karena itu soal biasanya meminta KPK modulo suatu bilangan, atau membatasi
datanya.

## Pola soal

**Menyederhanakan pecahan.** Bagi pembilang dan penyebut dengan FPB-nya.

```cpp
long long g = fpb(p, q);
cout << p / g << "/" << q / g << "\n";
```

**Kejadian berulang.** Lampu A berkedip tiap 12 detik, lampu B tiap 18
detik. Keduanya berkedip bersamaan tiap KPK(12, 18) = 36 detik.

**Membagi rata.** Ada 48 permen dan 18 cokelat, dibagikan sama rata tanpa
sisa ke sebanyak mungkin anak: FPB(48, 18) = 6 anak.

**Ubin persegi.** Lantai 48 × 18 cm ditutup ubin persegi sama besar tanpa
dipotong: sisi terbesarnya FPB(48, 18) = 6 cm.

**Bilangan saling prima.** `a` dan `b` disebut saling prima kalau
FPB(a, b) = 1. Ini syarat yang sering muncul, misalnya pada invers modulo.

## Algoritma Euclid diperluas

Versi lanjut yang tidak hanya menghitung FPB, tetapi juga mencari `x` dan
`y` yang memenuhi:

> a·x + b·y = FPB(a, b)

```cpp
long long fpb_luas(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long g = fpb_luas(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
```

Gunanya: mencari invers modulo ketika modulusnya **bukan** bilangan prima,
sehingga teorema Fermat kecil (Bab 14) tidak berlaku. Kalau FPB(a, m) = 1,
maka dari `a·x + m·y = 1` diperoleh `a·x ≡ 1 (mod m)`, jadi `x` adalah
invers `a`.

::: note
Untuk OSN tingkat kabupaten dan provinsi, FPB, KPK, dan algoritma Euclid
biasa sudah cukup. Euclid diperluas dikenalkan di sini supaya kamu tahu ada
jalan keluar saat modulusnya bukan prima — bukan untuk dihafal sekarang.
:::

::: try-this
Buka `exercises/15/03-euclid-luas.cpp`. Program itu mencari `x` dan `y`
untuk pasangan `a` dan `b` yang kamu masukkan, lalu memeriksa
`a·x + b·y` benar sama dengan FPB-nya.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — FPB dan KPK

Buka `exercises/15/homework/01-fpb-kpk.cpp`. Baca dua bilangan bulat
positif (sampai 10¹⁸), cetak FPB-nya di baris pertama dan KPK-nya di baris
kedua. Dijamin KPK-nya muat di `long long`.

### Soal 2 — Sederhanakan pecahan

Buka `exercises/15/homework/02-pecahan.cpp`. Baca pembilang `p` dan
penyebut `q` (keduanya positif), cetak pecahan paling sederhana dalam
bentuk `p/q`.

### Soal 3 — FPB sederet bilangan

Buka `exercises/15/homework/03-fpb-deret.cpp`. Baca `n` (≤ 200.000) lalu
`n` bilangan. Cetak FPB dari seluruhnya. Petunjuk: FPB beruntun, dan
begitu nilainya mencapai 1, jawabannya tidak akan berubah lagi.

### Soal 4 — Lampu berkedip

Buka `exercises/15/homework/04-lampu.cpp`. Baca `n` (≤ 15) lalu `n`
selang waktu kedip (masing-masing ≤ 1.000). Semua lampu berkedip bersamaan
pada detik ke-0. Cetak detik berikutnya saat semuanya berkedip bersamaan.
Dijamin jawabannya muat di `long long`.

### Tantangan — Invers modulo tanpa Fermat

Buka `exercises/15/homework/05-invers-euclid.cpp`. Baca `a` dan `m`
(`m` tidak harus prima). Kalau FPB(a, m) ≠ 1, cetak `TIDAK ADA`. Kalau
tidak, cetak invers `a` modulo `m` memakai algoritma Euclid diperluas,
lalu cetak hasil pemeriksaan `a × invers mod m` (harus 1).
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](15-fpb-dan-kpk-solutions.html).
