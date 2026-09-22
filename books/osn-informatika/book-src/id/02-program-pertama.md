# 02. Program C++ pertama

Program C++ terpendek yang berguna berisi enam baris. Bab ini membedah
keenamnya, lalu menambahkan komentar dan cara membaca pesan error pertama.

## Bentuk dasar

```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Halo, OSN!" << endl;
    return 0;
}
```

Compile dan jalankan:

    g++ -std=c++17 -O2 -o halo exercises/02/01-halo.cpp
    ./halo

Keluaran:

    Halo, OSN!

Sekarang baris per baris.

| Baris                     | Tugasnya                                                    |
|---------------------------|-------------------------------------------------------------|
| `#include <iostream>`     | memasukkan pustaka masukan/keluaran, sumber `cout` dan `cin` |
| `using namespace std;`    | membuat nama-nama pustaka standar bisa ditulis tanpa `std::` |
| `int main() {`            | awal fungsi `main`, tempat program mulai dijalankan          |
| `cout << "Halo, OSN!" << endl;` | mencetak teks lalu pindah baris                        |
| `return 0;`               | memberi tahu sistem bahwa program selesai tanpa masalah      |
| `}`                       | akhir fungsi `main`                                          |

Tiga hal yang perlu diingat sejak sekarang:

- **Setiap pernyataan diakhiri titik koma (`;`).** Ini penyebab error paling
  sering bagi pemula.
- **`main` selalu ada.** Program tanpa `main` tidak bisa di-compile.
- **Huruf besar-kecil dibedakan.** `Cout` bukan `cout`, `Main` bukan `main`.

::: note
`using namespace std;` dipakai sepanjang buku ini karena memperpendek kode,
dan di lomba pemrograman kode yang pendek lebih cepat ditulis. Di proyek
perangkat lunak besar, banyak orang memilih menulis `std::cout` secara
lengkap. Keduanya benar.
:::

## Mencetak dengan `cout`

`cout` adalah "aliran keluaran". Tanda `<<` mendorong nilai ke aliran itu.
Beberapa nilai bisa didorong dalam satu pernyataan:

```cpp
int nilai = 90;
cout << "Nilai: " << nilai << endl;
```

Keluaran:

    Nilai: 90

`endl` memindahkan kursor ke baris baru. Alternatifnya adalah menulis `"\n"`
di dalam teks:

```cpp
cout << "baris satu\n";
cout << "baris dua\n";
```

Perbedaannya: `endl` juga memaksa keluaran langsung ditulis (*flush*),
sedangkan `"\n"` tidak. Untuk soal dengan keluaran sangat banyak, `"\n"`
lebih cepat. Buku ini memakai `"\n"` mulai Bagian 3.

Tanpa `endl` atau `"\n"`, keluaran menempel jadi satu baris:

```cpp
cout << "Halo";
cout << "OSN";
```

    HaloOSN

::: try-this
Buka `exercises/02/02-baris-dan-spasi.cpp`. Hapus satu `endl`, compile ulang,
dan lihat bagaimana dua baris menempel menjadi satu.
:::

## Karakter khusus

Beberapa karakter tidak bisa ditulis langsung di dalam tanda kutip. Untuk itu
ada *escape*, yaitu garis miring terbalik diikuti satu huruf:

| Tulis  | Hasil di layar          |
|--------|-------------------------|
| `\n`   | pindah baris            |
| `\t`   | satu tab                |
| `\"`   | tanda kutip ganda       |
| `\\`   | satu garis miring terbalik |

```cpp
cout << "Dia berkata \"siap\"\n";
cout << "Nama:\tBudi\n";
cout << "Folder: C:\\osn\n";
```

    Dia berkata "siap"
    Nama:	Budi
    Folder: C:\osn

## Komentar

Komentar adalah catatan untuk manusia; compiler melewatinya.

```cpp
// komentar satu baris

/* komentar
   beberapa baris */
```

Di lomba, komentar dipakai untuk mencatat *ide* penyelesaian, bukan
menerjemahkan kode baris per baris. Bandingkan:

```cpp
// menambahkan 1 ke i         <- tidak berguna
i++;

// sisa pembagian dipakai supaya nilai tetap di bawah 1e9+7
hasil %= MOD;
```

::: try-this
Buka `exercises/02/03-komentar.cpp`. Ubah satu baris kode menjadi komentar
dengan menambahkan `//` di depannya, compile ulang, lalu perhatikan baris
mana yang hilang dari keluaran.
:::

## Membaca pesan error

Compiler menolak kode yang salah tulis, lalu mencetak pesan. Pesan itu
panjang, tetapi bagian yang penting selalu ada di awal: **nama file, nomor
baris, nomor kolom, dan keterangan**.

Contoh kode salah:

```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Halo" << endl
    return 0;
}
```

Pesannya kira-kira:

    error.cpp: In function 'int main()':
    error.cpp:5:28: error: expected ';' before 'return'
        5 |     cout << "Halo" << endl
          |                            ^
          |                            ;
        6 |     return 0;
          |     ~~~~~~

Cara membacanya:

1. `error.cpp:5:28` — file `error.cpp`, baris 5, kolom 28.
2. `expected ';' before 'return'` — compiler ingin titik koma sebelum
   `return`.
3. Tanda `^` menunjuk posisinya.

Perhatikan: kesalahannya di baris 5, tetapi compiler baru sadar ketika sampai
baris 6. Jadi kalau baris yang ditunjuk terlihat benar, **periksa baris di
atasnya**.

Tiga pesan yang akan sering kamu temui:

| Pesan                                   | Artinya                                 |
|-----------------------------------------|------------------------------------------|
| `expected ';' before ...`               | ada titik koma yang hilang               |
| `'x' was not declared in this scope`    | variabel dipakai sebelum dibuat, atau salah eja |
| `expected '}' at end of input`          | ada kurung kurawal penutup yang kurang   |

::: warn
Compiler bisa mencetak puluhan baris error dari **satu** kesalahan. Selalu
perbaiki error paling atas dulu, lalu compile lagi. Sering kali sisanya
ikut hilang.
:::

## Pekerjaan rumah

::: homework
### Soal 1 — Biodata

Buka `exercises/02/homework/01-biodata.cpp`. Cetak empat baris: nama,
kelas, asal sekolah, dan satu kalimat alasan ingin ikut OSN. Pakai satu
pernyataan `cout` untuk setiap baris.

### Soal 2 — Kartu nama

Buka `exercises/02/homework/02-kartu-nama.cpp`. Cetak kotak dari karakter
`+`, `-`, dan `|` dengan namamu di tengah, misalnya:

    +----------------+
    |   Budi Santoso |
    +----------------+

Belum boleh memakai perulangan — tulis barisnya satu per satu.

### Soal 3 — Tabel dengan tab

Buka `exercises/02/homework/03-tabel-tab.cpp`. Cetak tabel tiga baris
berisi nama dan nilai tiga teman, dipisahkan `\t` sehingga kolomnya rapi.

### Soal 4 — Perbaiki error

Buka `exercises/02/homework/04-perbaiki-error.cpp`. File ini sengaja dibuat
gagal compile dan berisi tiga kesalahan. Compile, baca pesan pertama,
perbaiki satu kesalahan, compile lagi — sampai program berjalan dan mencetak
`Semua error sudah diperbaiki.`

### Tantangan — Kutipan berlapis

Buka `exercises/02/homework/05-kutipan.cpp`. Cetak persis baris berikut,
termasuk tanda kutip dan garis miringnya:

    Guru berkata: "tulis \n untuk pindah baris"
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](02-program-pertama-solutions.html).
