# 04. Membaca error compiler — Solusi PR

File solusinya ada di `exercises/04/homework/solutions/`. File yang
namanya memuat `after` atau `break-it` adalah keadaan antara yang
dijelaskan di bawah, supaya kamu bisa meng-compile-nya dan membandingkan
pesannya dengan milikmu. Sebagian besar sengaja tidak bisa di-compile.
Ada dua yang bisa: `04-break-it-no-int.cpp` di-compile dengan warning
dan menghasilkan program, sedangkan `04-break-it-capital-main.cpp`
berhasil di-compile tetapi gagal di langkah link, jadi tidak ada
program yang dibuat.

## Soal 1 — Perbaiki satu

**Cara memikirkannya.** Mula-mula hanya pesan pertama yang penting.
Pesan itu menyebut sebuah baris dan mengatakan apa yang salah di
situ. Cari karakter yang kurang atau berlebih di baris itu.

Pesan pertamanya:

    exercises/04/homework/01-fix-one.cpp:10:18: warning: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^

String-nya dimulai dengan `"` dan barisnya berakhir sebelum ada `"` lagi.
Tambahkan tanda itu sebelum titik koma:

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    return 0;
}
```

Pesan-pesan lainnya adalah efek samping dan hilang bersama yang pertama.

Ini seluruh daftar yang dicetak g++ untuk file yang rusak:

    exercises/04/homework/01-fix-one.cpp:10:18: warning: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^
    exercises/04/homework/01-fix-one.cpp:10:18: error: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^~~~~~~~~~~
    exercises/04/homework/01-fix-one.cpp: In function ‘int main()’:
    exercises/04/homework/01-fix-one.cpp:11:5: error: expected primary-expression before ‘return’
       11 |     return 0;
          |     ^~~~~~

Error terakhir, `expected primary-expression before 'return'`, menyebut
baris 11, padahal baris 11 sendiri tidak salah. Karena string-nya tidak pernah ditutup,
`;` menjadi bagian dari teks, dan pernyataan di baris 10 tidak pernah
berakhir. Compiler lalu menemukan `return` di tempat yang seharusnya
berisi sisa pernyataan `std::cout`. Karena itulah kamu mulai dari pesan
pertama: pesan terakhir menunjuk baris yang tidak ada salahnya.

**Kesalahan umum.**

- Menaruh tanda kutip setelah titik koma: `"Level 1\n;"`. `;` sekarang
  menjadi bagian dari teks, jadi pernyataannya tidak punya akhir, dan
  g++ melaporkan `expected ';' before 'return'`. Kalau kamu menambahkan
  `;` lagi setelah tanda kutip, file itu ter-compile, dan mencetak `;`
  di baris setelah `Level 1`.

## Soal 2 — Perbaiki tiga

**Cara memikirkannya.** Perbaiki error pertama saja, lalu compile lagi.

1. Baris yang mencetak `Level 1` tidak punya `;` di akhirnya.
2. `std:cout` punya satu titik dua. Seharusnya dua.
3. `}` penutup `main` tidak ada di akhir file.

Meng-compile file aslinya menghasilkan error untuk ketiga kesalahan,
ditambah dua note dan satu warning:

    exercises/04/homework/02-fix-three.cpp: In function ‘int main()’:
    exercises/04/homework/02-fix-three.cpp:10:29: error: expected ‘;’ before ‘std’
       10 |     std::cout << "Level 1\n"
          |                             ^
          |                             ;
       11 |     std::cout << "Level 2\n";
          |     ~~~
    exercises/04/homework/02-fix-three.cpp:12:9: error: ‘cout’ was not declared in this scope; did you mean ‘std::cout’?
       12 |     std:cout << "Level 3\n";
          |         ^~~~
          |         std::cout
    In file included from exercises/04/homework/02-fix-three.cpp:7:
    /usr/include/c++/15/iostream:65:18: note: ‘std::cout’ declared here
       65 |   extern ostream cout;          ///< Linked to standard output
          |                  ^~~~
    exercises/04/homework/02-fix-three.cpp:13:14: error: expected ‘}’ at end of input
       13 |     return 0;
          |              ^
    exercises/04/homework/02-fix-three.cpp:9:12: note: to match this ‘{’
        9 | int main() {
          |            ^
    exercises/04/homework/02-fix-three.cpp:12:5: warning: label ‘std’ defined but not used [-Wunused-label]
       12 |     std:cout << "Level 3\n";
          |     ^~~

Setelah perbaikan pertama, yaitu `;` yang kurang, file-nya menjadi
`exercises/04/homework/solutions/02-fix-three-after-1.cpp`, dan pesan
pertamanya tentang `cout`. Daftar di bawah ini dipersingkat sampai
pesan itu saja; sesudahnya g++ masih mencetak note tentang `<iostream>`,
error kurung kurawal beserta note-nya, dan warning label:

    exercises/04/homework/solutions/02-fix-three-after-1.cpp: In function ‘int main()’:
    exercises/04/homework/solutions/02-fix-three-after-1.cpp:12:9: error: ‘cout’ was not declared in this scope; did you mean ‘std::cout’?
       12 |     std:cout << "Level 3\n";
          |         ^~~~
          |         std::cout

Saran `did you mean 'std::cout'?` menunjukkan apa yang salah. Dengan
satu titik dua, `std:` bukan bagian dari nama. Compiler membaca `cout`
sendirian sebagai nama, dan tidak ada `cout` di luar `std`. Pesan
terakhir dari daftar lengkapnya menjelaskan sisanya: `std:` yang
diikuti satu titik dua adalah cara C++ menandai **label**, yaitu nama
untuk sebuah posisi di kode, dan g++ memberi warning bahwa label ini
tidak pernah dipakai. Kamu tidak akan membutuhkan label di buku ini.
Kalau kamu melihat warning tentang label, cari titik dua yang kurang.

Setelah perbaikan kedua,
`exercises/04/homework/solutions/02-fix-three-after-2.cpp`, tinggal
kurung kurawalnya:

    exercises/04/homework/solutions/02-fix-three-after-2.cpp: In function ‘int main()’:
    exercises/04/homework/solutions/02-fix-three-after-2.cpp:13:14: error: expected ‘}’ at end of input
       13 |     return 0;
          |              ^
    exercises/04/homework/solutions/02-fix-three-after-2.cpp:9:12: note: to match this ‘{’
        9 | int main() {
          |            ^

Note itu menunjukkan `{` di baris 9 yang tidak pernah ditutup. Tambahkan
`}` di akhir file:

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    std::cout << "Level 2\n";
    std::cout << "Level 3\n";
    return 0;
}
```

Dengan tiga kesalahan kecil, kamu sebenarnya bisa memperbaiki semuanya
sekaligus dari daftar pertama. Kalau kesalahannya lebih banyak, atau
saling menyebabkan, loop perbaiki-satu-lalu-compile lebih cepat, karena
setiap compile menunjukkan keadaan file saat ini, bukan daftar efek
samping yang sudah usang.

**Kesalahan umum.**

- Mencari `}` yang kurang di baris yang disebut g++. Yang disebut g++
  adalah akhir file, tempat ia berhenti mencari.
- Mengabaikan warning tentang label. Warning itu adalah petunjuk untuk
  kesalahan satu titik dua.

## Soal 3 — Output yang salah

**Cara memikirkannya.** Bandingkan apa yang dicetak program dengan apa
yang seharusnya dicetak, lalu cari baris yang membuat perbedaan itu.
Kemudian baca baris itu seperti komputer membacanya, satu `<<` demi
satu `<<`.

Yang dicetak:

    Apples: 4
    Pears: 5
    Total: 45

`<< 4 << 5` mencetak 4, lalu 5 tepat di sebelahnya. Tidak ada yang
dijumlahkan. Pakai `+`:

```cpp
std::cout << "Total: " << 4 + 5 << "\n";
```

Compiler tidak memberi warning karena mencetak dua angka sepenuhnya sah.
Hanya manusia yang bisa melihat bahwa bukan itu yang diinginkan.

Kalau dibaca bagian demi bagian, baris yang salah itu mengirim tiga hal
ke output: teks `"Total: "`, angka 4, dan angka 5. Setiap `<<` mencetak
bagian berikutnya tepat setelah bagian sebelumnya. Untuk mencetak satu
angka, yaitu jumlahnya, harus ada satu bagian, `4 + 5`, di antara dua
`<<`.

**Kesalahan umum.**

- Menulis `"Total: 9"`. Baris yang dicetak benar, tetapi programnya
  tidak lagi menjumlahkan apa pun. Kalau apelnya berubah menjadi 6,
  hasilnya salah lagi.

## Tantangan — Rusakkan

**Cara memikirkannya.** Ubah satu hal, compile, catat pesan pertamanya,
lalu batalkan perubahan itu sebelum perubahan berikutnya. Dua perubahan
sekaligus menghasilkan pesan yang sulit dicocokkan dengan salah satu
perubahannya.

### Tanpa `int`

`exercises/04/homework/solutions/04-break-it-no-int.cpp`:

    exercises/04/homework/solutions/04-break-it-no-int.cpp:9:1: warning: ISO C++ forbids declaration of ‘main’ with no type [-Wpedantic]
        9 | main() {
          | ^~~~

C++ mewajibkan sebuah tipe di depan setiap nama fungsi. Untuk `main`,
g++ hanya memberi warning:
`ISO C++ forbids declaration of 'main' with no type`. Program tetap
dibuat, dan bisa dijalankan. Jangan mengandalkan itu: "ISO C++ forbids"
berarti kodenya bukan C++ yang valid. g++ menerimanya dengan warning,
tetapi compiler lain mungkin menolaknya.

### Tanpa `{` pertama

`exercises/04/homework/solutions/04-break-it-no-brace.cpp`:

    exercises/04/homework/solutions/04-break-it-no-brace.cpp:10:5: error: expected initializer before ‘std’
       10 |     std::cout << "All systems go.\n";
          |     ^~~
    exercises/04/homework/solutions/04-break-it-no-brace.cpp:11:5: error: expected unqualified-id before ‘return’
       11 |     return 0;
          |     ^~~~~~
    exercises/04/homework/solutions/04-break-it-no-brace.cpp:12:1: error: expected declaration before ‘}’ token
       12 | }
          | ^

g++ mengharapkan isi `main` dan melaporkan error di baris berikutnya,
bukan di baris tempat kamu menghapusnya. Tanpa `{`, baris `int main()`
bukan awal isi sebuah fungsi, dan compiler mencoba membaca yang
mengikutinya sebagai hal lain. Error-error berikutnya berasal dari
penyebab yang sama: `return` dan `}` tidak boleh ada di luar fungsi.

**Initializer** adalah nilai awal yang ditulis setelah nama baru,
misalnya `= 3` di `int lives = 3;` dari contoh warning di bab ini;
Bab 5 menjelaskannya. Tanpa `{`, `int main()` hanyalah awal sebuah
deklarasi, dan g++ mengharapkan hal yang bisa menyusul dalam deklarasi:
initializer, `;`, atau `{` dari isi fungsi. Yang ditemukannya malah
`std`, dan pesannya menyebut hal pertama dari daftar itu.

### `Main`

`exercises/04/homework/solutions/04-break-it-capital-main.cpp`:

    /usr/bin/x86_64-linux-gnu-ld.bfd: /usr/lib/gcc/x86_64-linux-gnu/15/../../../x86_64-linux-gnu/Scrt1.o: in function `_start':
    (.text+0x1b): undefined reference to `main'
    collect2: error: ld returned 1 exit status

Baris pertamanya bergantung pada sistem. Di Ubuntu 24.04 baris itu
diawali `/usr/bin/ld:` dan path-nya berisi `13`, versi g++-nya, di
tempat `15`. Dua baris lainnya sama.

File-nya bisa di-compile, tetapi langkah terakhir, **linking**, gagal
dengan `undefined reference to 'main'`. C++ membedakan huruf besar dan
huruf kecil, jadi sekarang tidak ada `main`. Pesan linker tidak punya
nomor baris, dan itulah cara mengenalinya.

**Linker** adalah bagian dari build yang berjalan setelah compiler.
Linker menggabungkan kodemu yang sudah di-compile dengan kode standard
library menjadi satu program, dan menambahkan kode awal yang memanggil
`main`. Kode awal itu membutuhkan fungsi bernama `main`, dan fungsi itu
tidak ada, yang ada hanya `Main`. Tidak ada baris di file-mu yang salah
menurut aturan C++, dan itulah sebabnya tidak ada nomor baris.
`collect2: error: ld returned 1 exit status` hanya mengatakan bahwa
linker, yaitu `ld`, gagal.

### Tanpa `std::`

`exercises/04/homework/solutions/04-break-it-no-std.cpp`:

    exercises/04/homework/solutions/04-break-it-no-std.cpp: In function ‘int main()’:
    exercises/04/homework/solutions/04-break-it-no-std.cpp:10:5: error: ‘cout’ was not declared in this scope; did you mean ‘std::cout’?
       10 |     cout << "All systems go.\n";
          |     ^~~~
          |     std::cout
    In file included from exercises/04/homework/solutions/04-break-it-no-std.cpp:7:
    /usr/include/c++/15/iostream:65:18: note: ‘std::cout’ declared here
       65 |   extern ostream cout;          ///< Linked to standard output
          |                  ^~~~

`'cout' was not declared in this scope`, dengan saran untuk menulis
`std::cout`. `#include`-nya masih ada, jadi `std::cout` ada. Yang
kurang hanya nama lengkapnya.

Sekarang kamu bisa mengenali keempatnya saat terjadi tanpa sengaja.

| Perubahan | Jenis | Pesan pertama |
|---|---|---|
| hapus `int` | warning | `ISO C++ forbids declaration of 'main' with no type` |
| hapus `{` | error | `expected initializer before 'std'` |
| `Main` | error linker | `undefined reference to 'main'` |
| hapus `std::` | error | `'cout' was not declared in this scope` |
