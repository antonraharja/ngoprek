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

Gambar pohonnya memperlihatkan kenapa hasilnya dikalikan: setiap cabang
pertama bercabang lagi sebanyak pilihan kedua.

```text
                 pilih kue
        /            |            \
     kue A        kue B         kue C
    / | | \      / | | \       / | | \
   g1 g2 g3 g4  g1 g2 g3 g4   g1 g2 g3 g4
```

Ada 3 cabang di tingkat pertama, masing-masing melahirkan 4 cabang, jadi
daunnya 3 × 4 = 12.

Kesalahan yang paling sering di dua aturan ini bukan salah menghitung,
melainkan salah memilih aturan. Satu pertanyaan memutuskannya:

> Apakah aku sedang **memilih satu di antara beberapa kelompok** (jumlah),
> atau **mengambil satu dari masing-masing kelompok** (kali)?

| Kalimat di soal                            | Aturannya   |
|--------------------------------------------|-------------|
| "satu makanan **atau** satu minuman"        | jumlah      |
| "satu makanan **dan** satu minuman"         | kali        |
| "boleh memilih A saja, B saja, atau keduanya"| jumlah atas tiga kemungkinan terpisah |
| "panjangnya `n`, tiap posisi bebas dari `k` huruf" | kali sebanyak `n` kali → kⁿ |
| "diambil satu per satu tanpa dikembalikan"  | kali menurun: `n × (n−1) × …` |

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

Alasan menghitung langsung lebih sulit: "minimal satu `a`" berarti bisa satu
`a`, bisa dua, bisa tiga, bisa empat — empat kelompok yang harus dihitung
lalu dijumlahkan, dan kelompok-kelompok itu mudah tumpang tindih kalau tidak
hati-hati. Sedangkan "tidak ada `a` sama sekali" hanya satu perhitungan:
setiap posisi bebas memilih 25 huruf.

Contoh kecil yang bisa diperiksa dengan tangan: kata sandi sepanjang 3 dari
4 huruf `a b c d`, minimal satu `a`. Seluruhnya 4³ = 64, yang tanpa `a`
3³ = 27, jadi jawabannya 64 − 27 = **37**. Mencacah langsung ketiga puluh
tujuh kata itu satu per satu bisa dilakukan, tetapi jauh lebih lama — dan
untuk panjang 10 sudah mustahil.

Bentuk lain yang juga memakai komplemen:

| Yang ditanya                     | Dihitung sebagai                         |
|----------------------------------|------------------------------------------|
| "minimal satu ..."               | seluruhnya − "tidak ada satu pun"        |
| "paling sedikit dua ..."         | seluruhnya − "tidak ada" − "tepat satu"  |
| "ada dua yang sama"              | seluruhnya − "semuanya berbeda"          |
| "tidak semuanya sama"            | seluruhnya − "semuanya sama"             |

::: try-this
Buka <a class="src-link" href="../exercises/16/02-komplemen.cpp" target="_blank" rel="noopener"><code>exercises/16/02-komplemen.cpp</code></a>. Program itu menghitung jawaban di atas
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

Dua hal yang perlu dipahami dari perhitungan itu. Pertama, banyaknya
bilangan dari 1 sampai `n` yang habis dibagi `p` adalah `n / p` dengan
pembagian bulat — persis operasi `/` di C++ untuk bilangan positif, tanpa
perlu perulangan. Kedua, irisan "habis dibagi 3 **dan** habis dibagi 5"
bukan 3 × 5 dalam semua kasus, melainkan **KPK**-nya (Bab 15). Untuk 3 dan
5 kebetulan sama karena keduanya saling prima, tetapi untuk 4 dan 6
irisannya adalah kelipatan 12, bukan 24.

Untuk tiga himpunan, polanya berlanjut:

> |A ∪ B ∪ C| = |A| + |B| + |C| − |A∩B| − |A∩C| − |B∩C| + |A∩B∩C|

Tanda-tandanya berselang-seling: suku tunggal ditambah, suku berpasangan
dikurangi, suku bertiga ditambah lagi. Alasannya bisa dilacak pada satu
bilangan yang berada di ketiga himpunan sekaligus: ia terhitung 3 kali oleh
suku tunggal, dikurangi 3 kali oleh suku berpasangan, lalu ditambah 1 kali
oleh suku bertiga — total 1, persis seperti seharusnya.

Contoh: dari 1 sampai 100, berapa yang habis dibagi 2, 3, atau 5?

    50 + 33 + 20 − 16 − 10 − 6 + 3 = 74

dengan 16 = ⌊100/6⌋, 10 = ⌊100/10⌋, 6 = ⌊100/15⌋, dan 3 = ⌊100/30⌋.

::: try-this
Buka <a class="src-link" href="../exercises/16/01-aturan-dasar.cpp" target="_blank" rel="noopener"><code>exercises/16/01-aturan-dasar.cpp</code></a>. Tambahkan pencacahan langsung
untuk soal terakhir itu — satu perulangan dari 1 sampai 100 dengan satu
`if` — lalu pastikan hasilnya juga 74.
:::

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

Buka <a class="src-link" href="../exercises/16/homework/02-periksa.cpp" target="_blank" rel="noopener"><code>exercises/16/homework/02-periksa.cpp</code></a>. Untuk setiap bagian soal 1,
tulis pencacahan langsung dengan perulangan bersarang, lalu bandingkan
dengan jawaban kertasmu. Kalau berbeda, cari mana yang salah.

### Soal 3 — Kata sandi

Buka <a class="src-link" href="../exercises/16/homework/03-sandi.cpp" target="_blank" rel="noopener"><code>exercises/16/homework/03-sandi.cpp</code></a>. Baca `n` (≤ 10¹⁸) dan `k`
(≤ 26). Cetak banyaknya kata sandi sepanjang `n` dari `k` huruf pertama
alfabet yang mengandung **minimal satu** huruf `a`, modulo 1.000.000.007.
Pakai komplemen dan pangkat modulo cepat dari Bab 14.

### Soal 4 — Inklusi-eksklusi

Buka <a class="src-link" href="../exercises/16/homework/04-inklusi.cpp" target="_blank" rel="noopener"><code>exercises/16/homework/04-inklusi.cpp</code></a>. Baca `n`, `p`, dan `q`
(`n` ≤ 10¹⁸). Cetak banyaknya bilangan dari 1 sampai `n` yang habis dibagi
`p` atau `q`. Petunjuk: butuh KPK dari Bab 15, dan hati-hati luapan.

### Tantangan — Tiga himpunan

Buka <a class="src-link" href="../exercises/16/homework/05-tiga-himpunan.cpp" target="_blank" rel="noopener"><code>exercises/16/homework/05-tiga-himpunan.cpp</code></a>. Baca `n`, `p`, `q`, dan
`r`. Cetak banyaknya bilangan dari 1 sampai `n` yang habis dibagi minimal
satu di antara ketiganya. Tulis rumus inklusi-eksklusi tujuh sukunya, lalu
uji dengan pencacahan langsung untuk `n ≤ 10.000`.
:::

## Kesalahan yang paling sering

| Kesalahan                                     | Akibatnya                          |
|-----------------------------------------------|------------------------------------|
| memakai penjumlahan padahal kelompoknya beririsan | ada yang terhitung dua kali    |
| memakai perkalian padahal pilihan kedua bergantung pada yang pertama | jawaban terlalu besar |
| lupa bahwa pilihan berkurang saat "tidak boleh berulang" | kⁿ dipakai padahal seharusnya menurun |
| irisan dua syarat dihitung `p × q`            | salah bila `p` dan `q` tidak saling prima; pakai KPK |
| menghitung "minimal satu" secara langsung     | kelompoknya tumpang tindih; pakai komplemen |
| hasil kali disimpan di `int`                  | meluap; pakai `long long` atau modulo |

## Ringkasan

- **Aturan penjumlahan** untuk "atau" pada kelompok yang tidak beririsan;
  **aturan perkalian** untuk "dan" yang berlangkah.
- Kalau kelompoknya beririsan, pakai inklusi-eksklusi:
  |A ∪ B| = |A| + |B| − |A ∩ B|, dan tanda berselang-seling untuk tiga
  himpunan atau lebih.
- Irisan "habis dibagi `p` dan `q`" adalah kelipatan KPK(p, q), bukan
  selalu `p × q`.
- "Minimal satu" hampir selalu lebih mudah lewat komplemen: seluruhnya
  dikurangi "tidak ada satu pun".
- Banyaknya bilangan 1 sampai `n` yang habis dibagi `p` adalah `n / p`
  dengan pembagian bulat.
- Setiap rumus cacahan bisa dan sebaiknya diperiksa dengan pencacahan
  langsung pada data kecil, persis seperti penguji pembanding di Bab 10.

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](16-aturan-hitung-solutions.html).
