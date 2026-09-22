# 16. Aturan penjumlahan dan perkalian

**Kombinatorika** adalah ilmu mencacah: menghitung banyaknya kemungkinan
tanpa perlu mendaftar satu per satu. Di OSN ia muncul sebagai soal
matematika langsung, dan sebagai bagian dari soal program yang jawabannya
terlalu besar untuk dihitung dengan perulangan.

Dua aturan menjadi dasar semuanya.

## Aturan penjumlahan

> Kalau sebuah pilihan bisa dilakukan dengan `a` cara **atau** `b` cara, dan
> kedua kelompok itu tidak beririsan, maka seluruhnya ada `a + b` cara.

Kata kuncinya **atau**, dan syaratnya **tidak beririsan**.

Contoh: di meja ada 3 jenis kue dan 4 jenis gorengan. Kalau Budi mengambil
satu makanan, ada 3 + 4 = 7 pilihan.

## Aturan perkalian

> Kalau sebuah kegiatan terdiri dari dua langkah, langkah pertama bisa
> dilakukan dengan `a` cara **dan** langkah kedua dengan `b` cara (berapa
> pun hasil langkah pertama), maka seluruhnya ada `a × b` cara.

Kata kuncinya **dan**, dan syaratnya jumlah cara langkah kedua tidak
bergantung pada pilihan langkah pertama.

Contoh: Budi mengambil satu kue **dan** satu gorengan: 3 × 4 = 12 pasangan.

::: note
Cara cepat membedakan: gambar pohonnya. Kalau dua kelompok pilihan berdiri
sejajar (pilih salah satu cabang), itu penjumlahan. Kalau satu pilihan
diikuti pilihan berikutnya (turun satu tingkat), itu perkalian.
:::

## Menggabungkan keduanya

> Plat nomor terdiri dari satu huruf (A–Z) diikuti tiga angka (0–9), dan
> angka boleh berulang. Ada berapa plat?

26 × 10 × 10 × 10 = 26.000.

> Kalau angka **tidak** boleh berulang?

26 × 10 × 9 × 8 = 18.720. Setelah satu angka dipakai, pilihan berikutnya
berkurang — inilah bentuk awal permutasi (Bab 17).

> Berapa banyak kata sandi sepanjang 4 dari huruf kecil a–z, yang **harus**
> mengandung minimal satu huruf `a`?

Di sini lebih mudah menghitung kebalikannya:

- seluruh kata sandi: 26⁴ = 456.976
- yang **tidak** mengandung `a` sama sekali: 25⁴ = 390.625
- jawabannya: 456.976 − 390.625 = **66.351**

Teknik ini bernama **komplemen**, dan sangat sering dipakai: menghitung yang
"minimal satu" hampir selalu lebih mudah lewat "tidak ada satu pun".

::: try-this
Buka `exercises/16/02-komplemen.cpp`. Program itu menghitung jawaban di atas
dengan dua cara: rumus komplemen dan pencacahan langsung atas seluruh 456.976
kata sandi. Jalankan dan pastikan keduanya sama.
:::

## Ketika kelompoknya beririsan

Aturan penjumlahan hanya sah bila kedua kelompok tidak punya anggota
bersama. Kalau beririsan, yang dipakai adalah **inklusi-eksklusi**:

> |A ∪ B| = |A| + |B| − |A ∩ B|

Contoh: dari bilangan 1 sampai 100, berapa yang habis dibagi 3 atau 5?

- habis dibagi 3: ⌊100/3⌋ = 33
- habis dibagi 5: ⌊100/5⌋ = 20
- habis dibagi 15 (keduanya): ⌊100/15⌋ = 6
- jawabannya: 33 + 20 − 6 = **47**

Tanpa mengurangi irisannya, bilangan seperti 15, 30, dan 45 terhitung dua
kali.

Untuk tiga himpunan, polanya berlanjut:

> |A ∪ B ∪ C| = |A| + |B| + |C| − |A∩B| − |A∩C| − |B∩C| + |A∩B∩C|

## Memeriksa hitungan dengan program

Inilah kebiasaan yang membedakan peserta yang teliti: setiap rumus
kombinatorika bisa **diuji** dengan program pencacah untuk kasus kecil.

```cpp
// rumus: 26 * 10 * 9 * 8
long long rumus = 26LL * 10 * 9 * 8;

// pencacahan langsung
long long cacah = 0;
for (int h = 0; h < 26; h++)
    for (int a = 0; a < 10; a++)
        for (int b = 0; b < 10; b++)
            for (int c = 0; c < 10; c++)
                if (a != b && a != c && b != c) cacah++;

cout << rumus << " " << cacah << "\n";   // harus sama
```

Kalau keduanya berbeda, rumusnya salah — dan lebih baik ketahuan sekarang
daripada saat lomba.

::: warn
Pencacahan langsung hanya mungkin untuk data kecil. Justru itu gunanya:
periksa rumus pada `n = 3, 4, 5`, lalu pakai rumusnya untuk `n = 10¹⁸`.
Pola kerja ini sama persis dengan penguji pembanding di Bab 10.
:::

## Pola soal OSN

| Bentuk soal                                  | Alat                          |
|----------------------------------------------|-------------------------------|
| "berapa banyak ... yang panjangnya `n`"      | aturan perkalian, kᵈ          |
| "... minimal satu ..."                        | komplemen                     |
| "... habis dibagi p atau q"                   | inklusi-eksklusi              |
| "... tidak boleh berulang"                    | perkalian menurun (permutasi) |
| "urutan tidak diperhatikan"                   | kombinasi (Bab 17)            |
| jawabannya raksasa                            | modulo 10⁹ + 7 (Bab 14)       |

## Pekerjaan rumah

::: homework
Soal 1 dan 2 dikerjakan di kertas lebih dulu, baru diperiksa dengan program.

### Soal 1 — Hitung di kertas

Tulis jawaban dan cara menghitungnya untuk:

a. Ada berapa bilangan tiga digit (100–999) yang semua digitnya genap?
b. Ada berapa bilangan tiga digit yang mengandung minimal satu angka 7?
c. Dari 1 sampai 1.000, ada berapa yang habis dibagi 4 atau 6?
d. Sebuah menu punya 4 makanan, 3 minuman, dan 2 hidangan penutup. Berapa
   paket berbeda yang bisa disusun kalau paket harus berisi satu makanan
   dan satu minuman, sedangkan hidangan penutup boleh diambil atau tidak?

### Soal 2 — Periksa dengan program

Buka `exercises/16/homework/02-periksa.cpp`. Untuk setiap bagian soal 1,
tulis pencacahan langsung dengan perulangan bersarang, lalu bandingkan
dengan jawaban kertasmu. Kalau berbeda, cari mana yang salah.

### Soal 3 — Kata sandi

Buka `exercises/16/homework/03-sandi.cpp`. Baca `n` (≤ 10¹⁸) dan `k`
(≤ 26). Cetak banyaknya kata sandi sepanjang `n` dari `k` huruf pertama
alfabet yang mengandung **minimal satu** huruf `a`, modulo 1.000.000.007.
Pakai komplemen dan pangkat modulo cepat dari Bab 14.

### Soal 4 — Inklusi-eksklusi

Buka `exercises/16/homework/04-inklusi.cpp`. Baca `n`, `p`, dan `q`
(`n` ≤ 10¹⁸). Cetak banyaknya bilangan dari 1 sampai `n` yang habis dibagi
`p` atau `q`. Petunjuk: butuh KPK dari Bab 15, dan hati-hati luapan.

### Tantangan — Tiga himpunan

Buka `exercises/16/homework/05-tiga-himpunan.cpp`. Baca `n`, `p`, `q`, dan
`r`. Cetak banyaknya bilangan dari 1 sampai `n` yang habis dibagi minimal
satu di antara ketiganya. Tulis rumus inklusi-eksklusi tujuh sukunya, lalu
uji dengan pencacahan langsung untuk `n ≤ 10.000`.
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](16-aturan-hitung-solutions.html).
