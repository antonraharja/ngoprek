# 04. Membaca error compiler

Semua orang yang menulis C++ mendapat error compiler setiap hari. Yang
perlu dipelajari bukan cara menghindarinya, melainkan cara membacanya.
File-file di `exercises/04/` sengaja dibuat rusak.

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

Versi g++ milikmu mungkin memakai kata-kata yang sedikit berbeda atau
mencetak lebih banyak catatan di bawahnya. Yang kamu butuhkan adalah file,
baris, dan kalimat pertamanya.

::: try-this
Compile `exercises/04/02-misspelled.cpp` sendiri, pergi ke baris yang
disebutnya, perbaiki katanya, lalu compile lagi.
:::

## Error atau warning

- **Error** berarti tidak ada program yang dibuat. Kalau ada program lama
  dengan nama yang sama, `./name` menjalankan program lama itu.
- **Warning** berarti program berhasil dibuat, tetapi ada yang tampak
  salah.

`exercises/04/04-warning.cpp` membuat nilai bernama `lives` dan tidak
pernah memakainya:

    exercises/04/04-warning.cpp: In function ‘int main()’:
    exercises/04/04-warning.cpp:9:9: warning: unused variable ‘lives’ [-Wunused-variable]
        9 |     int lives = 3;
          |         ^~~~~

Nama di dalam kurung siku adalah opsi warning itu, berguna sebagai kata
kunci pencarian. Perlakukan warning seperti error yang harus diperbaiki.
Warning biasanya benar.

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

## Include yang kurang

`exercises/04/03-missing-include.cpp` tidak punya `#include <iostream>`:

    exercises/04/03-missing-include.cpp: In function ‘int main()’:
    exercises/04/03-missing-include.cpp:8:10: error: ‘cout’ is not a member of ‘std’
        8 |     std::cout << "Ready.\n";
          |          ^~~~
    exercises/04/03-missing-include.cpp:1:1: note: ‘std::cout’ is defined in header ‘<iostream>’; this is probably fixable by adding ‘#include <iostream>’
      +++ |+#include <iostream>
        1 | // Chapter 04 example: a missing #include. This file does not compile,

Catatannya memberi tahu baris mana yang harus ditambahkan. Ingat pesan
ini. Kamu akan melihatnya setiap kali memakai alat dari library dan lupa
header-nya.

## Cara kerja yang berhasil

1. **Gulir ke atas sampai error pertama.** Satu kesalahan bisa
   menyebabkan banyak pesan. Pesan-pesan berikutnya sering hanya efek
   samping.
2. **Baca file, baris, dan pesannya.** Pergi ke baris itu.
3. **Perbaiki satu hal itu dan compile lagi.**
4. Ulangi.

Kalau kamu tidak bisa melihat kesalahannya, cari pesan itu di internet
tanpa nama file dan nama variabelmu sendiri.

| Pesan memuat | Penyebab yang umum |
|---|---|
| `expected ';'` | titik koma kurang |
| `was not declared in this scope` | nama salah ketik, atau belum dibuat sebelum baris ini |
| `is not a member of 'std'` | salah ketik, atau `#include` yang kurang |
| `missing terminating " character` | string tanpa tanda kutip penutup |
| `expected '}' at end of input` | kurung kurawal penutup kurang |

## Saat bisa di-compile tetapi tetap salah

Compiler memeriksa apakah kodenya mengikuti aturan C++. Compiler tidak
bisa tahu apa yang kamu inginkan. Program yang bisa di-compile tetapi
memberi jawaban salah punya **kesalahan logika**, atau **bug**. Untuk yang
seperti itu, pakai penelusuran dari Bab 1, atau cetak nilai-nilainya di
sepanjang jalan untuk melihat di mana mulai salah.

## PR

::: homework
### Soal 1 — Perbaiki satu

Compile `exercises/04/homework/01-fix-one.cpp`. File itu punya satu
kesalahan. Baca error pertamanya, perbaiki, lalu jalankan programnya.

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
