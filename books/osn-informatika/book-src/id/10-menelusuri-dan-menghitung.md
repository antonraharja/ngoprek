# 10. Menelusuri dan menghitung langkah

Dua keterampilan memisahkan peserta yang nilainya penuh dari yang nilainya
setengah: bisa **menelusuri** algoritma dengan tangan untuk memastikan
jawabannya benar, dan bisa **menghitung langkahnya** untuk memastikan
programnya cukup cepat. Keduanya dikerjakan sebelum menekan tombol compile.

## Menelusuri dengan tabel

Menelusuri berarti menjalankan algoritma di kertas, satu baris satu waktu,
sambil mencatat isi setiap variabel. Buat satu kolom per variabel dan satu
baris per langkah.

Algoritma yang ditelusuri:

```text
BACA n              // n = 4
jumlah <- 0
i <- 1
SELAMA i <= n
    jumlah <- jumlah + i * i
    i <- i + 1
CETAK jumlah
```

Tabelnya:

| Langkah | `i` | `i * i` | `jumlah` | `i <= n`? |
|---------|-----|---------|----------|-----------|
| awal    | 1   | —       | 0        | ya        |
| 1       | 2   | 1       | 1        | ya        |
| 2       | 3   | 4       | 5        | ya        |
| 3       | 4   | 9       | 14       | ya        |
| 4       | 5   | 16      | 30       | tidak     |
| cetak   | —   | —       | 30       | —         |

Perhatikan: nilai `i` pada kolom pertama adalah nilai **sesudah** baris
`i <- i + 1` dijalankan. Tetapkan aturanmu sendiri lalu pakai terus, supaya
tabelnya tidak membingungkan diri sendiri.

Empat aturan supaya tabel penelusuran benar-benar menangkap kesalahan:

1. **Satu baris untuk setiap kali isi perulangan dijalankan**, bukan satu
   baris per baris kode.
2. **Satu kolom untuk setiap variabel yang berubah**, ditambah satu kolom
   untuk hasil pemeriksaan syaratnya.
3. **Tulis nilai apa adanya**, termasuk kalau terlihat salah. Godaan
   terbesar saat menelusuri adalah menuliskan nilai yang *seharusnya*, bukan
   yang benar-benar dihasilkan langkah itu.
4. **Jangan berhenti di putaran terakhir.** Sebagian besar kesalahan satu
   langkah justru muncul pada pemeriksaan syarat yang terakhir, saat
   perulangan berhenti.

::: try-this
Buka <a class="src-link" href="../exercises/10/01-telusur.cpp" target="_blank" rel="noopener"><code>exercises/10/01-telusur.cpp</code></a>. Program itu mencetak isi setiap variabel
pada tiap putaran. Buat dulu tabel penelusuranmu di kertas untuk `n = 4`,
baru jalankan programnya dan bandingkan baris per baris.
:::

::: note
Telusuri dengan `n` yang kecil — 3 atau 4 sudah cukup. Tujuan penelusuran
bukan mendapat jawaban, melainkan memastikan langkahnya benar. Kalau benar
untuk `n = 4`, hampir selalu benar untuk `n = 100.000`.
:::

## Kasus uji dan kasus tepi

Program yang benar untuk contoh di soal belum tentu benar. Uji juga
**kasus tepi**, yaitu masukan di ujung batas:

| Jenis kasus tepi              | Contoh                                |
|-------------------------------|----------------------------------------|
| data terkecil                 | `n = 1`, atau array berisi satu elemen |
| semua nilai sama              | `5 5 5 5`                              |
| sudah terurut / terbalik      | `1 2 3 4` dan `4 3 2 1`                |
| nilai negatif dan nol         | `-3 0 7`                               |
| nilai terbesar sesuai batasan | semua elemen 10⁹                       |
| tidak ada jawaban             | target yang tidak pernah muncul        |

Sebagian besar nilai yang hilang di OSN bukan karena algoritmanya salah,
melainkan karena satu kasus tepi tidak pernah diuji.

Untuk setiap jenis soal, kasus tepinya bisa ditebak sebelum kodenya selesai:

| Bentuk soal                    | Kasus tepi yang wajib dicoba                      |
|--------------------------------|---------------------------------------------------|
| menelusuri array               | `n = 1`; semua elemen sama                        |
| mencari nilai terbesar/terkecil| semua elemen negatif                              |
| mencari sesuatu                | yang dicari tidak ada; ada di posisi pertama dan terakhir |
| pembagian                      | pembaginya nol                                    |
| menjumlahkan                   | `n` terbesar **dan** nilai terbesar sekaligus     |
| perulangan `while`             | masukan yang membuat perulangan tidak berjalan sama sekali |
| banyak kasus uji               | dua kasus berturut-turut; kasus kedua berbeda jauh dari yang pertama |

Cara cepat membangkitkan kasus tepi: ambil batasan di soal, lalu coba nilai
**tepat di batas** dan **satu di dalam batas**. Untuk `1 ≤ n ≤ 200.000`,
itu berarti `n = 1`, `n = 2`, dan `n = 200.000`.

::: try-this
Buka <a class="src-link" href="../exercises/10/02-kasus-tepi.cpp" target="_blank" rel="noopener"><code>exercises/10/02-kasus-tepi.cpp</code></a>. Program itu mencari selisih terbesar
antara dua elemen dan berjalan benar untuk contoh biasa, tetapi salah untuk
`n = 1` dan untuk data yang semuanya negatif. Jalankan kedua kasus itu, lalu
perbaiki.
:::

## Menghitung jumlah langkah

Hitung berapa kali bagian terdalam sebuah program dijalankan, sebagai fungsi
dari `n`.

```cpp
for (int i = 0; i < n; i++)              // n kali
    cout << a[i];

for (int i = 0; i < n; i++)              // n * n kali
    for (int j = 0; j < n; j++)
        ...

for (int i = 0; i < n; i++)              // n * (n-1) / 2 kali
    for (int j = i + 1; j < n; j++)
        ...

for (int i = 1; i <= n; i *= 2)          // log2(n) kali
    ...
```

Yang ditulis biasanya hanya bentuk pertumbuhannya, dengan mengabaikan angka
pengali dan suku yang lebih kecil:

| Jumlah langkah sebenarnya | Ditulis     | Nama                |
|---------------------------|-------------|---------------------|
| 5                         | O(1)        | tetap               |
| log₂ n                    | O(log n)    | logaritmik          |
| 3n + 7                    | O(n)        | linear              |
| n log₂ n                  | O(n log n)  | seperti `sort`      |
| n(n − 1)/2                | O(n²)       | kuadratik           |
| 2ⁿ                        | O(2ⁿ)       | eksponensial        |

Alasan angka pengali diabaikan: ketika `n` membesar, bentuk pertumbuhannya
yang menentukan. Program O(n²) dengan pengali kecil tetap kalah jauh dari
program O(n log n) begitu `n` mencapai ratusan ribu.

Seberapa jauh, bisa dilihat dari tabel berikut. Angkanya jumlah langkah,
bukan detik:

| `n`        | O(log n) | O(n)      | O(n log n)  | O(n²)     | O(2ⁿ)          |
|------------|----------|-----------|-------------|-----------|----------------|
| 10         | 3        | 10        | 33          | 100       | 1.024          |
| 1.000      | 10       | 1.000     | 9.966       | 10⁶       | tak terhingga untuk kita |
| 100.000    | 17       | 10⁵       | 1,7 × 10⁶   | 10¹⁰      | —              |
| 1.000.000  | 20       | 10⁶       | 2,0 × 10⁷   | 10¹²      | —              |

Perhatikan kolom O(n²): dari `n = 1.000` ke `n = 100.000`, datanya menjadi
100 kali lipat tetapi pekerjaannya menjadi **10.000 kali lipat**. Inilah
sebabnya penyelesaian yang "cukup cepat" pada contoh kasus bisa sama sekali
tidak selesai pada data sesungguhnya.

Cara cepat mengenali bentuk pertumbuhan tanpa menghitung: lihat apa yang
terjadi kalau `n` **digandakan**.

| Kalau `n` digandakan, waktunya ... | Bentuknya  |
|------------------------------------|------------|
| hampir tidak berubah               | O(1) atau O(log n) |
| menjadi dua kali                   | O(n)       |
| menjadi sedikit lebih dari dua kali| O(n log n) |
| menjadi empat kali                 | O(n²)      |
| menjadi delapan kali               | O(n³)      |
| menjadi dua kali lipat per satu tambahan `n` | O(2ⁿ) |

Jumlah langkah beberapa operasi yang sudah kamu pakai:

| Operasi                                   | Jumlah langkah |
|-------------------------------------------|----------------|
| `a[i]` — mengambil satu elemen array       | O(1)           |
| `v.push_back(x)`                           | O(1) rata-rata |
| menelusuri seluruh array                   | O(n)           |
| `sort(...)`                                | O(n log n)     |
| mencari satu nilai dengan penelusuran biasa| O(n)           |
| memeriksa semua pasangan                   | O(n²)          |
| saringan Eratosthenes sampai `n`           | O(n log log n) |
| `pangkat_mod(a, b, m)` (Bab 14)            | O(log b)       |

## Dari batasan ke pilihan algoritma

Komputer penilai mengerjakan kira-kira **10⁸ operasi sederhana per detik**.
Batas waktu soal biasanya 1 atau 2 detik. Dari sana, batasan `n` di soal
langsung memberi tahu algoritma seperti apa yang dicari:

| Batasan `n`      | Jumlah langkah yang aman | Algoritma yang cocok                |
|------------------|--------------------------|-------------------------------------|
| n ≤ 10           | O(n!) atau O(2ⁿ)         | coba semua susunan (Bab 11)         |
| n ≤ 25           | O(2ⁿ)                    | coba semua himpunan bagian          |
| n ≤ 500          | O(n³)                    | tiga perulangan bersarang           |
| n ≤ 5.000        | O(n²)                    | dua perulangan bersarang, DP tabel  |
| n ≤ 200.000      | O(n log n)               | `sort`, greedy, pencarian biner     |
| n ≤ 10.000.000   | O(n)                     | satu penelusuran                    |
| n ≤ 10¹⁸         | O(log n) atau O(1)       | rumus, pangkat cepat (Bab 14)       |

Angka 10⁸ per detik adalah perkiraan yang sengaja dibuat aman. Perulangan
yang sangat sederhana bisa berjalan jauh lebih cepat dari itu, sedangkan
langkah yang menyentuh memori secara melompat-lompat bisa jauh lebih lambat.
Untuk memilih algoritma, perkiraan aman itulah yang dipakai.

::: warn
Tabel ini adalah alat kerja, bukan hiasan. Sebelum menulis kode, baca
batasannya, lihat barisnya, dan tanyakan: *apakah rencana saya masuk?*
Menulis penyelesaian O(n²) untuk soal dengan `n = 200.000` berarti nol
walaupun logikanya benar sempurna.
:::

Contoh membacanya: soal dengan `n ≤ 200.000` hampir pasti tidak menginginkan
perulangan bersarang. Kalau rencanamu berbentuk "periksa semua pasangan",
berarti ada pengamatan yang belum ditemukan — misalnya "urutkan dulu",
seperti pada contoh Bab 08.

## Mengukur waktu sungguhan

Perkiraan di atas tetap perlu diperiksa. Cara termudah di komputer sendiri:

```cpp
#include <ctime>

clock_t t0 = clock();
// ... bagian yang diukur ...
double detik = (double)(clock() - t0) / CLOCKS_PER_SEC;
cerr << detik << " detik\n";
```

Perhatikan `cerr`, bukan `cout`: keluaran `cerr` tidak ikut dinilai oleh
penilai daring, jadi aman dipakai untuk pesan bantuan. Meski begitu,
biasakan menghapusnya sebelum mengirim jawaban.

### Ketika angka pengali ikut menentukan

Bentuk pertumbuhan menentukan pilihan algoritma, tetapi ada satu hal yang
sering membuat penyelesaian O(n) yang benar tetap kehabisan waktu:
**kecepatan membaca masukan**. Secara bawaan `cin` disetel agar bisa dipakai
bersama `scanf`, dan penyesuaian itu memakan waktu. Dua baris di awal
`main` mematikannya:

```cpp
ios::sync_with_stdio(false);
cin.tie(nullptr);
```

Pada pengukuran membaca satu juta bilangan bulat, waktunya turun dari 0,21
detik menjadi 0,04 detik — sekitar lima kali lebih cepat, tanpa mengubah
satu pun baris algoritma. Untuk soal dengan masukan ratusan ribu angka,
biasakan menulis kedua baris itu.

::: warn
Sesudah `cin.tie(nullptr)`, jangan lagi mencampur `cin`/`cout` dengan
`scanf`/`printf` dalam satu program: urutan keluarannya bisa tertukar.
Pilih salah satu dan pakai terus.
:::

::: try-this
Buka <a class="src-link" href="../exercises/10/03-hitung-langkah.cpp" target="_blank" rel="noopener"><code>exercises/10/03-hitung-langkah.cpp</code></a>. Program itu mencacah berapa kali
bagian terdalam dijalankan untuk tiga bentuk perulangan. Jalankan untuk
`n = 1000` dan `n = 2000`, lalu perhatikan: yang O(n) menjadi dua kali
lipat, yang O(n²) menjadi empat kali lipat.
:::

## Menguji dengan pembanding

Kalau sebuah penyelesaian cepat terasa meragukan, uji dengan penyelesaian
lambat yang jelas benar:

1. Tulis versi lambat yang pasti benar (misalnya memeriksa semua pasangan).
2. Buat data acak berukuran kecil.
3. Jalankan keduanya, bandingkan keluarannya.
4. Ulangi ratusan kali. Begitu ada yang berbeda, kamu punya contoh kasus
   kecil yang bisa ditelusuri dengan tangan.

Kuncinya ada pada langkah 2: **datanya harus kecil**. Perbedaan yang
ditemukan pada array berisi empat angka bisa ditelusuri dengan tangan dalam
satu menit; perbedaan pada array berisi seratus ribu angka tidak memberi
tahu apa pun.

```cpp
for (int uji = 0; uji < 1000; uji++) {
    int n = rand() % 6 + 1;                  // 1 sampai 6 elemen
    for (int i = 0; i < n; i++) a[i] = rand() % 21 - 10;   // -10 sampai 10
    if (cepat(n) != lambat(n)) {
        cerr << "beda pada n=" << n << ":";
        for (int i = 0; i < n; i++) cerr << " " << a[i];
        cerr << "\n  cepat=" << cepat(n) << " lambat=" << lambat(n) << "\n";
        break;
    }
}
```

Cara ini menemukan bug yang tidak terlihat dengan membaca kode, dan ia juga
satu-satunya cara praktis untuk menguji dugaan greedy di Bab 12. Contohnya
ada di <a class="src-link" href="../exercises/10/04-uji-banding.cpp" target="_blank" rel="noopener"><code>exercises/10/04-uji-banding.cpp</code></a>.

## Pekerjaan rumah

::: homework
Soal 1 dan 2 dikerjakan di kertas.

### Soal 1 — Tabel penelusuran

Telusuri algoritma berikut untuk `n = 5` dan buat tabelnya. Tulis nilai
setiap variabel pada tiap putaran, lalu tulis keluarannya.

```text
BACA n
a <- 0
b <- 1
UNTUK i DARI 1 SAMPAI n
    c <- a + b
    a <- b
    b <- c
CETAK a
```

### Soal 2 — Pilih algoritma

Untuk setiap batasan berikut, sebutkan bentuk kompleksitas terbesar yang
masih aman, dan satu contoh algoritma yang cocok:

a. `n ≤ 18`
b. `n ≤ 2.000`
c. `n ≤ 300.000`
d. `n ≤ 10¹²`

### Soal 3 — Perbaiki kasus tepi

Buka <a class="src-link" href="../exercises/10/homework/03-kasus-tepi.cpp" target="_blank" rel="noopener"><code>exercises/10/homework/03-kasus-tepi.cpp</code></a>. Program itu seharusnya
mencetak rata-rata bilangan **positif** dari sebuah array, tetapi gagal
untuk tiga kasus tepi: tidak ada bilangan positif sama sekali, `n = 1`,
dan data yang jumlahnya melebihi batas `int`. Temukan ketiganya, tulis
sebagai komentar, lalu perbaiki.

### Soal 4 — Hitung langkahnya

Buka <a class="src-link" href="../exercises/10/homework/04-hitung-langkah.cpp" target="_blank" rel="noopener"><code>exercises/10/homework/04-hitung-langkah.cpp</code></a>. Ada empat potongan
perulangan di dalam komentar. Untuk masing-masing, tulis jumlah langkahnya
dalam notasi O, lalu lengkapi program agar mencacah langkah sebenarnya
untuk `n = 100` dan `n = 200` — dan periksa apakah perbandingannya sesuai
dugaanmu.

### Tantangan — Penguji pembanding

Buka <a class="src-link" href="../exercises/10/homework/05-uji-banding.cpp" target="_blank" rel="noopener"><code>exercises/10/homework/05-uji-banding.cpp</code></a>. Soalnya: *cetak selisih
terbesar antara dua elemen array*. Di dalam file sudah ada dua fungsi —
satu versi lambat yang benar, satu versi cepat yang **mengandung satu bug**.
Tulis perulangan pengujinya: bangkitkan array acak kecil (`n` antara 1 dan
6, nilai −10 sampai 10), bandingkan kedua fungsi, dan cetak contoh
kasus pertama yang membuat keduanya berbeda. Lalu perbaiki bug-nya.
:::

## Ringkasan

- Menelusuri dengan tabel memeriksa **kebenaran**; menghitung langkah
  memeriksa **kecepatan**. Keduanya dikerjakan sebelum compile.
- Tabel penelusuran: satu baris per putaran, satu kolom per variabel,
  tulis nilai apa adanya, dan jangan berhenti sebelum pemeriksaan terakhir.
- Kasus tepi yang wajib: `n = 1`, semua nilai sama, semua negatif, tidak ada
  jawaban, dan nilai terbesar sesuai batasan.
- Notasi O menyembunyikan angka pengali dan menyisakan bentuk
  pertumbuhannya. Cara cepat mengenalinya: lihat apa yang terjadi kalau `n`
  digandakan.
- Perkiraan aman: 10⁸ operasi sederhana per detik. Pakai tabel batasan untuk
  memilih algoritma **sebelum** menulis kode.
- `ios::sync_with_stdio(false); cin.tie(nullptr);` mempercepat pembacaan
  masukan besar tanpa mengubah algoritma.
- Penguji pembanding dengan data acak kecil menemukan bug yang tidak
  terlihat saat membaca kode.

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](10-menelusuri-dan-menghitung-solutions.html).
