# Mini-proyek Bagian 6: Frekuensi Kata

Sebuah alat kecil yang membaca teks dan memberi tahu kata mana yang
paling sering dipakai. Proyek ini butuh setiap ide Bagian 6: pointer
yang berjalan menyusuri teks, string yang disalin ke heap, daftar yang
membesar dengan `realloc`, pemilik yang jelas untuk setiap blok, dan
pemeriksaan dengan AddressSanitizer di akhir.

## Apa yang harus dibuat

Program yang:

1. Membaca teks dari standard input, baris demi baris, sampai akhir
   input. Barisnya boleh sepanjang apa pun.
2. Memecah setiap baris menjadi **kata**: kata adalah deretan huruf.
   Angka, spasi dan tanda baca memisahkan kata. Setiap kata diubah ke
   huruf kecil, jadi `The` dan `the` dihitung sebagai kata yang sama.
3. Menghitung berapa kali setiap kata yang **berbeda** muncul.
4. Mengurutkan kata-katanya: hitungan tertinggi lebih dulu, dan kata
   dengan hitungan yang sama menurut urutan abjad.
5. Mencetak berapa kata yang dibacanya dan berapa yang berbeda, lalu 10
   kata yang paling sering beserta hitungannya.
6. Membebaskan setiap blok sebelum selesai, supaya jalannya di bawah
   AddressSanitizer berakhir tanpa laporan.

Teksnya datang dari file lewat **pengalihan input**: `<` di shell
mengirim sebuah file ke standard input program, seolah-olah diketik.
Programnya sendiri tidak membuka file apa pun (itu Bab 36). Dengan teks
contoh di folder proyek:

```bash
./word-frequency < projects/05-word-frequency/sample.txt
```

Output:

    182 words, 105 different
     1. the          29
     2. and          9
     3. in           5
     4. river        5
     5. a            4
     6. is           4
     7. market       4
     8. of           4
     9. at           3
    10. bananas      3

`in` dan `river` sama-sama muncul 5 kali, jadi keduanya tampil menurut
urutan abjad. Input yang diketik juga bisa: jalankan `./word-frequency`,
ketik beberapa baris, dan akhiri dengan Ctrl+D.

```bash
printf 'Hello hello HELLO world' | ./word-frequency
```

Output:

    4 words, 2 different
     1. hello        3
     2. world        1

Tanpa kata sama sekali, program mencetak `0 words, 0 different` dan
tidak ada yang lain.

## Susunan file

Semuanya ada di `projects/05-word-frequency/`:

    finished.c
    sample.txt
    starter.c

`sample.txt` adalah teks pendek untuk menguji. Di folder `~/c-work`-mu,
compile dan jalankan starter-nya dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o word-frequency projects/05-word-frequency/starter.c
    ./word-frequency < projects/05-word-frequency/sample.txt

Baris compile-nya memakai `-g -fsanitize=address` sejak awal (Bab 30),
jadi setiap kali menguji sekaligus memeriksa memori. Starter-nya bisa
langsung di-compile dan dijalankan: ia menghitung kata-katanya tapi
tidak menyimpan satu pun, jadi ia hanya mencetak
`182 words, 0 different`.

Bagian-bagian ini sudah selesai:

- `read_line`, dari `exercises/29/07-read-line.c`.
- `next_word`, yang mencari deretan huruf berikutnya di sebuah baris.
- `free_entries`, yang membebaskan kata-katanya dan kedua array.
- Loop pembacaan dan pencetakan di `main`.

Pekerjaannya ada di lima tempat, masing-masing ditandai `TODO`:

- `lower_copy`: salinan sebuah kata di heap, dalam huruf kecil.
- `find_word`: indeks sebuah kata di daftar, atau -1.
- `comes_before` dan `sort_entries`: urutannya.
- Di `main`: salin setiap kata, hitung atau tambahkan ke daftar, dan
  besarkan daftarnya kalau penuh; lalu urutkan.

Untuk menjalankan versi selesai, pakai perintah yang sama dengan
`finished` menggantikan `starter`.

## Bagaimana hitungannya disimpan

Belum ada struct (Bab 31), jadi sebuah kata dan hitungannya tidak bisa
menjadi satu nilai. Keduanya adalah dua **array paralel** (Bab 23),
sekarang di heap, dengan satu count dan satu kapasitas untuk keduanya:

```c
char **words = NULL;    // the different words, each a heap copy
int *counts = NULL;     // counts[i] is how often words[i] appears
size_t count = 0;       // used in both arrays
size_t capacity = 0;    // room in both arrays
```

`words[i]` dan `counts[i]` saling berpasangan. Setiap perubahan menjaga
keduanya tetap sejalan: kata baru masuk ke `words[count]` dengan
`counts[count] = 1`, dan kedua array membesar bersamaan ke kapasitas
yang sama.

**Kepemilikan.** `words` memiliki setiap string di dalamnya.
`lower_copy` mengembalikan blok baru untuk setiap kata yang dibaca.
Kalau kata itu sudah ada di daftar, salinannya tidak dibutuhkan: ia
langsung dibebaskan, dan hitungan kata yang sudah ada bertambah. Kalau
katanya baru, pointer-nya disimpan di `words`, dan sejak itu daftarlah
pemiliknya. Di akhir, `free_entries` membebaskan setiap string, lalu
kedua array.

## Petunjuk

- **`next_word`** mengembalikan pointer ke huruf pertama kata berikutnya
  dan menyimpan panjangnya lewat sebuah `size_t *`; ia mengembalikan
  `NULL` kalau baris itu tidak punya huruf lagi. Loop di `main` meminta
  kata berikutnya mulai dari `start + length`, tepat sesudah kata yang
  baru diproses. Kata itu bukan string tersendiri: ia adalah `length`
  karakter di dalam `line`, tanpa `'\0'` sesudahnya. `lower_copy` yang
  menjadikannya string.
- **`lower_copy`** adalah `copy_string` dari Bab 29 dengan dua
  perubahan: panjangnya diberikan, dan setiap karakter melewati
  `tolower`. Ingat `+ 1` dan `'\0'`.
- **`find_word`** adalah pencarian linear dari Bab 23 dengan `strcmp`,
  pada daftar pointer. Parameter `char *const words[]` menyatakan bahwa
  fungsinya tidak mengubah pointer-pointer di daftar.
- **Membesarkan dua array.** Besarkan keduanya ketika
  `count == capacity`: mulai dengan 16, lalu berlipat dua. Setiap
  `realloc` masuk ke pointer sementaranya sendiri. Kalau yang pertama
  berhasil, langsung simpan: blok lamanya mungkin sudah tidak ada.
  Kalau salah satunya gagal, bebaskan kata baru, baris dan entri-entri,
  lalu return 1. Ini dikerjakan di `main` karena fungsi yang
  membesarkan `words` akan butuh alamatnya, sebuah `char ***`; Bab 31
  membuat itu tidak perlu.
- **Urutannya.** `qsort` mengurutkan satu array, dan fungsi
  pembandingnya hanya melihat dua elemen dari array itu. Mengurutkan
  `words` dengan `qsort` akan memindahkan kata-katanya tapi membiarkan
  hitungannya di tempat semula, dan pasangannya rusak. Jadi proyek ini
  mengurutkan dengan selection sort dari Bab 23, di `sort_entries`, dan
  setiap pertukaran memindahkan sebuah kata **dan** hitungannya.
  `comes_before(words, counts, a, b)` menentukan urutannya: kalau
  hitungannya berbeda, hitungan yang lebih tinggi lebih dulu; kalau
  tidak, `strcmp(words[a], words[b]) < 0`. Ketika Bab 31 menaruh kata
  dan hitungannya dalam satu struct, `qsort` bisa mengurutkan keduanya
  bersama-sama.
- **10 teratas.** Cetak `TOP_COUNT` entri, atau lebih sedikit kalau
  kata yang berbeda lebih sedikit. `%-12s` mengisi kata sampai 12
  karakter, supaya hitungannya sejajar.
- **Loop di `main` membebaskan `line` sekali per baris**, sesudah kata
  terakhirnya diproses. `start` menunjuk ke dalam `line`, jadi `line`
  tidak boleh dibebaskan sebelum loop dalamnya selesai.

## Memeriksa dengan AddressSanitizer

Program yang sudah selesai, di-compile dengan baris di atas, mencetak
output yang sama dengan awal halaman ini, dan tidak ada yang lain:
tidak ada laporan. Itu tujuannya.

Kesalahan yang khas adalah lupa `free(word);` kalau kata itu sudah ada
di daftar. Output-nya tidak berubah. LeakSanitizer melaporkannya di
akhir:

    =================================================================
    ==194489==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 363 byte(s) in 77 object(s) allocated from:
        #0 0x7fdb4392b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x61d986f707d9 in lower_copy projects/05-word-frequency/finished.c:77
        #2 0x61d986f7100d in main projects/05-word-frequency/finished.c:155
        #3 0x7fdb4342a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #4 0x7fdb4342a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #5 0x61d986f70324 in _start (/home/budi/c-work/word-frequency+0x1324) (BuildId: 66b020334bc52ebd4ba64d255693e9cc63224a46)

    SUMMARY: AddressSanitizer: 363 byte(s) leaked in 77 allocation(s).

77 adalah 182 kata dikurangi 105 yang berbeda: satu salinan bocor untuk
setiap kata yang sudah ada di daftar. (Nomor baris di programmu sendiri
akan berbeda.)

Test juga input yang tidak biasa, semuanya di bawah ASan:

- input kosong: `./word-frequency < /dev/null` (`/dev/null` adalah file
  yang selalu kosong);
- baris tanpa huruf: `printf '123 ... !!\n' | ./word-frequency`;
- lebih dari 16 kata berbeda, supaya array-nya membesar paling tidak
  sekali (teks contohnya sudah begitu);
- satu baris yang sangat panjang, supaya `read_line` membesar.

Kalau programnya sudah selesai, build tanpa ASan untuk pemakaian
biasa:

    gcc -std=c17 -Wall -Wextra -pedantic -O2 -o word-frequency projects/05-word-frequency/finished.c

## Apa yang belum boleh kamu gunakan

- Struct (Bab 31). Satu struct per kata akan menyimpan kata dan
  hitungannya bersama-sama, dan `qsort` bisa mengurutkan array struct
  seperti itu.
- Membuka file berdasarkan nama (Bab 36), dan mengambil nama file atau
  angka 10 dari command line (Bab 37). Untuk sekarang, teksnya datang
  lewat `<`, dan angkanya adalah `TOP_COUNT`.

## Tantangan tambahan (opsional)

- Pertahankan apostrof di dalam kata, supaya `night's` menjadi satu
  kata, bukan `night` dan `s`. Apostrof dihitung sebagai bagian kata
  hanya kalau ada huruf sebelum dan sesudahnya.
- Lewati kata umum yang pendek (`the`, `and`, `a`, `of`, ...) dengan
  daftar stop word dan `find_word`.
- Cetak batang `*`, satu per kemunculan, sesudah setiap hitungan.
- Coba teks yang besar, misalnya sebuah buku yang disimpan sebagai teks
  biasa. Programnya makin lambat seiring bertambahnya kata yang
  berbeda: `find_word` menelusuri seluruh daftar untuk setiap kata.
  Ukur berapa lama dengan `time ./word-frequency < book.txt`.

Tidak satu pun dari ini wajib untuk menyelesaikan proyeknya.

## Selesai?

Kalau programnya mencetak 10 teratas yang benar untuk teks contoh dan
untuk teks-teksmu sendiri, menangani input kosong, dan berjalan di
bawah AddressSanitizer tanpa laporan, proyeknya selesai, begitu juga
Bagian 6. Lanjut ke [Bab 31 — Struct](31-structs.html), yang memulai
Bagian 7.
