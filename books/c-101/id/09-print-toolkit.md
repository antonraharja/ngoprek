# 09. Perintah cetak

Sejak Bab 07, `printf` dan `puts` adalah jendela kamu ke dalam program yang
sedang berjalan. Sejauh ini kamu hanya memberinya teks biasa. `printf` bisa
melakukan jauh lebih banyak: mengisi nilai, merapikan kolom, dan mencetak
karakter yang tidak bisa diketik langsung ke dalam string. Bab ini
mengumpulkan trik-trik yang akan kamu gunakan dari sini.

Contoh pendek hanya menampilkan baris yang masuk ke dalam `main`. Program
lengkapnya tetap butuh `#include <stdio.h>`, `int main(void)`, kurung kurawal,
dan `return 0;` di sekelilingnya.

## `puts` dan `printf` sekali lagi

Ada dua perbedaan di antara keduanya yang penting.

- `puts` mencetak teksnya lalu **selalu** menambahkan baris baru.
- `printf` mencetak persis apa yang kamu berikan, tidak lebih. Baris baru
  hanya muncul kalau kamu menulis `\n`.

Jadi satu baris bisa dibangun dari beberapa panggilan `printf`:

```c
printf("Loading");
printf("... done\n");
```

Output:

    Loading... done

Kedua panggilan berada di baris yang sama karena yang pertama tidak diakhiri
dengan `\n`.

## Penanda: `%s` dan `%d`

Huruf `f` pada `printf` berarti "formatted". Argument pertama adalah
**format string**. Di dalamnya boleh ada **penanda** (*placeholder*), yang
juga disebut *conversion specifier*: sebuah `%` diikuti satu huruf. Setelah
format string datang nilai-nilainya, dipisahkan koma, dan `printf`
menaruhnya di tempat penanda, secara berurutan.

- `%s` menandai tempat untuk string.
- `%d` menandai tempat untuk bilangan bulat.

```c
printf("%s has %d HP at level %d\n", "Keiko", 95, 7);
```

Output:

    Keiko has 95 HP at level 7

Penanda pertama mendapat nilai pertama, penanda kedua mendapat nilai kedua,
dan seterusnya. `"Keiko"` masuk ke `%s`, `95` ke `%d` pertama, `7` ke `%d`
kedua. Angka ditulis tanpa tanda kutip: `95` adalah angka, `"95"` adalah
string.

`printf` tidak menambahkan spasi sendiri. Setiap spasi, koma, dan kata di
antara penanda adalah bagian dari format string, jadi kamu yang menentukan
persis seperti apa barisnya.

## Bilangan desimal: `%f` dan `%.2f`

Angka dengan titik desimal, seperti `1.5`, menggunakan `%f`. Secara default
`%f` mencetak enam digit di belakang titik. Untuk memilih jumlah digitnya,
taruh titik dan sebuah angka di antara `%` dan `f`:

```c
printf("%f\n", 1.5);
printf("%.2f\n", 1.5);
printf("%.1f\n", 3.14159);
printf("%.2f\n", 2.999);
```

Output:

    1.500000
    1.50
    3.1
    3.00

Nilainya **dibulatkan** ke jumlah digit yang kamu minta, jadi `2.999` dengan
dua digit menjadi `3.00`. `%.2f` adalah yang kamu pakai untuk harga.

## Satu karakter: `%c`

Satu karakter ditulis di antara tanda kutip **tunggal**, `'A'`, dan dicetak
dengan `%c`. Tanda kutip ganda membuat string, meskipun isinya hanya satu
karakter.

```c
printf("Grade: %c%c\n", 'A', '+');
```

Output:

    Grade: A+

## Tanda persen: `%%`

Karena `%` memulai sebuah penanda, tanda persen di dalam format string
ditulis `%%`:

```c
printf("Progress: %d%%\n", 75);
```

Output:

    Progress: 75%

Satu `%` saja di dalam format string adalah kesalahan, meskipun terlihat tidak
berbahaya. `printf("100% done\n")` membaca `% d` sebagai penanda (spasi boleh
ada di antara `%` dan `d`), tidak menemukan nilai untuknya, lalu mencetak
sesuatu seperti `100 191075880one`. Angka itu adalah apa pun yang kebetulan
ada di memori. GCC memberi warning untuk ini, seperti yang ditunjukkan
Bab 10. `puts("100% done")` tidak bermasalah, karena `puts` tidak mencari
penanda.

::: try-this
Buka `exercises/09/01-placeholders.c`. Program ini mencetak satu baris untuk
setiap jenis penanda. Compile dan jalankan. Lalu ubah `%.2f` menjadi `%.3f`,
dan `75` menjadi `100`, lalu jalankan lagi.
:::

## Escape sequence

Beberapa karakter tidak bisa diketik langsung ke dalam string. Baris baru
akan mengakhiri baris kode, dan `"` akan mengakhiri string. C menuliskannya
sebagai **backslash** diikuti huruf atau simbol, yang disebut **escape
sequence**:

| Tulis | Hasilnya |
|---|---|
| `\n` | baris baru |
| `\t` | tab |
| `\"` | tanda kutip ganda |
| `\\` | satu backslash |

```c
puts("She said \"hi\"");
puts("C:\\Users\\Keiko\\Documents");
```

Output:

    She said "hi"
    C:\Users\Keiko\Documents

Escape sequence adalah bagian dari string itu sendiri, bukan bagian dari
`printf`, jadi bekerja sama saja di `puts`. Path Windows adalah jebakan yang
umum: path Linux memakai `/`, tapi setiap `\` di dalam path Windows harus
ditulis `\\`.

Tab berpindah ke **tab stop** berikutnya, yang di sebagian besar terminal ada
setiap 8 kolom. Hasilnya hanya rapi selama setiap potongan teks lebih pendek
dari 8 karakter:

```c
printf("Name\tLevel\n");
printf("Keiko\t7\n");
printf("Christopher\t12\n");
```

Output:

    Name    Level
    Keiko   7
    Christopher     12

`Christopher` panjangnya 11 karakter, melewati tab stop pertama, jadi tab-nya
melompat ke tab stop kedua dan kolomnya rusak. Lebar field, di bagian
berikutnya, tidak punya masalah ini.

## Lebar field dan perataan

Angka di antara `%` dan hurufnya menentukan **lebar field**: jumlah karakter
paling sedikit yang dipakai nilainya. Nilai yang lebih pendek diisi spasi di
kiri, sehingga menjadi **rata kanan**. Tanda `-` sebelum angka mengisi spasi
di kanan, sehingga menjadi **rata kiri**. Kurung siku di bawah ini adalah teks
biasa, hanya untuk menunjukkan letak spasi pengisinya:

```c
printf("[%5d]\n", 42);
printf("[%-5d]\n", 42);
printf("[%8s]\n", "Keiko");
printf("[%-8s]\n", "Keiko");
printf("[%8.2f]\n", 3.5);
printf("[%3s]\n", "Amara");
```

Output:

    [   42]
    [42   ]
    [   Keiko]
    [Keiko   ]
    [    3.50]
    [Amara]

`%8.2f` menggabungkan keduanya: lebar 8 karakter, dua digit di belakang
titik. Baris terakhir menunjukkan bahwa lebar adalah batas minimum. Nilai yang
lebih panjang dari lebarnya dicetak utuh, tidak pernah dipotong, dan mendorong
sisa baris ke kanan.

## Membangun tabel yang rapi

Dengan lebar field, setiap baris tabel bisa memakai format string yang sama.
Kolom teks biasanya rata kiri dan kolom angka rata kanan, supaya digit
satuannya sejajar:

```c
printf("%-8s %5s %5s\n", "Name", "Level", "HP");
printf("%-8s %5d %5d\n", "Keiko", 7, 95);
printf("%-8s %5d %5d\n", "Bo", 12, 140);
printf("%-8s %5d %5d\n", "Amara", 3, 8);
```

Output:

    Name     Level    HP
    Keiko        7    95
    Bo          12   140
    Amara        3     8

Baris judul memakai `%5s` di tempat baris data memakai `%5d`, sehingga kata
judul berada di tepi kanan kolom yang sama dengan angkanya. Pilih lebar setiap
kolom supaya muat untuk nilai terpanjang di kolom itu, judul termasuk.

::: try-this
Buka `exercises/09/02-aligned-table.c`. Compile dan jalankan. Lalu tambahkan
satu baris untuk karakter bernama `Christopher` dan lihat kolom pertama rusak.
Lebarkan `%-8s` menjadi `%-12s` di setiap baris untuk memperbaikinya.
:::

## `puts` atau `printf`: mana yang digunakan?

Keduanya boleh. Panduan kasar:

- **`puts`**: baris teks tetap yang diakhiri baris baru. Tidak ada yang perlu
  diisi, tidak ada `%` yang perlu dikhawatirkan.
- **`printf`**: kalau barisnya punya nilai yang perlu diisi, butuh lebar field,
  atau tidak boleh diakhiri baris baru.

```c
puts("Game over");               // Game over
printf("%s wins\n", "Keiko");    // Keiko wins
```

## Angka bukan teks angkanya

Dua baris ini mencetak hal yang sama, tapi keduanya tidak sama:

```c
printf("%d\n", 7);     // the number seven
printf("%s\n", "7");   // a string containing the character 7
```

Keduanya menampilkan `7`, tapi yang satu angka dan yang lain teks: *tipe* yang
berbeda. Penanda harus cocok dengan tipe nilainya. `%d` dengan string, atau
`%s` dengan angka, adalah kesalahan. GCC memberi warning saat program
di-compile, tapi tetap membuat programnya, dan program itu mencetak nilai yang
salah atau berhenti. Bab 10 menunjukkan warning tersebut. Kamu akan mengenal
tipe dengan benar di Bagian 3.

## PR

File PR ada di `exercises/09/homework/`. Setiap starter bisa langsung
di-compile dan dijalankan, dan mencetak baris pengganti. Ganti baris itu dengan
kodemu sendiri.

::: homework
### Soal 1 — Baris yang rapi

Buka `exercises/09/homework/01-polished-line.c`. Cetak baris ini dengan tepat:

    Keiko has 95 HP at level 7

dengan **satu** panggilan `printf`, menggunakan `%s` dan `%d` untuk `"Keiko"`,
`95`, dan `7`. Spasinya harus cocok persis.

### Soal 2 — Label harga

Buka `exercises/09/homework/02-price-tag.c`. Cetak baris ini dengan tepat:

    Coffee: 3.50 (10% off)

dengan satu panggilan `printf`, menggunakan penanda untuk `"Coffee"`, `3.5`,
dan `10`.

### Soal 3 — Tanda kutip dan backslash

Buka `exercises/09/homework/03-escapes.c`. Cetak dua baris ini dengan tepat,
satu panggilan `puts` per baris:

    Keiko said "Windows reaches Ubuntu at \\wsl.localhost\Ubuntu"
    Done.

### Soal 4 — Tabel stat

Buka `exercises/09/homework/04-stat-table.c`. Cetak tabel dengan baris judul
`Name`, `Attack`, `Defense` dan tiga baris ini:

| Name | Attack | Defense |
|---|---|---|
| Keiko | 12 | 8 |
| Bo | 7 | 15 |
| Amara | 20 | 3 |

Buat nama rata kiri dalam 8 karakter dan angka rata kanan dalam 7 karakter,
dengan satu spasi di antara kolom. Satu panggilan `printf` per baris.

### Tantangan — Kwitansi

Buka `exercises/09/homework/05-receipt.c`. Tiga item punya harga: apple
berharga 3.50, bread berharga 2.25, milk berharga 4.00. Cetak kwitansi: satu
baris per item dengan nama rata kiri dan harga rata kanan dengan dua digit di
belakang titik, satu baris tanda hubung, lalu baris `Total` dengan format yang
sama. Biarkan C menghitung totalnya dengan menulis `3.50 + 2.25 + 4.00`
sebagai argument; jangan ketik jawabannya sebagai angka.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](09-print-toolkit-solutions.html).
