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

## Tips OSN

**Terjemahkan soal menjadi satu kalimat "ada berapa cara memilih ...".**
Kalau kalimat itu berbunyi "lalu", pakai aturan perkalian; kalau berbunyi
"atau", pakai aturan penjumlahan. Kebanyakan kesalahan pada soal
kombinatorika lahir dari salah memilih di antara dua kata itu.

**Hitung dulu dengan tangan untuk kasus terkecil.** Untuk `N` = 1, `N` = 2,
dan `N` = 3, jawabannya sering bisa dicacah satu per satu di kertas.
Rumusmu harus cocok pada ketiganya sebelum dipercaya untuk `N` = 10¹⁸.

**Periksa rumus dengan program pencacah.** Tulis brute force yang mencacah
semua kemungkinan untuk `N` kecil, lalu bandingkan dengan rumusmu. Ini cara
paling cepat menemukan kesalahan sebesar satu faktor — dan satu-satunya cara
yang bisa dipercaya saat waktu lomba menipis.

**Komplemen hampir selalu lebih mudah daripada perhitungan langsung.**
Kalimat "sedikitnya satu" adalah isyaratnya: hitung semuanya, lalu kurangi
yang tidak punya satu pun. Untuk "sedikitnya satu `a` **dan** sedikitnya
satu `b`", komplemennya dua himpunan yang beririsan, dan irisannya harus
dikembalikan sekali — itulah inklusi-eksklusi.

**Jawaban kombinatorika meledak, jadi modulo hampir selalu diminta.** Begitu
ada `% MOD`, seluruh kebiasaan Bab 14 berlaku: ambil sisa di setiap langkah,
pakai `long long`, dan bungkus pengurangan dengan `+ MOD`.

**Pengurangan modulo tanpa penyesuaian adalah bug yang menunggu.** Rumus
komplemen selalu berisi pengurangan, dan hasil sementaranya bisa negatif.
Bentuk bakunya:

```cpp
hasil = ((semua - tanpa) % MOD + MOD) % MOD;
```

**Perhatikan apakah urutannya diperhitungkan.** "Pasangan (x, y)" biasanya
berarti terurut — (1, 2) dan (2, 1) berbeda. "Memilih dua orang" biasanya
tidak. Soal OSN menyebutkannya, tetapi kalimatnya mudah terlewat, dan
jawabannya berbeda tepat dua kali lipat.

::: warn
Kasus tepi yang paling sering meruntuhkan rumus kombinatorika adalah nilai
terkecil: `N` = 1, `K` = 1, atau `K` = 2. Rumus `K × (K−1)^(N−1)` misalnya
harus tetap benar untuk `N` = 1, saat pangkatnya menjadi nol. Uji ketiganya
sebelum mengirim.
:::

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

## Latihan bergaya OSN

Ketiganya diselesaikan dengan rumus, bukan pencacahan. Sebelum mengetik,
kerjakan `N` = 1 dan `N` = 2 dengan tangan, lalu pastikan rumusmu cocok.

Kerangka ketiganya ada di <a class="src-link" href="../exercises/16/osn/" target="_blank" rel="noopener"><code>exercises/16/osn/</code></a>.

### Soal 1 — Bendera Berwarna

Sebuah bendera terdiri atas `N` jalur yang berjajar dari kiri ke kanan.
Setiap jalur diwarnai dengan salah satu dari `K` warna yang tersedia. Dua
jalur yang bersebelahan tidak boleh sewarna; jalur yang berjauhan boleh.

Hitung ada berapa bendera berbeda yang bisa dibuat, lalu keluarkan sisanya
jika dibagi 1.000.000.007.

**Format masukan.** Satu baris berisi dua bilangan bulat `N` dan `K`.

**Format keluaran.** Satu baris berisi banyaknya bendera modulo
1.000.000.007.

**Batasan.**

- 1 ≤ `N` ≤ 10¹⁸
- 1 ≤ `K` ≤ 10⁹

**Contoh masukan**

    3 3

**Contoh keluaran**

    12

**Penjelasan.** Jalur pertama boleh warna apa saja: 3 pilihan. Jalur kedua
boleh warna apa saja kecuali warna jalur pertama: 2 pilihan. Jalur ketiga
boleh warna apa saja kecuali warna jalur kedua: 2 pilihan. Seluruhnya
3 × 2 × 2 = 12.

Perhatikan kasus `K` = 1: satu-satunya bendera yang sah adalah bendera
berjalur tunggal.

Kerangkanya: <a class="src-link" href="../exercises/16/osn/01-bendera-warna.cpp" target="_blank" rel="noopener"><code>exercises/16/osn/01-bendera-warna.cpp</code></a>

### Soal 2 — Sandi Dua Huruf Wajib

Sebuah sistem menerima kata sandi sepanjang tepat `N` huruf, dan huruf yang
boleh dipakai adalah `K` huruf pertama alfabet. Aturan tambahannya: kata
sandi wajib memuat sedikitnya satu huruf `a` **dan** sedikitnya satu huruf
`b`.

Hitung ada berapa kata sandi yang sah, lalu keluarkan sisanya jika dibagi
1.000.000.007.

**Format masukan.** Satu baris berisi dua bilangan bulat `N` dan `K`.

**Format keluaran.** Satu baris berisi banyaknya kata sandi modulo
1.000.000.007.

**Batasan.**

- 1 ≤ `N` ≤ 10¹⁸
- 2 ≤ `K` ≤ 26

**Contoh masukan**

    2 3

**Contoh keluaran**

    2

**Penjelasan.** Hurufnya `a`, `b`, dan `c`. Dari sembilan kata sepanjang
dua huruf, yang memuat `a` sekaligus `b` hanya `ab` dan `ba`.

Kerangkanya: <a class="src-link" href="../exercises/16/osn/02-sandi-dua-huruf.cpp" target="_blank" rel="noopener"><code>exercises/16/osn/02-sandi-dua-huruf.cpp</code></a>

### Soal 3 — Pasangan Berjumlah Kelipatan K

Hitung ada berapa pasangan terurut `(x, y)` dengan 1 ≤ `x`, `y` ≤ `N`
sehingga `x + y` habis dibagi `K`. Pasangan `(1, 2)` dan `(2, 1)` dianggap
berbeda, dan `x` boleh sama dengan `y`.

**Format masukan.** Satu baris berisi dua bilangan bulat `N` dan `K`.

**Format keluaran.** Satu baris berisi banyaknya pasangan.

**Batasan.**

- 1 ≤ `N` ≤ 10⁹
- 1 ≤ `K` ≤ 10⁶

**Contoh masukan**

    5 3

**Contoh keluaran**

    9

**Penjelasan.** Pasangannya adalah (1,2), (2,1), (1,5), (5,1), (2,4),
(4,2), (3,3), (4,5), dan (5,4). Memeriksa semua pasangan satu per satu
memerlukan `N²` = 10¹⁸ langkah, jadi yang harus dikelompokkan adalah
sisanya, bukan bilangannya.

Kerangkanya: <a class="src-link" href="../exercises/16/osn/03-pasangan-kelipatan.cpp" target="_blank" rel="noopener"><code>exercises/16/osn/03-pasangan-kelipatan.cpp</code></a>

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](16-aturan-hitung-solutions.html).
