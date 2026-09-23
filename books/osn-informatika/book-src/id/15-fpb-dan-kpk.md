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

Gambaran yang membantu: bayangkan persegi panjang berukuran `a × b` yang
ingin ditutup ubin persegi sama besar tanpa dipotong. Potong persegi
sebesar `b × b` sebanyak mungkin dari ujungnya; sisa yang tertinggal
berukuran `(a mod b) × b`. Ubin yang bisa menutup persegi panjang semula
persis ubin yang bisa menutup sisanya — karena bagian yang dipotong tadi
sudah pasti bisa ditutup. Mengulang pemotongan itu sampai sisanya habis
memberi ukuran ubin terbesar, yaitu FPB.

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

Satu contoh lagi, FPB(1071, 462):

| `a`  | `b` | `a mod b` |
|------|-----|-----------|
| 1071 | 462 | 147       |
| 462  | 147 | 21        |
| 147  | 21  | 0         |
| 21   | 0   | —         |

Jawabannya 21. Perhatikan betapa cepat angkanya menyusut: setiap dua
langkah, bilangan yang lebih besar setidaknya berkurang separuh.

Jumlah langkahnya O(log min(a, b)) — untuk bilangan sebesar 10¹⁸ pun kurang
dari 90 langkah. Pasangan yang paling "keras kepala" adalah dua bilangan
Fibonacci berurutan: untuk 1.134.903.170 dan 701.408.733, algoritmanya
memerlukan 43 langkah, dan itu sudah yang terburuk pada rentang miliaran.
Bandingkan dengan cara sekolah dasar yang perlu memfaktorkan kedua bilangan
lebih dulu — untuk bilangan sebesar itu, pemfaktorannya saja sudah jauh
lebih lama daripada seluruh algoritma Euclid.

::: note
C++ menyediakan `__gcd(a, b)` (dari `<algorithm>`) dan `gcd(a, b)`
(dari `<numeric>`, sejak C++17). Keduanya boleh dipakai di lomba. Tetap
pahami cara kerjanya: soal sering meminta variasi yang tidak tersedia di
pustaka, seperti FPB diperluas di akhir bab ini.
:::

::: try-this
Buka <a class="src-link" href="../exercises/15/01-fpb.cpp" target="_blank" rel="noopener"><code>exercises/15/01-fpb.cpp</code></a>. Program itu mencetak setiap langkah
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

Periksa dengan contoh 12 dan 18: FPB-nya 6, dan 12 / 6 × 18 = 2 × 18 = 36 —
cocok dengan tabel di awal bab.

::: try-this
Buka <a class="src-link" href="../exercises/15/02-kpk.cpp" target="_blank" rel="noopener"><code>exercises/15/02-kpk.cpp</code></a>. Di dalam `kpk_aman`, ubah urutan operasinya
menjadi `a * b / fpb(a, b)`, compile ulang, dan perhatikan baris
`KPK besar` berubah dari `12000000000` menjadi `2776627963` — `a * b`
meluap sebelum sempat dibagi.
:::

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

FPB beruntun aman, dan bahkan bisa berhenti lebih awal: begitu nilainya
mencapai 1, hasilnya tidak mungkin berubah lagi.

**KPK beruntun cepat meluap**: KPK dari 1 sampai 20 saja sudah 232.792.560,
dan KPK dari 1 sampai 43 sudah melewati batas `long long`.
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

Contohnya untuk `a = 3` dan `b = 7`: algoritmanya menghasilkan `x = -2` dan
`y = 1`, dan benar bahwa 3 × (−2) + 7 × 1 = 1. Karena suku `7 · y` tidak
menyumbang apa pun modulo 7, berarti 3 × (−2) ≡ 1 (mod 7), sehingga invers 3
modulo 7 adalah −2, yang dirapikan menjadi `((-2 % 7) + 7) % 7 = 5`.
Periksa: 3 × 5 = 15 = 2 × 7 + 1. Benar.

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
Buka <a class="src-link" href="../exercises/15/03-euclid-luas.cpp" target="_blank" rel="noopener"><code>exercises/15/03-euclid-luas.cpp</code></a>. Program itu mencari `x` dan `y`
untuk pasangan `a` dan `b` yang kamu masukkan, lalu memeriksa
`a·x + b·y` benar sama dengan FPB-nya.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — FPB dan KPK

Buka <a class="src-link" href="../exercises/15/homework/01-fpb-kpk.cpp" target="_blank" rel="noopener"><code>exercises/15/homework/01-fpb-kpk.cpp</code></a>. Baca dua bilangan bulat
positif (sampai 10¹⁸), cetak FPB-nya di baris pertama dan KPK-nya di baris
kedua. Dijamin KPK-nya muat di `long long`.

### Soal 2 — Sederhanakan pecahan

Buka <a class="src-link" href="../exercises/15/homework/02-pecahan.cpp" target="_blank" rel="noopener"><code>exercises/15/homework/02-pecahan.cpp</code></a>. Baca pembilang `p` dan
penyebut `q` (keduanya positif), cetak pecahan paling sederhana dalam
bentuk `p/q`.

### Soal 3 — FPB sederet bilangan

Buka <a class="src-link" href="../exercises/15/homework/03-fpb-deret.cpp" target="_blank" rel="noopener"><code>exercises/15/homework/03-fpb-deret.cpp</code></a>. Baca `n` (≤ 200.000) lalu
`n` bilangan. Cetak FPB dari seluruhnya. Petunjuk: FPB beruntun, dan
begitu nilainya mencapai 1, jawabannya tidak akan berubah lagi.

### Soal 4 — Lampu berkedip

Buka <a class="src-link" href="../exercises/15/homework/04-lampu.cpp" target="_blank" rel="noopener"><code>exercises/15/homework/04-lampu.cpp</code></a>. Baca `n` (≤ 15) lalu `n`
selang waktu kedip (masing-masing ≤ 1.000). Semua lampu berkedip bersamaan
pada detik ke-0. Cetak detik berikutnya saat semuanya berkedip bersamaan.
Dijamin jawabannya muat di `long long`.

### Tantangan — Invers modulo tanpa Fermat

Buka <a class="src-link" href="../exercises/15/homework/05-invers-euclid.cpp" target="_blank" rel="noopener"><code>exercises/15/homework/05-invers-euclid.cpp</code></a>. Baca `a` dan `m`
(`m` tidak harus prima). Kalau FPB(a, m) ≠ 1, cetak `TIDAK ADA`. Kalau
tidak, cetak invers `a` modulo `m` memakai algoritma Euclid diperluas,
lalu cetak hasil pemeriksaan `a × invers mod m` (harus 1).
:::

## Kesalahan yang paling sering

| Yang ditulis                        | Akibatnya                                  |
|-------------------------------------|--------------------------------------------|
| `a * b / fpb(a, b)`                 | meluap sebelum dibagi; tulis `a / fpb(a, b) * b` |
| `fpb` bertipe `int` untuk data 10¹⁸ | jawaban salah                              |
| KPK beruntun banyak bilangan        | meluap; soal biasanya membatasi datanya    |
| lupa kasus `b == 0`                 | rekursi tak berujung                       |
| FPB dipakai padahal yang diminta KPK | "kapan berulang bersamaan" adalah KPK, "berapa kelompok terbanyak" adalah FPB |
| teorema Fermat dipakai saat modulus bukan prima | invers salah; pakai Euclid diperluas |

## Ringkasan

- FPB(a, b) adalah pembagi bersama terbesar, KPK(a, b) kelipatan bersama
  terkecil.
- Algoritma Euclid: FPB(a, b) = FPB(b, a mod b), berhenti saat `b = 0`.
  Memerlukan O(log min(a, b)) langkah.
- KPK dihitung dari FPB: `a / fpb(a, b) * b` — bagi dulu, baru kali, supaya
  tidak meluap.
- FPB beruntun aman dan bisa berhenti begitu mencapai 1; KPK beruntun cepat
  meluap.
- Pola soalnya: menyederhanakan pecahan (FPB), kejadian berulang bersamaan
  (KPK), membagi rata ke sebanyak mungkin kelompok (FPB), ubin persegi
  terbesar (FPB).
- Euclid diperluas mencari `x` dan `y` pada `a·x + b·y = FPB(a, b)`, dan
  dipakai untuk invers modulo saat modulusnya bukan prima.

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](15-fpb-dan-kpk-solutions.html).
