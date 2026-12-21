# 03. Halo, Dunia

Ini program pertama, `exercises/03/01-hello.cpp`:

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, world!\n";
    return 0;
}
```

Compile dan jalankan dari folder `cpp-work`:

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o hello exercises/03/01-hello.cpp
    $ ./hello
    Hello, world!

Setiap file contoh memuat perintah compile-nya sendiri di komentar paling
atas, jadi kamu bisa menyalinnya.

## Baris demi baris

`#include <iostream>` memasukkan bagian standard library yang menangani
input dan output. Tanpa baris itu compiler tidak tahu apa itu `std::cout`.

`int main() {` memulai **fungsi main**. Setiap program C++ punya tepat
satu `main`, dan program dimulai dari sana. Kurung kurawal `{` dan `}`
menandai awal dan akhirnya.

`std::cout << "Hello, world!\n";` mencetak teks:

- `std::cout` adalah output standar, biasanya terminalmu. Dibaca
  "si-aut", dari *character output*.
- `<<` mengirim apa yang ada di kanannya ke output di kirinya.
- Teks ditulis di antara tanda kutip ganda dan disebut **string**.
- `\n` adalah **newline**. Karakter ini mengakhiri baris output.
- Titik koma `;` mengakhiri pernyataan.

`return 0;` mengakhiri program dan memberi tahu sistem bahwa program
berhasil. Di `main` kamu boleh menghilangkannya, dan hasilnya sama. Buku
ini menuliskannya.

`std::` di depan sebuah nama berarti nama itu milik **standard library**,
kumpulan besar alat yang disertakan bersama C++.

::: note
Banyak tutorial menulis `using namespace std;` supaya bisa menghilangkan
`std::`. Baris itu menarik masuk semua nama dari library, dan nama-nama
itu bisa bentrok dengan namamu. Buku ini selalu menulis `std::`, seperti
kebanyakan kode profesional.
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

Program hanya pindah ke baris baru di tempat yang ada `\n`. Spasi juga
tidak ditambahkan untukmu, karena itu `"Score: "` diakhiri dengan spasi.

::: try-this
Hapus `\n` pertama di file ini, lalu compile dan jalankan lagi. Apa yang
terjadi pada output-nya? Ingat, kamu harus meng-compile setelah setiap
perubahan.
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

Kalau teksnya punya banyak backslash atau tanda kutip, pakai **raw
string**: `R"(...)"`. Semua yang ada di antara tanda kurung dipertahankan
seperti yang diketik.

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

## Komentar dan tata letak

**Komentar** adalah catatan untuk manusia. Compiler mengabaikannya:

```cpp
// One line. Everything after the two slashes is ignored.
std::cout << "Go\n";  // It can also follow code.

/* A block comment can
   cover several lines. */
```

Komentar yang baik menjelaskan *mengapa*, bukan *apa*. `// print Go` di
atas baris itu tidak menambah apa-apa. `// the judge waits for this word`
menambah informasi.

Compiler juga mengabaikan spasi berlebih dan baris kosong. Manusia tidak.
Beri indentasi empat spasi untuk kode di dalam kurung kurawal dan tulis
satu pernyataan per baris.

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
