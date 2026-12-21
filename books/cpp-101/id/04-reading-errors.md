# 04. Membaca error compiler

Semua orang yang menulis C++ mendapat error compiler setiap hari. Yang
perlu dipelajari bukan cara menghindarinya, melainkan cara membacanya.
Contoh-contoh di `exercises/04/` sengaja dibuat rusak. Sebagian besar
tidak bisa di-compile; dua bisa di-compile tetapi tetap salah:
`04-warning.cpp` mendapat warning, dan `07-logic-error.cpp` mencetak
jawaban yang salah.

Pesan error bukan penilaian atas pekerjaanmu. Pesan itu adalah laporan
compiler tentang tempat pertama di mana teksnya tidak lagi masuk akal
baginya. Programmer berpengalaman tidak mendapat lebih sedikit pesan
karena mereka tidak pernah salah. Mereka menyelesaikannya lebih cepat
karena tahu di mana harus mencari, dan itulah yang diajarkan bab ini.

## Bentuk sebuah pesan

`exercises/04/02-misspelled.cpp` berisi salah ketik:

```cpp
#include <iostream>

int main() {
    std::cuot << "Ready.\n";
    return 0;
}
```

Compiler berkata:

    exercises/04/02-misspelled.cpp: In function ‘int main()’:
    exercises/04/02-misspelled.cpp:10:10: error: ‘cuot’ is not a member of ‘std’; did you mean ‘cout’?
       10 |     std::cuot << "Ready.\n";
          |          ^~~~
          |          cout

Baris yang penting punya bentuk ini:

    file:baris:kolom: error: apa yang salah

Jadi: baris 10 di file itu, kolom 10, dan nama `cuot` tidak dikenal. Di
bawahnya, g++ menampilkan baris itu dan menandai tempatnya dengan `^`.
Sering kali g++ juga menyarankan perbaikan, seperti di sini.

Setiap bagian pesan punya tugasnya:

| Bagian | Di sini | Arti |
|---|---|---|
| `In function 'int main()'` | baris pertama | fungsi tempat pesan-pesan berikutnya berada |
| nama file | `exercises/04/02-misspelled.cpp` | file yang mana; program yang lebih besar punya banyak file |
| nomor baris | `10` | baris yang harus dibuka di editor |
| kolom | `10` | karakter di baris itu, dihitung mulai dari 1 |
| jenis | `error` | `error`, `warning`, atau `note` |
| teks | `'cuot' is not a member of 'std'` | apa yang tidak bisa diterima compiler |
| `^~~~` | di bawah `cuot` | tempat persisnya, dan sejauh mana masalahnya |
| baris terakhir | `cout` | saran penggantinya |

Nomor baris menghitung setiap baris di file, termasuk komentar di awal
setiap contoh. Karena itulah kesalahan yang ada di baris keempat dari
kode yang ditampilkan di atas dilaporkan sebagai baris 10. Di VS Code,
nomor baris ditampilkan di kiri setiap baris, dan **Ctrl + G** melompat
ke baris berdasarkan nomornya.

**Note** adalah informasi tambahan yang menjadi bagian dari pesan di
atasnya. Note tidak pernah merupakan kesalahan dengan sendirinya. Note
sering menunjuk ke file-file milik standard library, untuk menunjukkan
di mana sesuatu didefinisikan. Kamu tidak perlu membuka file-file itu.

Versi g++ milikmu mungkin memakai kata-kata yang sedikit berbeda atau
mencetak lebih banyak note di bawahnya. Yang kamu butuhkan adalah file,
baris, dan kalimat pertamanya.

Tanda kutip di sekitar nama bergantung pada pengaturan bahasa
terminalnya. Di sistem yang diatur untuk UTF-8, seperti Ubuntu, g++
mencetak tanda kutip miring, ‘cuot’; di sistem lain ia mencetak tanda
kutip biasa, 'cuot'. Teks dan tabel di buku ini memakai tanda kutip
biasa.

::: try-this
Compile `exercises/04/02-misspelled.cpp` sendiri, pergi ke baris yang
disebutnya, perbaiki katanya, lalu compile lagi.
:::

## Error atau warning

- **Error** berarti tidak ada program yang dibuat. Kalau ada program lama
  dengan nama yang sama, `./name` menjalankan program lama itu.
- **Warning** berarti program berhasil dibuat, tetapi ada yang tampak
  salah.

Poin pertama sering membingungkan, jadi ini contoh kejadiannya. Program
yang benar di-compile sebagai `ready` lalu dijalankan. Kemudian file
yang rusak di-compile dengan nama yang sama:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o ready exercises/03/01-hello.cpp
./ready
```

Output:

    Hello, world!

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o ready exercises/04/02-misspelled.cpp
```

Output:

    exercises/04/02-misspelled.cpp: In function ‘int main()’:
    exercises/04/02-misspelled.cpp:10:10: error: ‘cuot’ is not a member of ‘std’; did you mean ‘cout’?
       10 |     std::cuot << "Ready.\n";
          |          ^~~~
          |          cout

```bash
./ready
```

Output:

    Hello, world!

`./ready` yang kedua mencetak `Hello, world!`. File yang rusak tidak
menghasilkan program, jadi program lama masih ada. Kalau kamu
melewatkan pesan error-nya, misalnya karena sudah tergulir ke atas,
kamu menguji program yang tidak berisi perubahanmu. Baca apa yang
dicetak compiler sebelum kamu menjalankan apa pun.

`exercises/04/04-warning.cpp` membuat nilai bernama `lives` dan tidak
pernah memakainya:

```cpp
#include <iostream>

int main() {
    int lives = 3;
    std::cout << "Lives: 3\n";
    return 0;
}
```

g++ memberi warning:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: warning: unused variable ‘lives’ [-Wunused-variable]
        9 |     int lives = 3;
          |         ^~~~~

Nama di dalam kurung siku adalah opsi warning itu, berguna sebagai kata
kunci pencarian. Perlakukan warning seperti error yang harus diperbaiki.
Warning biasanya benar.

Kali ini program berhasil dibuat, dan bisa dijalankan:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o warning exercises/04/04-warning.cpp
```

Output:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: warning: unused variable ‘lives’ [-Wunused-variable]
        9 |     int lives = 3;
          |         ^~~~~

```bash
./warning
```

Output:

    Lives: 3

Output-nya terlihat baik. Warning menunjuk kode yang sah menurut C++
tetapi mungkin bukan yang kamu maksud. Di sini program mencetak angka 3
sebagai teks dan mengabaikan `lives`. Kalau jumlah nyawa nanti berubah,
output-nya tidak ikut berubah. Kodenya berfungsi hari ini dan salah
besok, dan warning menunjukkan di mana letaknya.

### Kenapa buku ini menyalakan warning

Tanpa opsi `-Wall -Wextra -pedantic`, g++ hanya mencetak sedikit
warning. File yang sama, kalau di-compile tanpa opsi itu, tidak
menghasilkan pesan apa pun:

```bash
g++ -std=c++20 -o warning exercises/04/04-warning.cpp
```

Diam bukan berarti kodenya baik. Artinya tidak ada yang memeriksa.
Karena itulah setiap perintah compile di buku ini memuat ketiga opsi
itu, dan karena itu juga tombol play VS Code, dengan pengaturannya
sendiri, tidak dipakai.

Opsi `-Werror` melangkah lebih jauh: opsi ini mengubah setiap warning
menjadi error, jadi tidak ada program yang dibuat sampai warning-nya
diperbaiki.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -Werror -o warning exercises/04/04-warning.cpp
```

Output:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: error: unused variable ‘lives’ [-Werror=unused-variable]
        9 |     int lives = 3;
          |         ^~~~~
    cc1plus: all warnings being treated as errors

Buku ini tidak memakai `-Werror`, karena beberapa contoh sengaja
menampilkan warning. Kamu bisa menambahkannya ke perintahmu sendiri
untuk memastikan tidak ada warning yang terlewat.

## Kesalahannya bisa ada di atas baris itu

`exercises/04/01-missing-semicolon.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Loading...\n"
    std::cout << "Ready.\n";
    return 0;
}
```

Compiler berkata:

    exercises/04/01-missing-semicolon.cpp: In function ‘int main()’:
    exercises/04/01-missing-semicolon.cpp:10:32: error: expected ‘;’ before ‘std’
       10 |     std::cout << "Loading...\n"
          |                                ^
          |                                ;
       11 |     std::cout << "Ready.\n";
          |     ~~~

Di sini g++ menunjuk akhir baris yang membutuhkan `;`. Kesalahan lain,
seperti `}` yang kurang, baru ketahuan jauh setelahnya, kadang di baris
terakhir file. Kalau baris yang disebut tampak benar, periksa baris-baris
di atasnya.

Untuk melihat sebabnya, ingat bahwa akhir baris tidak berarti apa-apa
bagi compiler. Tanpa titik koma, compiler membaca kedua baris itu
sebagai satu pernyataan panjang:

    std::cout << "Loading...\n" std::cout << "Ready.\n";

Compiler baru tahu ada yang salah saat sampai di `std` yang kedua,
karena di situ nama tidak boleh mengikuti string. Tempat compiler
menyadari masalahnya sering ada setelah tempat kamu membuat
kesalahannya. g++ pintar menebak bahwa ada `;` yang kurang, jadi g++
menunjuk balik ke akhir baris sebelumnya, tetapi tidak semua kesalahan
bisa dilacak balik seperti itu.

### Kurung kurawal yang kurang

`exercises/04/06-missing-brace.cpp` tidak punya `}` yang menutup
`main`:

```cpp
#include <iostream>

int main() {
    std::cout << "Loading...\n";
    std::cout << "Ready.\n";
    return 0;
```

Compiler berkata:

    exercises/04/06-missing-brace.cpp: In function ‘int main()’:
    exercises/04/06-missing-brace.cpp:12:14: error: expected ‘}’ at end of input
       12 |     return 0;
          |              ^
    exercises/04/06-missing-brace.cpp:9:12: note: to match this ‘{’
        9 | int main() {
          |            ^

"At end of input" berarti compiler sampai di akhir file selagi masih
menunggu `}`. Compiler tidak bisa tahu di mana kamu bermaksud
menaruhnya, jadi compiler melaporkan baris terakhir yang dibacanya.
Note di bawah error itu lebih membantu: note itu menunjukkan `{` yang
tidak pernah ditutup. Ikuti kurung kurawal itu ke bawah dan cari di
mana bloknya seharusnya berakhir.

Di file yang panjang, `}` yang hilang bisa jauh di atas akhir file.
Menjaga indentasi empat spasi untuk kode di dalam setiap pasang kurung
kurawal membuatnya mudah ditemukan: baris tempat indentasinya kembali
ke kiri adalah tempat seharusnya ada `}`. VS Code juga menyorot
pasangan kurung kurawal saat kursor berada di sebelahnya.

## Include yang kurang

`exercises/04/03-missing-include.cpp` tidak punya `#include <iostream>`:

```cpp
int main() {
    std::cout << "Ready.\n";
    return 0;
}
```

Compiler berkata:

    exercises/04/03-missing-include.cpp: In function ‘int main()’:
    exercises/04/03-missing-include.cpp:8:10: error: ‘cout’ is not a member of ‘std’
        8 |     std::cout << "Ready.\n";
          |          ^~~~
    exercises/04/03-missing-include.cpp:1:1: note: ‘std::cout’ is defined in header ‘<iostream>’; this is probably fixable by adding ‘#include <iostream>’
      +++ |+#include <iostream>
        1 | // Chapter 04 example: a missing #include. This file does not compile,

Note-nya memberi tahu baris mana yang harus ditambahkan. Ingat pesan
ini. Kamu akan melihatnya setiap kali memakai alat dari library dan lupa
header-nya.

Baris `+++ |+#include <iostream>` adalah saran perubahan. `+` berarti
"tambahkan baris ini", dan baris bernomor di bawahnya, baris 1,
menunjukkan tempatnya: sebelum baris pertama file. Tambahkan `#include`
itu di bagian atas file, di atas `int main()`.

## Satu kesalahan, banyak pesan

`exercises/04/05-missing-open-quote.cpp` lupa tanda kutip pembuka
sebuah string:

```cpp
#include <iostream>

int main() {
    std::cout << Ready.\n";
    return 0;
}
```

Compiler berkata:

    exercises/04/05-missing-open-quote.cpp:10:24: error: stray ‘\’ in program
       10 |     std::cout << Ready.\n";
          |                        ^
    exercises/04/05-missing-open-quote.cpp:10:26: warning: missing terminating " character
       10 |     std::cout << Ready.\n";
          |                          ^
    exercises/04/05-missing-open-quote.cpp:10:26: error: missing terminating " character
       10 |     std::cout << Ready.\n";
          |                          ^~
    exercises/04/05-missing-open-quote.cpp: In function ‘int main()’:
    exercises/04/05-missing-open-quote.cpp:10:18: error: ‘Ready’ was not declared in this scope
       10 |     std::cout << Ready.\n";
          |                  ^~~~~

Ada satu kesalahan dan empat pesan, dan tidak satu pun yang berkata
"tanda kutip di awal string kurang". Setiap pesan menjelaskan satu
akibat:

| Pesan | Yang dilihat compiler |
|---|---|
| `stray '\' in program` | backslash di luar string, tempat backslash tidak berarti apa-apa |
| `missing terminating " character` | `"` yang memulai string tanpa `"` penutup di baris itu |
| `'Ready' was not declared in this scope` | `Ready` di luar tanda kutip, jadi dianggap nama, dan nama itu tidak ada |

Semua pesan menunjuk baris 10. Kalau beberapa pesan menyebut baris yang
sama, biasanya penyebabnya satu. Lihat seluruh baris itu, temukan
kesalahannya, lalu compile lagi. Sering kali semua pesan itu hilang
bersamaan.

Pesan-pesannya juga tidak selalu urut sesuai kolom. g++ membaca teks
baris itu sebelum memeriksa arti nama-namanya, jadi masalah dengan
karakter (backslash, tanda kutip) muncul lebih dulu, dan nama yang
tidak dikenal muncul terakhir.

### Tanda kutip miring

Kode yang disalin dari pengolah kata, chat, atau PDF sering berisi
tanda kutip miring, `“` dan `”`, sebagai ganti `"` yang lurus.
Tampilannya di layar hampir sama, tetapi bagi compiler itu sama sekali
bukan tanda kutip. `exercises/04/08-curly-quotes.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << “Ready.\n”;
    return 0;
}
```

Compiler berkata:

    exercises/04/08-curly-quotes.cpp:10:18: error: extended character “ is not valid in an identifier
       10 |     std::cout << “Ready.\n”;
          |                  ^
    exercises/04/08-curly-quotes.cpp:10:25: error: stray ‘\’ in program
       10 |     std::cout << “Ready.\n”;
          |                         ^
    exercises/04/08-curly-quotes.cpp:10:26: error: extended character ” is not valid in an identifier
       10 |     std::cout << “Ready.\n”;
          |                          ^
    exercises/04/08-curly-quotes.cpp: In function ‘int main()’:
    exercises/04/08-curly-quotes.cpp:10:18: error: ‘“Ready’ was not declared in this scope
       10 |     std::cout << “Ready.\n”;
          |                  ^~~~~~

g++ tidak melihat string di sini. Ia menganggap `“Ready` sebuah nama,
dan karena itu pesan terakhir menyebutnya belum dideklarasikan.
Perbaikannya: hapus setiap tanda kutip miring dan ketik ulang `"` di VS
Code. Kalau yang disalin banyak baris, cari `“` dan `”` dengan
**Ctrl + F**.

## Cara kerja yang berhasil

1. **Gulir ke atas sampai error pertama.** Satu kesalahan bisa
   menyebabkan banyak pesan. Pesan-pesan berikutnya sering hanya efek
   samping.
2. **Baca file, baris, dan pesannya.** Pergi ke baris itu.
3. **Perbaiki satu hal itu dan compile lagi.**
4. Ulangi.

Kalau kamu tidak bisa melihat kesalahannya, cari pesan itu di internet
tanpa nama file dan nama variabelmu sendiri.

Misalnya, untuk pesan tentang `cuot` di awal bab ini, cari
`is not a member of std`. Nama file, nomor baris, dan nama `cuot` hanya
milikmu, dan tidak ada pesan orang lain yang memuatnya. Sisa pesannya
sama untuk semua orang.

| Pesan memuat | Penyebab yang umum |
|---|---|
| `expected ';'` | titik koma kurang |
| `was not declared in this scope` | nama salah ketik, atau belum dibuat sebelum baris ini |
| `is not a member of 'std'` | salah ketik, atau `#include` yang kurang |
| `missing terminating " character` | string tanpa tanda kutip penutup |
| `expected '}' at end of input` | kurung kurawal penutup kurang |
| `stray '\' in program` | backslash di luar string, sering karena tanda kutip pembuka kurang |
| `expected primary-expression before` | ada yang kurang sebelum simbol yang disebutkan, sering nilai sebelum `<<` |
| `extended character “ is not valid in an identifier` | tanda kutip miring dari kode yang disalin; ketik ulang `"` |
| `undefined reference to` | tanpa nomor baris: linker tidak menemukan salah satu bagian program, misalnya `main` |

Sebagian besar kesalahan awal adalah salah satu dari ini. Setelah
beberapa minggu kamu mengenali pesannya sebelum selesai membacanya.

Baris terakhir datang dari langkah yang lain. Membuat program terdiri
dari dua langkah, dan `g++` menjalankan keduanya. Pertama **compiler**
mengubah source file-mu menjadi kode mesin; semua pesan lain di bab ini
datang dari compiler, lengkap dengan file dan nomor baris. Lalu
**linker** menggabungkan kode mesin itu dengan kode standard library
menjadi satu program. Pesan linker tidak punya nomor baris dari kodemu
dan diakhiri `collect2: error: ld returned 1 exit status` (`ld` adalah
linker-nya). Pesan linker pertama yang kemungkinan kamu temui adalah
`undefined reference to 'main'`: file-nya berhasil di-compile, tetapi
tidak punya fungsi bernama `main`, misalnya karena tertulis `Main`.
Tantangan di PR menunjukkannya. Bab 20 membahas linker lagi saat
program terdiri dari beberapa file.

::: try-this
Ambil `exercises/03/01-hello.cpp`, buat salah satu kesalahan di tabel
dengan sengaja, compile, lalu periksa apakah kamu mendapat pesan yang
diperkirakan tabel itu. Lalu batalkan perubahannya.
:::

## Saat bisa di-compile tetapi tetap salah

Compiler memeriksa apakah kodenya mengikuti aturan C++. Compiler tidak
bisa tahu apa yang kamu inginkan. Program yang bisa di-compile tetapi
memberi jawaban salah punya **kesalahan logika**, atau **bug**. Untuk yang
seperti itu, pakai penelusuran dari Bab 1, atau cetak nilai-nilainya di
sepanjang jalan untuk melihat di mana mulai salah.

`exercises/04/07-logic-error.cpp` ter-compile tanpa warning:

```cpp
#include <iostream>

int main() {
    // A minute has 60 seconds.
    std::cout << "Seconds in 3 minutes: " << 3 + 60 << "\n";
    return 0;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o logic-error exercises/04/07-logic-error.cpp
./logic-error
```

Output:

    Seconds in 3 minutes: 63

Tiga menit itu 180 detik, bukan 63. Komentarnya bahkan menyebutkan
berapa detik dalam satu menit, tetapi kodenya menjumlahkan, bukan
mengalikan. C++ menulis perkalian sebagai `*`, jadi baris itu
seharusnya memakai `3 * 60`. `+` dan `*` sama-sama C++ yang benar, jadi
compiler tidak punya apa pun untuk dilaporkan.

Kamu hanya bisa menemukan kesalahan logika kalau kamu tahu jawaban yang
benar. Karena itulah kamu sebaiknya menghitung contoh kecil dengan
tangan sebelum menjalankan program, lalu membandingkannya. "Programnya
mencetak sebuah angka" bukan test. "Programnya mencetak 180, dan aku
mengharapkan 180" adalah test.

| | Error compiler | Warning | Kesalahan logika |
|---|---|---|---|
| Ditemukan oleh | compiler | compiler, dengan `-Wall -Wextra -pedantic` | kamu, dengan memeriksa output |
| Program dibuat? | tidak | ya | ya |
| Pesan | file, baris, penjelasan | file, baris, penjelasan | tidak ada |
| Cara memperbaiki | baca pesan pertama | baca pesannya, ubah kodenya | telusuri programnya, cetak nilai-nilainya |

## PR

::: homework
### Soal 1 — Perbaiki satu

Compile `exercises/04/homework/01-fix-one.cpp`. File itu punya satu
kesalahan. Baca pesan pertamanya (di sini sebuah warning, diikuti error dengan
teks yang sama), perbaiki kesalahannya, lalu jalankan programnya.

### Soal 2 — Perbaiki tiga

`exercises/04/homework/02-fix-three.cpp` punya tiga kesalahan. Perbaiki
satu per satu dan compile setelah setiap perbaikan.

### Soal 3 — Output yang salah

`exercises/04/homework/03-wrong-output.cpp` bisa di-compile tanpa warning,
tetapi baris terakhirnya seharusnya `Total: 9`. Jalankan, jelaskan apa
yang dicetaknya, dan perbaiki.

### Tantangan — Rusakkan

`exercises/04/homework/04-break-it.cpp` sudah benar. Rusakkan dengan empat
cara berbeda, satu per satu. Untuk setiap cara, catat pesan pertamanya.
Coba: menghapus `int`, menghapus `{` pertama, menulis `Main` alih-alih
`main`, dan menghapus `std::`.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](04-reading-errors-solutions.html).
