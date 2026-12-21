# 03. Halo, Dunia

Ini program pertama, `exercises/03/01-hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, world!\n";
    return 0;
}
```

Compile dan jalankan dari folder `~/Workspace/cpp`:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
./hello
```

Output:

    Hello, world!

Setiap file contoh memuat perintah compile-nya sendiri di komentar paling
atas, jadi kamu bisa menyalinnya. Kode yang ditampilkan di buku tidak
menyertakan komentar itu, jadi nomor baris di pesan compiler lebih besar
daripada letak baris itu di kode yang ditampilkan. Bab 4 menunjukkan
cara menemukan barisnya.

Mencetak satu baris memang hasil yang kecil, tetapi program ini sudah
punya bagian-bagian yang dimiliki setiap program C++ di buku ini: baris
`#include`, fungsi `main`, pernyataan yang diakhiri titik koma, dan
`return`. Bab ini membahas masing-masing, lalu menunjukkan cara
mencetak lebih dari satu baris dan karakter yang sulit diketik.

Bab ini punya lima gagasan yang kamu butuhkan untuk sisa buku:
bagian-bagian program yang disebut di atas, meng-compile lagi setelah
setiap perubahan, mencetak dengan `<<` dan `\n`, escape sequence
seperti `\"` dan `\\`, serta komentar. Dua bagian hanya menambah detail: bagian "Apa
yang dibuat compiler" dan paragraf tentang raw string yang diakhiri
karakter pilihanmu sendiri. Keduanya ditandai; lewati saja pada bacaan
pertama kalau bab ini terasa berat. PR-nya tidak membutuhkannya.

## Apa yang dibuat compiler

*Detail; bagian ini boleh kamu lewati pada bacaan pertama.*

Perintah compile tadi membaca satu file dan menulis file lain.
Bandingkan ukuran keduanya dengan `wc -c`, yang menghitung jumlah byte
di sebuah file:

```bash
wc -c exercises/03/01-hello.cpp hello
```

Output:

      248 exercises/03/01-hello.cpp
    16120 hello
    16368 total

Source file-nya berupa teks beberapa ratus byte yang bisa kamu baca.
Programnya jauh lebih besar, dan bukan teks. Isinya kode mesin,
ditambah informasi yang dibutuhkan Linux untuk memuatnya dan
menghubungkannya dengan kode standard library. Kalau dibuka di editor,
yang terlihat kebanyakan simbol yang tidak bisa dibaca. Kamu tidak
pernah mengedit programnya; kamu mengedit source-nya lalu meng-compile
lagi.

## Compile setelah setiap perubahan

Program adalah salinan dari isi source pada saat kamu meng-compile-nya.
Mengubah source tidak mengubah programnya. Sesi ini menyalin contohnya,
meng-compile dan menjalankannya, lalu mengubah salinannya. `cp`
menyalin file: di sini `exercises/03/01-hello.cpp` menjadi file baru
`greet.cpp` di folder saat ini, jadi contohnya sendiri tetap utuh.

```bash
cp exercises/03/01-hello.cpp greet.cpp
g++ -std=c++20 -Wall -Wextra -pedantic -o greet greet.cpp
./greet
```

Output:

    Hello, world!

```bash
sed -i 's/world/Budi/' greet.cpp
./greet
```

Output:

    Hello, world!

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o greet greet.cpp
./greet
```

Output:

    Hello, Budi!

Perintah `sed` mengganti `world` dengan `Budi` di dalam `greet.cpp`.
Hasilnya sama dengan membuka file itu di editor, mengganti katanya, lalu
menyimpannya. `./greet` pertama setelah perubahan itu masih mencetak
sapaan lama, karena programnya belum di-compile lagi. Teks barunya baru
muncul setelah `g++` yang kedua.

Kalau sebuah perubahan sepertinya tidak berpengaruh, inilah yang
pertama kali diperiksa: apakah file-nya sudah disimpan, dan apakah
sudah di-compile lagi? Dalam siklus biasa, ketika kamu meng-compile,
menjalankan, lalu mengubah file-nya di editor, menekan **panah atas**
dua kali di terminal memunculkan lagi perintah compile-nya, jadi
kebiasaan ini hanya makan beberapa tekanan tombol.

## File milikmu sendiri

Contoh-contohnya adalah file yang datang bersama zip. Program milikmu
sendiri adalah file baru yang kamu buat. Buat satu di `~/Workspace/cpp`, di
sebelah folder-folder tadi:

```bash
code my-hello.cpp
```

VS Code membuka tab kosong bernama `my-hello.cpp`. File-nya baru muncul
di disk saat pertama kali kamu menyimpannya. **File > New File** atau
tombol **New File** di bagian atas panel Explorer melakukan hal yang
sama; beri file itu nama yang diakhiri `.cpp`.

Ketik program dari awal bab ini ke tab itu, simpan dengan **Ctrl + S**,
lalu compile dengan namanya sendiri:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o my-hello my-hello.cpp
./my-hello
```

Output:

    Hello, world!

Ketik kodenya, jangan menyalinnya dari dokumen, chat, atau PDF. Tempat
seperti itu sering mengubah `"` menjadi tanda kutip miring, `“` dan
`”`, yang tampak hampir sama tetapi tidak diterima g++. Bab 4
menunjukkan pesannya.

## Baris demi baris

`#include <iostream>` memasukkan bagian standard library yang menangani
input dan output. Tanpa baris itu compiler tidak tahu apa itu `std::cout`.

`#include` ditangani sebelum sisa proses compile: baris ini menyalin isi
file lain, sebuah **header**, ke dalam file-mu di tempat itu. Header
`<iostream>` berisi keterangan tentang `std::cout` dan semua yang
berkaitan dengannya. Kurung sudut berarti header itu adalah salah satu
header milik standard library sendiri. Baris yang diawali `#` adalah
instruksi untuk langkah pertama ini, bukan pernyataan C++, jadi tidak
diakhiri titik koma.

`int main() {` memulai **fungsi main**. Setiap program C++ punya tepat
satu `main`, dan program dimulai dari sana. Kurung kurawal `{` dan `}`
menandai awal dan akhirnya.

- `main` adalah namanya. Nama ini harus ditulis persis seperti ini,
  dengan huruf kecil. C++ menganggap `Main` dan `main` dua nama yang
  berbeda.
- `int` menyatakan bahwa `main` mengembalikan sebuah bilangan bulat
  saat selesai. Bagian berikutnya di subbab ini menunjukkan ke mana
  angka itu pergi.
- `()` adalah daftar input yang diterima fungsi itu. Di sini daftarnya
  kosong. Bab 12 menunjukkan cara fungsi menerima input.

`std::cout << "Hello, world!\n";` mencetak teks:

- `std::cout` adalah output standar, biasanya terminalmu. Dibaca
  "si-aut", dari *character output*.
- `<<` mengirim apa yang ada di kanannya ke output di kirinya.
- Teks ditulis di antara tanda kutip ganda dan disebut **string**.
- `\n` adalah **newline**. Karakter ini mengakhiri baris output.
- Titik koma `;` mengakhiri pernyataan.

**Pernyataan** (*statement*) adalah satu instruksi yang lengkap. Titik
koma adalah cara compiler mengetahui di mana satu pernyataan berakhir
dan pernyataan berikutnya dimulai. Yang penting bukan akhir barisnya:
satu pernyataan bisa ditulis di beberapa baris, dan compiler baru
berhenti di `;`.

`return 0;` mengakhiri program dan memberi tahu sistem bahwa program
berhasil. Di `main` kamu boleh menghilangkannya, dan hasilnya sama. Buku
ini menuliskannya.

`std::` di depan sebuah nama berarti nama itu milik **standard library**,
kumpulan besar alat yang disertakan bersama C++.

Lebih tepatnya, `std` adalah sebuah **namespace**: kelompok nama yang
diberi nama, supaya nama-nama dari library yang berbeda tidak bentrok.
`::` berarti "nama yang ada di dalam". `std::cout` adalah "`cout` yang
ada di dalam `std`". Library untuk menggambar bisa punya `cout`-nya
sendiri di namespace-nya sendiri, dan keduanya tidak akan tertukar.

::: note
Banyak tutorial menulis `using namespace std;` supaya bisa menghilangkan
`std::`. Baris itu menarik masuk semua nama dari library, dan nama-nama
itu bisa bentrok dengan namamu. Buku ini selalu menulis `std::`, seperti
kebanyakan kode profesional.
:::

### Exit code

Angka yang dikembalikan `main` adalah **exit code** program. Shell
menyimpannya setelah program selesai, dan `echo $?` mencetak exit code
dari perintah terakhir. 0 berarti berhasil, dan angka lain berarti ada
yang salah. `exercises/03/04-exit-code.cpp` mengembalikan 1:

```cpp
#include <iostream>

int main() {
    std::cout << "Something went wrong.\n";
    return 1;
}
```

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o exit-code exercises/03/04-exit-code.cpp
./hello; echo $?
```

Output:

    Hello, world!
    0

```bash
./exit-code; echo $?
```

Output:

    Something went wrong.
    1

`;` di antara kedua perintah menjalankannya satu per satu di baris yang
sama. `echo $?` harus langsung mengikuti programnya, karena perintah
berikutnya mengganti exit code itu dengan miliknya sendiri.

Orang yang membaca output tidak melihat exit code. Exit code ditujukan
untuk program lain. Misalnya, script yang meng-compile dan menjalankan
banyak program memeriksanya untuk mengetahui apakah setiap langkah
berhasil. `g++` sendiri mengembalikan exit code bukan nol kalau file-nya
punya error.

::: try-this
Compile lagi `exercises/03/01-hello.cpp`, dan tambahkan `; echo $?` di
akhir perintah compile-nya. Lalu salah ketik nama file-nya di perintah
yang sama dan jalankan lagi. Exit code apa saja yang diberikan g++?
:::

## Lebih dari satu hal

Pernyataan dijalankan dari atas ke bawah. Satu pernyataan juga bisa
mencetak beberapa hal, dengan `<<` di antaranya. Ini
`exercises/03/02-several-lines.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "First line\n";
    std::cout << "Same " << "line\n";
    std::cout << "Score: " << 10 + 5 << "\n";
    std::cout << "Two\nlines from one string\n";
    return 0;
}
```

Output:

    First line
    Same line
    Score: 15
    Two
    lines from one string

Perhatikan `10 + 5`. Tidak ada tanda kutip, jadi C++ menghitungnya dan
mencetak 15. Dengan tanda kutip, `"10 + 5"` hanyalah teks dan akan dicetak
apa adanya.

Perbedaannya adalah antara **teks** dan **nilai**. Apa pun yang ada di
antara tanda kutip adalah teks: compiler menyalin karakter-karakternya
ke output dan tidak melihat artinya. `10 + 5` tanpa tanda kutip adalah
perhitungan, yang dikerjakan saat program berjalan. `"Score: "` dan
`15` kemudian dicetak berurutan.

Program hanya pindah ke baris baru di tempat yang ada `\n`. Spasi juga
tidak ditambahkan untukmu, karena itu `"Score: "` diakhiri dengan spasi.

Setiap `<<` menambahkan satu bagian lagi ke output yang sama.
Bagian-bagian itu dicetak berurutan, dari kiri ke kanan, tanpa apa pun
di antaranya. Pernyataan kedua mencetak `"Same "` dan `"line\n"`
sebagai satu baris, karena bagian pertamanya tidak punya `\n`.
Pernyataan terakhir menunjukkan kebalikannya: satu string bisa berisi
beberapa baris, karena `\n` boleh muncul di mana saja di dalamnya.

::: try-this
Hapus `\n` pertama di file ini, lalu compile dan jalankan lagi. Apa yang
terjadi pada output-nya? Ingat, kamu harus meng-compile setelah setiap
perubahan.
:::

### Newline terakhir

Kalau hal terakhir yang dicetak program tidak diakhiri `\n`, prompt
terminal muncul di baris yang sama, tepat setelah output-nya, sehingga
baris terakhir terlihat seperti `Hello, world!` dengan
`budi@laptop:~/Workspace/cpp$` menempel di ujungnya. Tidak ada yang rusak,
tetapi sulit dibaca. Akhiri setiap baris output dengan `\n`, termasuk
baris terakhir.

::: note
Kode yang kamu temukan di internet sering mengakhiri baris dengan
`std::endl`, bukan `\n`, seperti di `exercises/03/08-endl.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "With a newline character\n";
    std::cout << "With std::endl" << std::endl;
    return 0;
}
```

Output:

    With a newline character
    With std::endl

Output-nya sama. `std::endl` menulis newline lalu juga **mem-flush**
output-nya: memastikan semua yang sudah dicetak langsung diteruskan ke
terminal, bukan sedikit kemudian dalam satu kumpulan yang lebih besar.
Untuk output biasa itu tidak perlu, dan melakukannya di setiap baris
bisa membuat program yang banyak mencetak menjadi lebih lambat. Buku
ini memakai `\n`.
:::

## Escape sequence

Beberapa karakter tidak bisa diketik langsung di antara tanda kutip. Garis
miring terbalik (backslash) memulai **escape sequence** untuk karakter
itu:

| Tulis | Hasil |
|---|---|
| `\n` | baris baru |
| `\t` | tab |
| `\"` | tanda kutip ganda |
| `\\` | backslash |

Masalahnya, tanda kutip punya tugas di dalam kode. Sebuah `"`
mengakhiri string, jadi `"` yang harus dicetak butuh cara tulis lain.
Backslash berarti "karakter berikutnya bukan yang biasanya". Begitu
backslash punya tugas itu, backslash yang harus dicetak juga butuh cara
tulis lain, yaitu `\\`.

Escape sequence terdiri dari dua karakter di source dan satu karakter
di output. `"\""` adalah string yang berisi satu karakter, yaitu tanda
kutip ganda.

Kalau teksnya punya banyak backslash atau tanda kutip, pakai **raw
string**: `R"(...)"`. Semua yang ada di antara tanda kurung dipertahankan
seperti yang diketik. `exercises/03/03-escapes.cpp` memakai semuanya:

```cpp
std::cout << "She said \"run\".\n";
std::cout << "Name:\tKeiko\n";
std::cout << "C:\\Games\n";
std::cout << R"(Raw strings keep \n and "quotes" as typed.)" << "\n";
```

Output:

    She said "run".
    Name:	Keiko
    C:\Games
    Raw strings keep \n and "quotes" as typed.

Tab di `Name:\tKeiko` tidak mencetak spasi dalam jumlah tetap. Tab
pindah ke tab stop berikutnya, yang di kebanyakan terminal ada setiap
delapan kolom. Karena itulah tab berguna untuk meratakan kolom kata
yang pendek, dan gagal kalau sebuah kata mengisi satu stop penuh: kata
yang panjangnya delapan karakter atau lebih mendorong tab ke stop
sesudahnya.

### Satu backslash

Windows menulis path folder dengan backslash. Menulis satu backslash
langsung di dalam string, seperti di `exercises/03/06-unknown-escape.cpp`,
tidak menghasilkan apa yang terlihat:

```cpp
#include <iostream>

int main() {
    std::cout << "C:\Games\new\n";
    return 0;
}
```

g++ memberi warning. Baris 10 di file itu adalah baris `std::cout`;
komentar di bagian atas file memakan baris-baris sebelumnya.

    exercises/03/06-unknown-escape.cpp: In function ‘int main()’:
    exercises/03/06-unknown-escape.cpp:10:18: warning: unknown escape sequence: ‘\G’
       10 |     std::cout << "C:\Games\new\n";
          |                  ^~~~~~~~~~~~~~~~

Programnya tetap ter-compile. Jalankan dengan `./unknown-escape`.

Output:

    C:Games
    ew

Ada dua hal yang salah. `\G` bukan escape sequence yang dikenal C++,
jadi g++ memberi warning dan hanya menyimpan `G`-nya. `\n` *adalah*
escape sequence, jadi huruf `n` dari `new` menjadi pindah baris, dan
tidak ada warning untuk itu. Kesalahan kedua lebih buruk: tidak ada
yang memberitahukannya. Setiap backslash yang ingin kamu cetak harus
ditulis `\\`, atau seluruh string-nya harus berupa raw string.

### Raw string lebih jauh

Raw string juga boleh berisi pindah baris sungguhan. Teksnya berlanjut
ke baris-baris berikutnya di source sampai `)"` penutup, dan pindah
barisnya dicetak apa adanya. Itu membuat gambar kecil mudah ditulis
persis seperti tampilannya. `exercises/03/07-raw-lines.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << R"(+------+
| menu |
+------+
)";
    std::cout << R"x(The pattern ")" ends a raw string.)x" << "\n";
    return 0;
}
```

Output:

    +------+
    | menu |
    +------+
    The pattern ")" ends a raw string.

Baris-baris gambarnya dimulai di tepi kiri file. Spasi yang kamu taruh
di depannya untuk mengindentasi kode juga akan ikut dicetak.

*Detail; paragraf ini boleh kamu lewati pada bacaan pertama.* Raw
string berakhir di `)"` yang pertama. Kalau teksnya sendiri berisi
`)"`, taruh beberapa karakter pilihanmu di antara `"` dan `(`, dan
karakter yang sama di antara `)` dan `"` penutup. Di pernyataan kedua
karakternya `x`, jadi string itu baru berakhir di `)x"`.

| Yang ingin kamu cetak | Cara paling mudah |
|---|---|
| teks biasa | string biasa |
| teks dengan satu atau dua tanda kutip atau backslash | string biasa dengan `\"` dan `\\` |
| teks dengan banyak backslash, seperti path atau gambar | raw string |
| beberapa baris yang terlihat seperti gambar | raw string dengan pindah baris sungguhan |

## Komentar dan tata letak

**Komentar** adalah catatan untuk manusia. Compiler mengabaikannya:

```cpp
// One line. Everything after the two slashes is ignored.
std::cout << "Go\n";  // It can also follow code.

/* A block comment can
   cover several lines. */
```

Komentar yang baik menjelaskan *mengapa*, bukan *apa*. `// print Go` di
atas baris itu tidak menambah apa-apa. `// the race starts when the players see this word`
menambah informasi.

Komentar juga berguna saat kamu menguji. Menaruh `//` di depan sebuah
baris, yang disebut **meng-comment out**, membuang baris itu dari
program tanpa menghapusnya. Hapus `//`-nya dan baris itu kembali. Di
VS Code, **Ctrl + /** meng-comment out baris saat ini atau baris-baris
yang dipilih, dan tombol yang sama menghapus `//` itu lagi.

Setiap file contoh di buku ini dimulai dengan komentar yang menjelaskan
apa yang ditunjukkan file itu dan cara meng-compile serta
menjalankannya. Komentar di awal file adalah cara umum untuk memberi
tahu pembaca berikutnya untuk apa file itu.

Compiler juga mengabaikan spasi berlebih dan baris kosong. Manusia tidak.
Beri indentasi empat spasi untuk kode di dalam kurung kurawal dan tulis
satu pernyataan per baris.

Untuk melihat betapa sedikitnya arti tata letak bagi compiler, ini
program pertama sekali lagi, `exercises/03/05-layout.cpp`:

```cpp
#include <iostream>
int
main(
){std::cout
<<
"Hello, world!\n"
;return 0;}
```

Program ini ter-compile tanpa warning dan mencetak baris yang sama.

Output:

    Hello, world!

Compiler membaca nama, simbol, string, dan angka, dan hanya butuh spasi
di tempat dua nama akan menyatu kalau tidak dipisah: `intmain` akan
menjadi satu nama yang tidak dikenal, jadi `int main` butuh spasinya.
Semua hal lain tentang tata letak ditujukan untuk orang yang membaca
kodenya, termasuk kamu sendiri seminggu kemudian. Tata letak yang
konsisten membuat mudah melihat di mana setiap kurung kurawal dibuka
dan ditutup, dan di situlah banyak error awal terjadi.

## PR

File awalnya ada di `exercises/03/homework/`. Semuanya sudah bisa
di-compile dan mencetak `TODO`.

::: homework
### Soal 1 — Perkenalkan dirimu

Buka `exercises/03/homework/01-introduce-yourself.cpp`. Cetak tiga baris:
namamu, sekolahmu, dan satu hal yang ingin kamu buat.

### Soal 2 — Cetak kutipan

Buka `exercises/03/homework/02-quote.cpp`. Cetak baris ini, termasuk tanda
kutip gandanya:

    "Slow is smooth," said Arif.

### Soal 3 — Struk

Buka `exercises/03/homework/03-receipt.cpp`. Cetak dua barang dengan harga
12000 dan 8500, serta totalnya. Biarkan program yang menjumlahkan
harganya. Ratakan harganya dengan tab sebisamu.

### Tantangan — Satu pernyataan

Buka `exercises/03/homework/04-one-statement.cpp`. Cetak roket ini dengan
satu pernyataan `std::cout` saja:

       /\
      /  \
      |  |
      |__|
      /\/\
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](03-hello-world-solutions.html).
