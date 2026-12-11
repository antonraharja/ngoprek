# 08. Komentar dan catatan untuk dirimu sendiri — Solusi PR

File solusi `.c` ada di `exercises/08/homework/solutions/`.

## Soal 1 — Beri anotasi pada program

**Soal.** Tambahkan header dan dua komentar *mengapa* tanpa mengubah output.

**Cara berpikir.** Komentar tidak pernah mempengaruhi output, jadi ini murni
komunikasi. Header menjelaskan apa yang dilakukan file; komentar di dalam kode
menjelaskan pilihan yang mungkin dipertanyakan pembaca. Di sini pembaca mungkin
bertanya mengapa hanya ada satu pemain, mengapa tiga nyawa, dan mengapa skornya
nol.

**Solusi yang dikerjakan.**

```c
// Prints the status lines for one player at the start of a round.
// Used to check the layout of the scoreboard by eye.

#include <stdio.h>

int main(void) {
    printf("Player: Keiko\n"); // the scoreboard only tracks one player for now
    // Three lives, as in the arcade version this game copies.
    printf("Lives: 3\n");
    printf("Score: 0\n"); // the score is not carried over between rounds
    return 0;
}
```

Output, sama seperti sebelumnya:

    Player: Keiko
    Lives: 3
    Score: 0

**Kesalahan umum.**

- `// print the lives` di atas baris kedua hanya mengulangnya. Jelaskan
  *mengapa* nyawanya 3, bukan *bahwa* nyawa itu dicetak.
- Mengetik baris komentar tanpa `//`. GCC lalu membacanya sebagai kode dan file
  tidak bisa di-compile lagi.

## Soal 2 — Temukan bug dengan mengomentari

**Soal.** Matikan satu baris sehingga output-nya adalah `start` lalu `end`.

**Cara berpikir.** Jalankan programnya dan bandingkan output-nya dengan output
yang kamu inginkan. Baris tambahan di output memberi tahu `printf` mana yang
perlu dimatikan.

**Solusi yang dikerjakan.**

```c
#include <stdio.h>

int main(void) {
    printf("start\n");
    // printf("this line should not be here\n");
    printf("end\n");
    return 0;
}
```

**Kesalahan umum.**

- Menghapus baris daripada mengomentarinya. Mengomentari mempertahankannya
  kalau-kalau kamu membutuhkannya lagi.
- Mengubah file `.c` lalu menjalankan program yang lama tanpa meng-compile
  lagi. Baris tambahan itu tetap tercetak, karena programnya dibuat sebelum
  perubahan.

## Soal 3 — Matikan satu blok

**Soal.** Gunakan satu blok `/* */` untuk mematikan tiga baris di tengah.

**Cara berpikir.** Taruh `/*` di barisnya sendiri tepat di atas baris pertama
yang akan dimatikan, dan `*/` di barisnya sendiri tepat di bawah baris terakhir.
Semua di antaranya diabaikan.

**Solusi yang dikerjakan.**

```c
#include <stdio.h>

int main(void) {
    printf("first\n");
    /*
    printf("middle 1\n");
    printf("middle 2\n");
    printf("middle 3\n");
    */
    printf("last\n");
    return 0;
}
```

Output:

    first
    last

**Kesalahan umum.**

- Lupa penutup `*/`. Komentarnya lalu menelan sisa file, termasuk `return 0;`
  dan `}` penutup. GCC berhenti dengan `unterminated comment` dan tidak membuat
  program.
- Menaruh `*/` di bawah `printf("last\n");`. File-nya bisa di-compile, tapi
  `last` ikut mati.

## Soal 4 — Komentar yang berakhir terlalu cepat

**Soal.** Sebuah blok `/* */` mematikan dua baris, tapi salah satunya punya
komentar `/* */` sendiri. Buat file bisa di-compile dengan bersih dan mencetak
`first` dan `last`.

**Cara berpikir.** Compile file-nya dan baca pesan pertama:

    exercises/08/homework/04-nested-comment.c:14:27: warning: '/*' within comment [-Wcomment]

Baris 14, kolom 27 adalah `/*` dari `/* old greeting */`. Komentar blok berakhir
di `*/` pertama, jadi blok luar berakhir tepat setelah `old greeting`.
`printf("middle 2\n");` menjadi kode lagi, dan `*/` yang sendirian di baris 16
menimbulkan error. Perbaikannya adalah membuat komentar dalam tidak lagi
memakai `*/`.

**Solusi yang dikerjakan.** Ganti komentar dalamnya menjadi `//`:

```c
#include <stdio.h>

int main(void) {
    printf("first\n");
    /*
    printf("middle 1\n"); // old greeting
    printf("middle 2\n");
    */
    printf("last\n");
    return 0;
}
```

Output:

    first
    last

Jawaban lain yang juga benar: hapus baris `/*` dan `*/` luar, lalu taruh `//` di
depan masing-masing dari dua baris tengah. Dengan begitu `/* old greeting */`
boleh tetap seperti semula, karena berada di dalam komentar `//`.

**Kesalahan umum.**

- Menghapus `*/` yang sendirian di barisnya. Error-nya hilang, tapi `middle 2`
  tercetak, karena baris itu tidak berada di dalam komentar mana pun.
- Mengabaikan warning karena file tampaknya bisa di-compile setelah perbaikan
  setengah jalan. PR ini meminta tanpa warning; warning
  `'/*' within comment` berarti ada komentar yang berakhir di tempat yang tidak
  kamu duga.

## Tantangan — Mengapa, bukan apa

**Soal.** Ganti komentar yang mengulang kode dengan komentar yang berguna.

**Cara berpikir.** Untuk setiap baris, tanyakan "apakah pembaca sudah tahu ini
dari kodenya?" Kalau ya, komentarnya hanya gangguan — hapus atau berikan
alasannya.

**Solusi yang dikerjakan.** Sebelum:

```c
// Homework 08, challenge: rewrite these comments to explain WHY,
// or delete them.

#include <stdio.h>

int main(void) {
    printf("Lives: 3\n"); // print lives 3
    printf("Lives: 2\n"); // print lives 2
    puts("Game over");    // call puts
    return 0;
}
```

Sesudah:

```c
#include <stdio.h>

int main(void) {
    printf("Lives: 3\n"); // standard start; three tries per game
    printf("Lives: 2\n"); // player walked into the lava
    puts("Game over");
    return 0;
}
```

Baris `puts` kehilangan komentarnya. "Call puts" mengulang kode, dan tidak ada
hal mengejutkan yang perlu dijelaskan, jadi tanpa komentar adalah komentar yang
tepat.

**Kesalahan umum.**

- Menulis ulang setiap komentar alih-alih menghapus. Kadang komentar terbaik
  adalah tidak ada komentar — kalau kodenya jelas, diam pun tidak apa-apa.

## Selesai?

Sekarang kamu bisa meninggalkan catatan yang membantu, bukan yang mengacaukan,
dan mematikan serta menyalakan kode tanpa menghapusnya. Berikutnya adalah
**Perintah cetak**, lebih dalam tentang menampilkan sesuatu di layar.
