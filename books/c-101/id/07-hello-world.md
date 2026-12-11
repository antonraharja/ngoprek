# 07. Halo, Dunia

Program pertama yang biasa ditulis dalam bahasa apa pun adalah yang mencetak
`Hello, world!` lalu berhenti. Kecil, tapi menulisnya membuktikan bahwa
compiler sudah terinstal, editor sudah siap, dan terminal bisa membuat dan
menjalankan program. Bab ini menulis program itu, sengaja membuatnya error,
lalu memperbaikinya.

## Program lengkapnya

Buka `exercises/07/01-hello.c` di VS Code. File tersebut berisi ini:

```c
// Chapter 07 example: the first program.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c
// Run:     .\hello.exe

#include <stdio.h>

int main(void) {
    printf("Hello, world!\n");
    return 0;
}
```

Di terminal VS Code, compile programnya:

    gcc -std=c17 -Wall -Wextra -pedantic -o hello exercises/07/01-hello.c

Lalu jalankan:

    .\hello.exe

Terminal mencetak:

    Hello, world!

Itu saja programnya. Sisa bab ini menjelaskan setiap bagiannya, dan apa yang
dilakukan kedua perintah tadi.

## Bagian yang dibutuhkan setiap program

Tiga baris pertama dimulai dengan `//`. Ketiganya adalah komentar, catatan
untuk manusia yang diabaikan compiler. Baris-baris setelahnya adalah programnya,
dan setiap program C di bagian buku ini punya bagian-bagian yang sama:

- **`#include <stdio.h>`** memasukkan `stdio.h`, bagian dari standard library C
  untuk input dan output (namanya singkatan dari "standard input/output").
  Inilah yang membuat program bisa memakai `printf`. C hanya mengenal bagian
  library yang diminta oleh sebuah file.
- **`int main(void) { ... }`** adalah tempat program dimulai. C menjalankan
  baris-baris di antara kurung kurawal `{` dan `}`, dari atas ke bawah.
- **`return 0;`** mengakhiri program dan melaporkan ke Windows bahwa program
  selesai tanpa masalah. `0` berarti "berhasil".

Untuk sekarang, anggap bagian-bagian ini sebagai bingkai yang kamu salin ke
setiap file. Kode buatanmu sendiri ditulis di dalam `main`, di atas
`return 0;`. Bab 21 menjelaskan fungsi secara lengkap, dan Bab 25 menjelaskan
`#include` dan header file.

Perhatikan dua baris di dalam `main`. Masing-masing diakhiri titik koma `;`.
Dalam C, baris yang melakukan sesuatu, disebut **statement**, diakhiri dengan
`;`. Titik koma menandai di mana satu statement berakhir dan statement berikutnya
dimulai. Lupa menulisnya adalah kesalahan paling umum dalam C, dan bab ini
menunjukkan error yang muncul karenanya.

Baris di dalam `main` dimulai dengan empat spasi. C tidak membutuhkannya, tapi
kode C ditulis seperti itu supaya kamu bisa langsung melihat apa yang ada di
dalam kurung kurawal. VS Code menambahkan spasinya untukmu saat kamu menekan
**Enter** setelah `{`.

Karena bingkainya tidak pernah berubah, buku ini sering hanya menampilkan
baris yang masuk **ke dalam `main`**, seperti ini:

```c
printf("Hello, world!\n");
```

Untuk mencoba baris seperti itu, taruh di dalam `main`, di atas `return 0;`,
pada file yang punya bagian-bagian lainnya.

## Meng-compile dan menjalankan

C adalah bahasa yang **di-compile**. Komputer tidak bisa langsung menjalankan
teks di dalam file `.c`, jadi sebuah program bernama **compiler** lebih dulu
menerjemahkan seluruh file ke bentuk yang bisa dijalankan komputer. Di Windows,
bentuk itu adalah file `.exe`.

Membuat dan menjalankan program C terdiri dari dua langkah terpisah:

1. **Compile.** `gcc` membaca file `.c`. Kalau menemukan kesalahan di mana pun
   dalam file, `gcc` mencetak error dan berhenti, dan tidak ada `.exe` yang
   dibuat. Kalau file-nya benar, `gcc` menulis `.exe` dan tidak mencetak apa pun.
2. **Jalankan.** `.\hello.exe` menjalankan program yang dibuat compiler.

File `.exe` tetap ada di foldermu setelah dijalankan. Kamu bisa menjalankannya
lagi sesering yang kamu mau tanpa meng-compile ulang. Salin ke komputer Windows
lain dan program itu juga berjalan di sana, tanpa GCC.

::: warn
File `.exe` adalah potret file `.c` pada saat kamu meng-compile-nya. Kalau kamu
mengubah dan menyimpan file `.c` lalu menjalankan `.\hello.exe` lagi, yang
berjalan adalah program yang **lama**. Setiap kali ada perubahan: simpan,
compile, jalankan.
:::

Perintah compile-nya panjang, tapi setiap bagiannya punya tugas:

| Bagian | Tugasnya |
|---|---|
| `gcc` | Menjalankan compiler. |
| `-std=c17` | Memakai standar C edisi 2017, yang diikuti buku ini. |
| `-Wall -Wextra` | Menyalakan **warning**: pesan tentang kode yang bisa di-compile tapi kemungkinan besar salah. |
| `-pedantic` | Juga memberi warning untuk kode yang hanya jalan di GCC dan bukan C standar. |
| `-o hello` | Memberi nama `hello` pada hasilnya. GCC menambahkan `.exe` di Windows. |
| `exercises/07/01-hello.c` | File yang di-compile. |

Tanpa `-o hello`, GCC menamai programnya `a.exe`. Tanpa opsi `-W`, GCC diam
saja tentang banyak kesalahan yang ingin buku ini tunjukkan padamu. Ketik
perintah lengkapnya setiap kali; di terminal VS Code, tombol **panah atas**
memunculkan perintah terakhir, jadi kamu jarang perlu mengetiknya utuh.

`.\` di depan `hello.exe` berarti "di folder ini". PowerShell hanya menjalankan
program dari folder saat ini kalau kamu menyebutkannya.

## Apa yang dilakukan `printf`

`printf` adalah sebuah **fungsi** — sepotong kode yang punya nama dan melakukan
pekerjaan tertentu saat dipanggil. Namanya singkatan dari "print formatted".
Pekerjaannya adalah menulis teks yang kamu berikan ke terminal.

Tanda kurung `(` dan `)` setelah nama adalah cara kamu meminta fungsi untuk
berjalan. Apa pun di antara keduanya adalah yang kamu berikan.

```c
printf("Hello, world!\n");
//     ^^^^^^^^^^^^^^^^^
//     this is what we are giving to printf
```

Hal-hal yang kamu berikan ke sebuah fungsi disebut **argument**. Program di
atas memberikan satu argument ke `printf`: string `"Hello, world!\n"`.

::: try-this
Ganti teks di dalam tanda kutip dengan namamu sendiri, dan biarkan `\n` sebelum
tanda kutip penutup. Simpan, compile, dan jalankan lagi. Terminal sekarang
harusnya mencetak namamu.
:::

## String

Teks `"Hello, world!\n"` adalah sebuah **string** — urutan karakter. Dalam C,
string ditulis di antara **tanda kutip ganda** `"`. Tanda kutip tunggal tidak
menghasilkan string; tanda kutip tunggal berisi satu karakter, yang dibahas di
Bab 13. `printf('Hello, world!');` tidak bisa di-compile.

Tanda kutip bukan bagian dari string. Tanda kutip menandai *di mana string
dimulai* dan *di mana string berakhir*. Saat string dicetak, hanya yang ada di
antara tanda kutip yang muncul.

Ada dua pasang karakter di dalam string yang tidak dicetak seperti yang
tertulis:

- **`\n`** adalah **baris baru** (*newline*). Karakter ini memindahkan output
  ke awal baris berikutnya. Backslash `\` yang diikuti sebuah huruf adalah
  **escape sequence**: dua karakter di kode sumber yang mewakili satu karakter
  di output.
- **`\"`** adalah tanda kutip ganda yang menjadi bagian dari teks. Tanpa
  backslash, C akan menganggap `"` itu sebagai akhir string.

```c
printf("She said \"hi\".\n");
```

mencetak:

    She said "hi".

`printf` memperlakukan satu karakter lagi secara khusus: `%`. Untuk mencetak
tanda persen dengan `printf`, tulis dua kali, `%%`. Bab 9 menjelaskan kegunaan
`%`.

## Baris baru ada di tanganmu

`printf` mencetak persis apa yang ada di string, tidak lebih. `printf` tidak
memulai baris baru kecuali string-nya berisi `\n`. File
`exercises/07/02-newlines.c` menunjukkan artinya:

```c
// Two calls, one line: the first string has no \n at the end.
printf("Hello, ");
printf("world!\n");

// One call, three lines: each \n starts a new line.
printf("one\ntwo\nthree\n");

// \" puts a double quote inside the string.
printf("She said \"hi\".\n");
```

Output:

    Hello, world!
    one
    two
    three
    She said "hi".

Dua panggilan pertama mencetak di baris yang sama, karena string pertama tidak
diakhiri `\n`. Panggilan ketiga mencetak tiga baris, karena string-nya berisi
tiga `\n`.

::: try-this
Di `01-hello.c`, hapus `\n` sehingga barisnya menjadi
`printf("Hello, world!");`. Compile dan jalankan. Di mana prompt PowerShell
muncul sekarang? Kembalikan `\n`-nya setelah itu.
:::

## `puts`: satu baris sekaligus

`stdio.h` punya fungsi cetak kedua, `puts` ("put string"). `puts` mencetak
string lalu baris baru, jadi kamu tidak perlu menulis `\n`. File
`exercises/07/03-puts.c`:

```c
puts("Hello, world!");
puts("puts adds the new line itself.");
printf("printf needs it written out.\n");
```

Output:

    Hello, world!
    puts adds the new line itself.
    printf needs it written out.

Pakai `puts` kalau kamu ingin mencetak satu baris utuh berisi teks tetap.
Pakai `printf` kalau kamu ingin mengatur di mana baris dipotong, dan mulai Bab
9, kalau kamu ingin mencetak nilai. Menulis `\n` di string untuk `puts`
menghasilkan satu baris kosong setelahnya, karena `puts` menambahkan baris
barunya sendiri.

## Komentar

Sebuah **komentar** adalah teks yang diabaikan compiler. Komentar dibuat untuk
manusia yang membaca kode. Komentar satu baris dimulai dengan `//`:

```c
// This line is a comment. The compiler ignores it.
printf("Hello, world!\n"); // A comment can also sit at the end of a line.
```

Untuk menulis blok catatan yang lebih panjang, gunakan beberapa baris `//`
berturut-turut:

```c
// Anything in here is ignored.
// Useful for long explanations
// or for temporarily turning off
// a block of code.
printf("Still runs.\n");
```

Gunakan komentar untuk menjelaskan *mengapa* kode melakukan sesuatu, bukan
apa yang dilakukan setiap baris. Kode yang baik sudah mengatakan *apa*. File
`exercises/07/04-comments.c` berisi contoh lainnya, dan Bab 08 membahas
komentar secara rinci.

## Membuat dan membaca error

Sekarang sengaja rusak programnya. Di `01-hello.c`, hapus tanda kutip penutup
sehingga barisnya menjadi:

```c
printf("Hello, world!\n);
```

Simpan dan compile. GCC menolak membuat `.exe` dan mencetak ini:

    exercises/07/01-hello.c: In function 'main':
    exercises/07/01-hello.c:8:12: warning: missing terminating " character
        8 |     printf("Hello, world!\n);
          |            ^
    exercises/07/01-hello.c:8:12: error: missing terminating " character
        8 |     printf("Hello, world!\n);
          |            ^~~~~~~~~~~~~~~~~~
    exercises/07/01-hello.c:9:5: error: expected expression before 'return'
        9 |     return 0;
          |     ^~~~~~
    exercises/07/01-hello.c:9:14: error: expected ';' before '}' token
        9 |     return 0;
          |              ^
          |              ;
       10 | }
          | ~

Baris pertama, `In function 'main':`, menyatakan bagian file mana yang dibahas
pesan-pesan di bawahnya. Lalu setiap pesan punya susunan yang sama. Baca pesan
pertama dalam urutan ini:

1. **Nama file dan nomor baris** (`01-hello.c:8`). Di sinilah masalahnya.
   Lihat sini dulu.
2. **Kolom** (`12`). Ini menunjukkan seberapa jauh di baris itu GCC menyadari
   masalahnya, dihitung per karakter dari kiri. Di sini kolom itu adalah tanda
   kutip pembuka.
3. **Jenis pesan**: `error` berarti program tidak bisa di-compile. `warning`
   berarti program bisa di-compile, tapi ada yang terlihat salah.
4. **Pesan** (`missing terminating " character`). Ini adalah *apa* yang salah.
   GCC melihat tanda kutip pembuka dan memulai sebuah string, tapi baris sudah
   berakhir sebelum penutupnya ditemukan.

Di bawah setiap pesan, GCC mencetak barisnya dan menandai tempatnya dengan `^`.
Beberapa pesan, seperti yang terakhir, juga menunjukkan apa yang diharapkan
GCC di situ.

Satu kesalahan bisa menghasilkan beberapa pesan. GCC kehilangan jejak di mana
string berakhir, jadi GCC juga bingung dengan baris-baris setelahnya.
**Perbaiki pesan pertama, lalu compile lagi.** Pesan-pesan berikutnya sering
hilang dengan sendirinya. Di sini, mengembalikan tanda kutip memperbaiki
semuanya.

Error bukan hukuman. Error memberitahu kamu tepat di baris mana yang harus
dilihat dan memberikan petunjuk apa yang salah. Bab 10 membahas cara membacanya
lebih dalam.

::: try-this
Perbaiki tanda kutip yang hilang supaya program bisa di-compile lagi. Lalu coba
dua kesalahan lain, satu per satu, dan baca apa kata GCC tentang masing-masing:

- Hapus `;` di akhir baris `printf`.
- Ganti `printf` menjadi `prinf`.

*(Tidak perlu menulis jawabannya. Perhatikan saja baris dan kolom mana yang
ditunjuk GCC, dan apa yang disampaikan pesannya.)*
:::

## Catatan tentang spasi dan huruf besar-kecil

C **tidak** memakai indentasi atau pemenggalan baris untuk memahami kodemu.
Spasi tambahan, baris kosong, atau `{` di barisnya sendiri tidak ada bedanya
bagi compiler. Itulah sebabnya C butuh `;`: tanpa pemenggalan baris sebagai
pegangan, titik koma adalah cara C membedakan statement satu dengan yang lain.
Programmer C tetap memberi indentasi secara konsisten, karena manusia membaca
indentasi.

C **memperhatikan** huruf besar dan kecil. `printf` adalah kata yang berbeda dari
`Printf` dan `PRINTF`. Tulis `Printf("Hello, world!\n");` dan GCC berhenti
dengan:

    exercises/07/01-hello.c:8:5: error: implicit declaration of function 'Printf'; did you mean 'printf'? [-Wimplicit-function-declaration]

"Implicit declaration" berarti GCC belum pernah mendengar fungsi dengan nama
itu. GCC bahkan menyarankan nama yang mungkin kamu maksud.

## PR

File PR ada di `exercises/07/homework/`. Buka setiap starter di VS Code, baca
komentar di bagian atas, dan selesaikan file tersebut agar bisa di-compile tanpa
error atau warning dan menghasilkan output yang diharapkan. Komentar di bagian
atas juga memberikan perintah untuk meng-compile-nya.

Sebagian besar starter sudah punya bingkainya dan sebuah komentar `// TODO` di
dalam `main`. File seperti itu bisa langsung di-compile dan tidak mencetak apa
pun. Tulis kodemu di tempat komentar itu.

::: homework
### Soal 1 — Sapa dirimu sendiri

Buka `exercises/07/homework/01-greet-yourself.c`. Tulis tiga panggilan `printf`
agar saat dijalankan program menampilkan, dalam tiga baris terpisah:

- sapaan (pilih kata-katamu sendiri),
- nama depanmu,
- nama game favoritmu.

### Soal 2 — Cetak sebuah quote

Buka `exercises/07/homework/02-print-quote.c`. Cetak sebuah quote terkenal
di baris pertama dan nama pengarangnya di baris kedua dalam format ini:

    "The best way to predict the future is to invent it."
                                                - Alan Kay

Tanda kutip ganda di sekitar quote harus muncul di output. (Spasi sebelum nama
pengarang tidak harus persis, asalkan quote ada di satu baris dan pengarang ada
di baris berikutnya. Pakai karakter yang ada di keyboard bahasa Inggris saja:
huruf seperti `é` atau tanda pisah panjang `—` bisa tampil berantakan di
PowerShell.)

### Soal 3 — Perbaiki error-nya

Buka `exercises/07/homework/03-fix-the-error.c`. File ini tidak bisa
di-compile. Baca error yang dicetak GCC, perbaiki file-nya, lalu compile dan
jalankan sampai kamu melihat:

    All good now.

Ada lebih dari satu kesalahan dalam file tersebut. Temukan semuanya.

### Tantangan — Cerita tiga baris

Buka `exercises/07/homework/04-three-line-story.c`. Tulis sebuah cerita mikro
tiga baris di mana:

- baris pertama menetapkan latar,
- baris kedua memperkenalkan masalah,
- baris ketiga menyelesaikan masalah.

Setiap baris harus dicetak oleh panggilan `printf` atau `puts`-nya sendiri.
Tambahkan blok baris komentar `//` di bagian atas yang menjelaskan, dalam bahasa
biasa, tentang apa ceritamu.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07-hello-world-solutions.html) untuk penjelasan lengkap.
