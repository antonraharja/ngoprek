# 08. Komentar dan catatan untuk dirimu sendiri

Kamu sudah mengenal komentar sebentar di Bab 07: teks yang diabaikan compiler.
Komentar memungkinkanmu meninggalkan catatan untuk programmer yang paling pelupa
yang pernah kamu kenal — dirimu sendiri, minggu depan. Komentar yang baik
mengubah dinding kode menjadi sesuatu yang bisa kamu baca kembali.

Seperti di Bab 07, contoh pendek hanya menampilkan baris yang masuk ke dalam
`main`.

## Dua jenis komentar

Sebuah **komentar satu baris** dimulai dengan `//`. Semua dari sana hingga
akhir baris diabaikan:

```c
// This whole line is a note for a human.
printf("Hi\n"); // A note can also sit after some code.
```

Untuk **blok catatan multi-baris**, gunakan beberapa baris `//` berturut-turut,
atau gunakan **komentar blok**. Komentar blok dimulai dengan `/*` dan diakhiri
dengan `*/`, dan compiler mengabaikan semua yang ada di antaranya, sepanjang
apa pun barisnya:

```c
/*
    This is a longer note. It can run for several lines.
    The compiler ignores all of it.
*/
printf("Still runs.\n");
```

Komentar blok juga bisa berada di dalam satu baris:

```c
printf("Hi\n"); /* a short note */
```

Gunakan `//` untuk catatan pendek dan untuk mematikan satu baris kode. Gunakan
blok `/* */` untuk paragraf di bagian atas file atau penjelasan yang lebih
panjang.

::: note
`/* */` adalah yang lebih tua di antara keduanya. Itu satu-satunya jenis
komentar di standar C pertama, tahun 1989, jadi kamu akan melihatnya di
mana-mana dalam kode C lama. `//` ditambahkan tahun 1999. Keduanya bagian dari
C17 standar dan buku ini memakai keduanya.
:::

::: try-this
Buka `exercises/08/01-comment-styles.c`. File ini punya tiga panggilan
`printf`. Tambahkan komentar `//` satu baris di atas yang pertama, komentar di
akhir baris setelah yang kedua, dan blok `/* */` di bagian atas yang menjelaskan
file ini. Compile dan jalankan — output-nya tidak boleh berubah.
:::

## Komentar tidak ikut di-compile

GCC membuang setiap komentar sebelum meng-compile sisanya. Komentar tidak pernah
masuk ke executable, jadi program dengan seratus baris komentar sama cepat dan sama
besarnya dengan program yang sama tanpa komentar. Menulis komentar yang berguna
tidak ada ruginya.

Satu tempat di mana `//` dan `/*` **bukan** komentar: di dalam string. Di sana
keduanya hanya karakter biasa, dan ikut dicetak:

```c
printf("Visit https://ngoprek.org /* not a comment */\n");
```

Output:

    Visit https://ngoprek.org /* not a comment */

## Komentar *mengapa*, bukan *apa*

Kesalahan paling umum pada pemula adalah komentar yang hanya mengulang
kode:

```c
printf("Score: 0\n");  // print the score, 0
printf("Bonus: 10\n"); // print the bonus, 10
```

Komentar seperti itu tidak menambah apa-apa — kodenya sudah mengatakan *apa*
yang dilakukannya. Komentar yang berguna menjelaskan *mengapa*, atau memperingatkan
tentang sesuatu yang mengejutkan:

```c
printf("Score: 0\n");  // players always start a round on zero
printf("Bonus: 10\n"); // bonus for finishing under par
```

Aturan yang bagus: kalau komentar dan kode mengatakan hal yang sama, hapus
komentarnya. Simpan untuk *mengapa*, *jebakan*, dan *hal yang tidak jelas*.

## Mengomentari kode

Komentar punya pekerjaan kedua: mematikan kode tanpa menghapusnya — salah satu
trik debugging paling berguna.

Misalkan sebuah program berperilaku salah dan kamu mencurigai satu baris.
Taruh `//` di depannya, lalu compile dan jalankan lagi:

```c
printf("Step 1\n");
// printf("Step 2\n");
printf("Step 3\n");
```

Sekarang "Step 2" tidak pernah dicetak. Kalau masalahnya hilang, kamu menemukan
pelakunya. Untuk mengaktifkan kembali baris tersebut, hapus `//` — lebih cepat
dan lebih aman daripada menghapus dan mengetik ulang nanti.

Di VS Code, **Ctrl + /** menambahkan `//` di awal baris saat ini, atau di awal
setiap baris yang dipilih. Tekan lagi untuk menghapusnya.

Untuk mematikan seluruh blok, taruh `//` di depan setiap baris, atau bungkus
dengan blok `/* */`:

```c
/*
printf("These three\n");
printf("lines are\n");
printf("all switched off\n");
*/
printf("Only this line runs.\n");
```

Kalau kamu lupa penutup `*/`, komentarnya berlanjut sampai akhir file dan ikut
menelan sisa `main`. GCC berhenti dengan `error: unterminated comment` dan
menunjuk ke `/*` yang tidak pernah ditutup. Simpan penutup `*/` di barisnya
sendiri, supaya mudah terlihat.

## Komentar blok tidak bisa bersarang

Komentar blok berakhir di `*/` **pertama** setelah `/*`-nya. `/*` apa pun di
dalamnya hanya dianggap teks yang diabaikan. Jadi komentar blok tidak bisa berisi
komentar blok lain. Ini sering menjebak saat mengomentari kode yang sudah punya
catatan `/* */` di dalamnya:

```c
printf("first\n");
/*
printf("middle 1\n"); /* old greeting */
printf("middle 2\n");
*/
printf("last\n");
```

Komentar luar dimulai di `/*` pada baris setelah `first`. Komentar itu berakhir
di `*/` setelah `old greeting`, bukan di `*/` yang ada di barisnya sendiri. Jadi
`printf("middle 2\n");` menjadi kode lagi, dan `*/` yang sendirian di bawahnya
juga menjadi kode. Taruh baris-baris ini di dalam `main` pada file bernama
`nested.c`, dengan `#include <stdio.h>` dan `return 0;` di sekitarnya, dan GCC
mencetak:

    nested.c: In function 'main':
    nested.c:6:27: warning: '/*' within comment [-Wcomment]
        6 |     printf("middle 1\n"); /* old greeting */
    nested.c:8:6: error: expected expression before '/' token
        8 |     */
          |      ^

Warning-nya adalah baris yang berguna. `-Wall` menyalakannya, dan warning itu
menunjuk tepat ke `/*` yang menjadi biang masalah. Error-nya berasal dari `*/`
nyasar yang sekarang berada di luar komentar.

Dua jalan keluar:

- Ganti komentar dalamnya menjadi `//`. Komentar `//` boleh berada di dalam blok
  `/* */` tanpa masalah.
- Komentari baris-barisnya dengan `//`, bukan `/* */`. Pilih barisnya di VS Code
  dan tekan **Ctrl + /**.

Kebanyakan programmer C menulis `//` untuk catatan di dalam kode, supaya `/* */`
tetap bebas dipakai untuk mematikan blok.

## Mengomentari baris yang salah

Komentar bisa mematikan baris apa pun, termasuk bingkainya. Misalkan `hello.c`
di folder `c-work` kamu baris `#include`-nya dikomentari:

```c
// #include <stdio.h>

int main(void) {
    printf("Hi\n");
    return 0;
}
```

Compile, dan GCC menjawab:

    hello.c: In function 'main':
    hello.c:4:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
        4 |     printf("Hi\n");
          |     ^~~~~~
    hello.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
      +++ |+#include <stdio.h>
        1 | // #include <stdio.h>

Error-nya menunjuk ke baris 4, yaitu `printf`, bukan ke komentar di baris 1.
Tanpa `#include`, GCC belum pernah mendengar tentang `printf`. `note` di bawahnya
menyebutkan apa yang kurang, dan baris `+++` bahkan menunjukkan baris yang
disarankan GCC untuk ditambahkan. (Setelah ini GCC juga mencetak sebuah warning
tentang `printf`; penyebabnya sama.)

Jadi kalau mengomentari sebuah baris menimbulkan error di tempat lain, cari
sesuatu yang tadinya disediakan oleh baris yang dikomentari itu.

## Header untuk setiap file

Kebiasaan yang layak dibangun: mulai setiap file dengan blok komentar pendek
yang menjelaskan untuk apa file itu. Dirimu di masa depan akan berterima kasih
kepada dirimu sekarang.

```c
/*
Greeting program.
Asks for nothing; just prints a friendly welcome banner.
Written while learning Chapter 08.
*/

#include <stdio.h>

int main(void) {
    printf("Welcome!\n");
    return 0;
}
```

## PR

File PR ada di `exercises/08/homework/`. Setiap file harus tetap bisa
di-compile tanpa error atau warning setelah kamu ubah, dan setiap file harus
tetap menyalakan `#include <stdio.h>` dan `return 0;`-nya.

::: homework
### Soal 1 — Beri anotasi pada program

Buka `exercises/08/homework/01-annotate.c`. File ini punya beberapa baris kode
yang berfungsi tanpa komentar. Tambahkan header `/* */` atau `//` yang
menjelaskan apa yang dilakukan file, ditambah minimal dua komentar `//` satu
baris yang menjelaskan *mengapa* sebuah baris ada di sana (bukan *apa* yang
dilakukannya). Output tidak boleh berubah.

### Soal 2 — Temukan bug dengan mengomentari

Buka `exercises/08/homework/02-comment-out.c`. Salah satu baris `printf`-nya
menghasilkan output yang seharusnya tidak ada. Komentari tepat satu baris
sehingga program hanya mencetak:

    start
    end

Lakukan dengan menambahkan `//`, bukan dengan menghapus barisnya.

### Soal 3 — Matikan satu blok

Buka `exercises/08/homework/03-block-off.c`. Dengan satu komentar blok `/* */`,
matikan tiga baris `printf` di tengah sehingga hanya baris pertama dan terakhir
yang dicetak. Compile dan jalankan untuk memastikannya.

### Soal 4 — Komentar yang berakhir terlalu cepat

Buka `exercises/08/homework/04-nested-comment.c`. File ini tidak bisa
di-compile: seseorang mematikan dua baris dengan blok `/* */`, tapi salah satu
baris itu sudah punya komentar `/* */` sendiri. Perbaiki supaya file bisa
di-compile tanpa error atau warning dan hanya mencetak:

    first
    last

Kedua baris tengah tetap ada di file, dalam keadaan mati.

### Tantangan — Mengapa, bukan apa

Buka `exercises/08/homework/05-why-not-what.c`. File ini penuh komentar tidak
berguna yang hanya mengulang kode. Tulis ulang masing-masing supaya menjelaskan
*mengapa* baris itu ada, atau hapus kalau tidak ada hal berguna yang bisa
dikatakan. Usahakan komentar yang lebih sedikit tapi lebih baik.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](08-comments-solutions.html).
