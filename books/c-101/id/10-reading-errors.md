# 10. Membaca error dan warning compiler

Saat sebuah program salah, GCC tidak diam saja. GCC mencetak **pesan error**
dan menolak membuat programnya. Pemula melihat teks itu sebagai kebisingan yang
menakutkan dan mulai mengubah hal-hal secara acak. Tapi itu bukan kebisingan:
GCC memberitahumu baris mana yang harus dilihat, mengutip baris itu, menunjuk
tempatnya, dan sering kali menyarankan perbaikannya. Bab ini mengajarkan cara
membacanya.

## Compile terjadi sebelum program dijalankan

GCC memeriksa kodemu saat **compile**, sebelum bagian mana pun dari kodemu
berjalan. Kalau GCC menemukan error, file `.exe` sama sekali tidak dibuat.
Itulah sebabnya program dengan satu kesalahan di baris terakhirnya tidak
mencetak apa pun, bahkan output dari baris-baris di atasnya: tidak ada program
baru yang bisa dijalankan.

::: warn
Kalau `hello.exe` lama dari compile sebelumnya yang berhasil masih ada di
folder, `.\hello.exe` menjalankan versi lama itu. Setelah compile gagal, jangan
jalankan programnya. Perbaiki error-nya, compile lagi, dan jalankan hanya
setelah GCC selesai tanpa error.
:::

## Bentuk sebuah pesan

Untuk setiap contoh di bab ini, bayangkan file-nya adalah `hello.c`, yang
di-compile dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o hello hello.c

Ini `hello.c` dengan titik koma yang hilang setelah baris `printf`:

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n")
    return 0;
}
```

GCC mencetak:

    hello.c: In function 'main':
    hello.c:4:30: error: expected ';' before 'return'
        4 |     printf("Hello, World!\n")
          |                              ^
          |                              ;
        5 |     return 0;
          |     ~~~~~~

Baca dari atas:

1. **`hello.c: In function 'main':`** menyebutkan di fungsi mana masalahnya.
   Untuk sekarang semua kodemu ada di `main`, jadi baris ini belum banyak
   membantu.
2. **`hello.c:4:30:`** adalah file, **baris**, dan **kolom**: baris 4, 30
   karakter dari kiri. Lihat di situ dulu. Selalu.
3. **`error:`** adalah jenis pesannya. Bisa `error`, `warning`, atau `note`;
   bagian berikutnya menjelaskan bedanya.
4. **`expected ';' before 'return'`** adalah deskripsi masalahnya.
5. **Kode yang dikutip.** Tidak seperti sebagian compiler lain, GCC menyalin
   barisnya ke dalam pesan, dengan nomor baris di sebelah kiri. Tanda `^` di
   bawahnya menunjuk kolomnya. `~~~~~~` menggarisbawahi potongan kode yang
   berkaitan.
6. **Petunjuk perbaikan** (*fix-it hint*). Kalau GCC tahu perbaikannya, GCC
   mencetaknya di bawah tanda `^`. Di sini `;` di bawah `^` berarti "sisipkan
   `;` di sini".

Di terminal, GCC mencetak pesan-pesan ini berwarna: error merah, warning ungu,
note biru muda. Teksnya tetap sama.

::: note
GCC mencetak nama file sesuai yang kamu ketik di perintah compile. Baris
`// Compile:` di bagian atas setiap file latihan meng-compile file itu dari
folder `c-work`, dengan path seperti `exercises/10/01-three-bugs.c`, jadi pesan
untuk file latihan diawali path itu:
`exercises/10/01-three-bugs.c:13:24: error: ...`.
:::

## Error, warning, dan note

- **Error** berarti GCC tidak bisa membuat programnya. Tidak ada `.exe` yang
  dibuat.
- **Warning** berarti kodenya C yang valid, jadi GCC membuat programnya, tapi
  kodenya terlihat seperti kesalahan. File `.exe` dibuat, dan program itu bisa
  mencetak nilai yang salah atau berhenti.
- **Note** menambahkan detail untuk error atau warning tepat di atasnya,
  misalnya di mana bagian yang hilang harus ditaruh. Note tidak pernah menjadi
  masalah dengan sendirinya.

Opsi di perintah compile menentukan seberapa banyak GCC memeriksa:

- `-Wall` menyalakan warning yang umum. Meskipun namanya begitu, tidak
  semuanya.
- `-Wextra` menambahkan warning lain yang tidak dinyalakan `-Wall`.
- `-pedantic` memberi warning untuk kode yang bukan C standar, bersama
  `-std=c17`, yang memilih versi standar tahun 2017.

Tanpa opsi-opsi ini, GCC diam saja terhadap banyak bug nyata dan programnya
berjalan dengan salah. Dengan opsi-opsi ini, GCC menunjuk barisnya sebelum
kamu sempat menjalankan program. Buku ini memperlakukan warning sama seperti
error: setiap contoh di-compile dengan **nol** warning, dan programmu juga
sebaiknya begitu.

## Tujuh pesan yang benar-benar akan kamu temui

Ketujuh pesan ini mencakup sebagian besar kesalahan awal. Belajar mengenalinya
dari pandangan pertama.

### expected ';' before ...

Kamu lupa titik koma. Itulah contoh di atas. GCC baru menyadari `;` yang
hilang saat sampai di hal berikutnya, di sini `return` di baris 5. Pesannya
menyebut hal berikutnya itu, `before 'return'`, tapi menunjuk ke ujung baris 4,
tempat `;` seharusnya berada. Perbaikan: tambahkan `;` di ujung baris 4.

### missing terminating " character

Kamu lupa tanda kutip penutup.

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n);
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:4:12: warning: missing terminating " character
        4 |     printf("Hello, World!\n);
          |            ^
    hello.c:4:12: error: missing terminating " character
        4 |     printf("Hello, World!\n);
          |            ^~~~~~~~~~~~~~~~~~
    hello.c:5:5: error: expected expression before 'return'
        5 |     return 0;
          |     ^~~~~~
    hello.c:5:14: error: expected ';' before '}' token
        5 |     return 0;
          |              ^
          |              ;
        6 | }
          | ~

Empat pesan, satu kesalahan. GCC menemukan `"` pembuka di kolom 12 dan sampai
di ujung baris tanpa menemukan penutupnya; `~~~` menggarisbawahi semua yang
GCC coba baca sebagai string. Tanda `)` dan `;` ikut tertelan ke dalam string
yang rusak itu, jadi pesan-pesan tentang baris 5 adalah kebingungan GCC
setelahnya. Perbaiki yang pertama, tambahkan `"` sebelum `)`, dan pesan-pesan
lainnya hilang.

### implicit declaration of function '...'

Kamu salah mengeja nama fungsi.

```c
#include <stdio.h>

int main(void) {
    prinft("Hello, World!\n");
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:4:5: error: implicit declaration of function 'prinft'; did you mean 'printf'? [-Wimplicit-function-declaration]
        4 |     prinft("Hello, World!\n");
          |     ^~~~~~
          |     printf

GCC sedang berkata: *kamu memanggil fungsi bernama `prinft`, dan tidak ada yang
memberitahuku bahwa fungsi itu ada.* Nama di dalam tanda kutip adalah kata yang
salah eja, dan GCC menyarankan nama asli yang paling mirip, baik di pesannya
maupun sebagai petunjuk perbaikan di bawah tanda `^`. Perbaikan: eja `printf`.

`[-Wimplicit-function-declaration]` di ujung adalah nama pemeriksaan yang
menghasilkan pesan ini. C versi lama membolehkan pemanggilan fungsi yang tidak
dikenal, jadi awalnya ini hanya warning; GCC 14 dan yang lebih baru
memperlakukannya sebagai error.

::: note
Dengan GCC 13 atau yang lebih lama, kesalahan yang sama mencetak `warning:`,
lalu gagal di tahap link (lihat pesan terakhir di bagian ini) dengan
``undefined reference to `prinft'``. Bagaimanapun, perbaikannya adalah ejaannya.
:::

### implicit declaration of function 'printf'

Kamu tidak menulis `#include <stdio.h>`.

```c
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:2:5: error: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
        2 |     printf("Hello, World!\n");
          |     ^~~~~~
    hello.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
      +++ |+#include <stdio.h>
        1 | int main(void) {
    hello.c:2:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]
        2 |     printf("Hello, World!\n");
          |     ^~~~~~
    hello.c:2:5: note: include '<stdio.h>' or provide a declaration of 'printf'

Error yang sama dengan salah eja, tapi sekarang namanya dieja dengan benar.
Kalau namanya benar dan GCC tetap tidak mengenalnya, baris `#include` yang
memperkenalkannya hilang. Note-nya mengatakan itu secara langsung, dan baris
`+++ |+` menunjukkan baris yang perlu ditambahkan di bagian atas file. `printf`
dan `puts` berasal dari `<stdio.h>`; bab-bab berikutnya menambahkan header
lain.

### expected declaration or statement at end of input

Ada kurung kurawal penutup yang hilang.

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n");
    return 0;
```

    hello.c: In function 'main':
    hello.c:5:5: error: expected declaration or statement at end of input
        5 |     return 0;
          |     ^~~~~~

"End of input" berarti akhir file. GCC sampai di sana saat `main` masih
terbuka, menunggu `}`-nya. Baris yang disebut hanyalah baris terakhir di file,
bukan tempat kesalahannya. Perbaikan: tambahkan `}` yang hilang.

Kelebihan satu kurung kurawal memberi pesan yang berbeda:

```c
#include <stdio.h>

int main(void) {
    printf("Hello, World!\n");
    return 0;
}
}
```

    hello.c:7:1: error: expected identifier or '(' before '}' token
        7 | }
          | ^

Setelah `}` pertama menutup `main`, GCC menunggu sesuatu yang baru dimulai, dan
`}` yang sendirian tidak bisa memulai apa pun. Perbaikan: hapus kurung kurawal
yang berlebih. Di kedua kasus, hitung `{` dan `}`: jumlahnya harus sama.

### format '%d' expects argument of type 'int', but ...

Penandanya tidak cocok dengan nilainya. Yang ini adalah **warning**:

```c
#include <stdio.h>

int main(void) {
    printf("Level %d\n", "7");
    return 0;
}
```

    hello.c: In function 'main':
    hello.c:4:20: warning: format '%d' expects argument of type 'int', but argument 2 has type 'char *' [-Wformat=]
        4 |     printf("Level %d\n", "7");
          |                   ~^     ~~~
          |                    |     |
          |                    int   char *
          |                   %s

`%d` menginginkan bilangan bulat (`int`), tapi nilainya adalah string `"7"`
(`char *` adalah cara GCC menulis "string" di sini; Bagian 6 menjelaskan
alasannya). Gambar di bawah kode memberi label tipe di setiap sisi, dan `%s` di
paling bawah adalah saran GCC. Karena ini hanya warning, file `.exe` tetap
dibuat, dan menjalankannya mencetak angka yang tidak bermakna di tempat `7`.
Perbaikan: pakai `%s`, atau berikan angka `7` tanpa tanda kutip.

Pemeriksaan yang sama, `-Wformat`, menangkap penanda yang tidak punya nilai. Di
`printf("100% done\n")` dari Bab 09, `% d` dibaca sebagai penanda:

    hello.c:4:18: warning: format '%d' expects a matching 'int' argument [-Wformat=]

### undefined reference to WinMain

Kamu salah mengeja `main`.

```c
#include <stdio.h>

int mian(void) {
    printf("Hello, World!\n");
    return 0;
}
```

Di Windows dengan MSYS2, GCC mencetak (path folder yang panjang di awal dua
baris pertama disingkat menjadi `...` di sini):

    ...ld.exe: ...libmingw32.a(lib64_libmingw32_a-crtexewin.o): in function `main':
    ...crtexewin.c:66:(.text.startup+0xb3): undefined reference to `WinMain'
    collect2.exe: error: ld returned 1 exit status

Pesan ini terlihat berbeda karena berasal dari tahap yang berbeda. Membuat
program punya dua tahap: **compile** mengubah kodemu menjadi kode mesin, lalu
**link** menggabungkannya dengan library C menjadi satu `.exe`. Perintah `gcc`
menjalankan keduanya. **Linker**, yaitu `ld`, butuh fungsi bernama `main` untuk
memulai program. `mian` bisa di-compile tanpa masalah, tapi tidak ada `main`,
jadi tahap link gagal.

Di Windows pesannya menyebut `WinMain`, fungsi awal untuk program Windows
bergrafis, yang dicari linker ketika `main` tidak ada. Di Linux kesalahan yang
sama berbunyi ``undefined reference to `main'``. Di kedua kasus tidak ada nomor
baris yang menunjuk ke file-mu, karena linker tidak membaca source code-mu.
Kata-kata yang perlu dicari adalah `undefined reference to`, diikuti nama yang
tidak ditemukan. Perbaikan: eja `main`.

## Siklus edit–compile–perbaiki

Cara yang benar menghadapi error bukanlah menemukan semuanya dengan mata, tapi
menjalankan siklus yang ketat:

1. Compile file-nya.
2. Baca error **pertama**: nomor baris, lalu kolom, lalu pesannya.
3. Perbaiki satu hal itu.
4. Compile lagi.

Ulangi sampai GCC selesai tanpa error dan tanpa warning. Lalu jalankan
programnya. Jangan perbaiki tiga hal sekaligus: satu "perbaikan" mungkin
salah, dan kamu tidak bisa tahu perubahan mana yang membantu.

Selalu mulai dari pesan pertama. Satu kesalahan sering menghasilkan beberapa
pesan, seperti tanda kutip yang hilang di atas, dan pesan-pesan berikutnya
adalah kebingungan GCC tentang apa yang datang setelahnya. Memperbaiki yang
pertama sering menghilangkan sisanya. Error baru juga bisa muncul setelah
sebuah perbaikan: selama GCC tersesat di baris yang rusak, GCC melewati kode
sesudahnya, dan baru memeriksanya dengan benar setelah kesalahan pertama
hilang. Itu kemajuan, bukan langkah mundur.

::: warn
Baris yang disebut GCC adalah tempat GCC **menyadari** masalahnya, yang tidak
selalu sama dengan tempat kesalahannya. Titik koma yang hilang dilaporkan pada
pernyataan berikutnya, dan `}` yang hilang di akhir file. Kalau baris yang
disebut terlihat baik-baik saja, periksa baris tepat di atasnya.
:::

::: note
Pesan-pesan di buku ini disalin dari GCC 15.2. GCC yang lebih baru mungkin
menuliskan sebagian pesannya sedikit berbeda, tapi bentuk `file:line:column:
kind: message` tetap sama, dan cara membacanya juga sama.
:::

::: try-this
Buka `exercises/10/01-three-bugs.c`. File ini tidak bisa di-compile. Compile
pertama mencetak:

    exercises/10/01-three-bugs.c: In function 'main':
    exercises/10/01-three-bugs.c:13:24: error: expected ';' before 'prinft'
       13 |     puts("Checking...")
          |                        ^
          |                        ;
       14 |     prinft("All fixed!\n");
          |     ~~~~~~
    exercises/10/01-three-bugs.c:15:5: error: expected declaration or statement at end of input
       15 |     return 0;
          |     ^~~~~~

Gunakan siklus edit–compile–perbaiki: baca error pertama, perbaiki hanya itu,
compile lagi. Terus lakukan sampai file-nya di-compile tanpa pesan apa pun dan
mencetak `Checking...` dan `All fixed!`. Ada tiga bug, dan bug ketiga baru
muncul setelah bug pertama diperbaiki.
:::

## Error bukan kegagalan

Setiap programmer membaca pesan compiler setiap hari. Pesan-pesan itu bukan
tanda bahwa kamu tidak berbakat; itu adalah bagian normal dari menulis kode.
Membacanya dengan tenang hanya berarti kamu sudah membaca beberapa ribu di
antaranya. Kamu sedang menuju ke sana.

## PR

File PR ada di `exercises/10/homework/`. Setiap starter di sini gagal
di-compile, atau di-compile dengan warning, sampai kamu memperbaikinya.

::: homework
### Soal 1 — Namai error-nya

Buka `exercises/10/homework/01-name-the-error.c`. Compile dan baca error
pertamanya. Di komentar di bagian bawah file, tulis pesan mana dari bab ini
yang muncul dan apa penyebabnya. Lalu perbaiki supaya program menyapa Keiko.

### Soal 2 — Perbaiki tanda kutipnya

Buka `exercises/10/homework/02-fix-the-quote.c`. File ini punya string yang
tidak ditutup. Perbaiki supaya program mencetak kutipannya dalam satu baris.

### Soal 3 — Perbaiki typo-nya

Buka `exercises/10/homework/03-fix-the-typo.c`. Sebuah nama fungsi salah eja,
sehingga muncul error `implicit declaration`. Perbaiki.

### Soal 4 — Perbaiki warning-nya

Buka `exercises/10/homework/04-fix-the-warnings.c`. File ini bisa di-compile,
tapi GCC mencetak dua warning. Perbaiki keduanya, supaya file-nya di-compile
tanpa pesan apa pun dan mencetak:

    Keiko has 95 HP
    Accuracy: 90%

### Tantangan — Tiga sekaligus

Buka `exercises/10/homework/05-three-in-a-row.c`. File ini punya tiga
kesalahan terpisah: titik koma yang hilang, string yang tidak ditutup, dan
`main` yang salah eja. Perbaiki satu per satu, compile setelah setiap
perbaikan, sampai program mencetak:

    Starting up
    Working
    done
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](10-reading-errors-solutions.html).
