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

Sekarang keenam baris itu dibedah lebih dalam, karena kerangka ini akan
kamu ketik ratusan kali.

**`#include <iostream>`.** Tanda `#` menandai perintah untuk tahap
prapengolahan di Bab 01: sebelum kode diterjemahkan, isi berkas `iostream`
disalin ke tempat baris ini berada. Di dalamnya ada keterangan tentang
`cout` dan `cin`. Tanpa baris ini, compiler tidak tahu `cout` itu apa dan
menolak dengan `'cout' was not declared in this scope`. Baris `#include`
tidak diakhiri titik koma — ia bukan pernyataan C++, melainkan perintah
untuk prapengolah.

**`using namespace std;`.** Pustaka standar menaruh semua namanya di dalam
satu wadah nama bernama `std`, supaya tidak bentrok dengan nama buatanmu
sendiri. Nama lengkap `cout` sebenarnya `std::cout`. Baris ini berkata
"kalau ada nama yang tidak kukenal, cari juga di dalam `std`", sehingga
`std::` boleh dihilangkan.

**`int main()`.** Sistem operasi butuh satu titik masuk: satu fungsi yang
dijalankan lebih dulu. Di C++ namanya selalu `main`. Kata `int` di depannya
berarti `main` mengembalikan sebuah bilangan bulat kepada sistem operasi,
dan kurung `()` adalah daftar parameternya — kosong, karena `main` di buku
ini tidak menerima apa-apa.

**Kurung kurawal `{ }`.** Sepasang kurung kurawal menandai satu **blok**:
sekumpulan pernyataan yang dianggap satu kesatuan. Isi `main` adalah blok.
Nanti `if`, `for`, dan fungsi lain juga memakai blok yang sama bentuknya.
Setiap `{` wajib punya pasangan `}`.

**`return 0;`.** Angka yang dikembalikan `main` disebut *kode keluar*:
`0` berarti "selesai tanpa masalah", nilai lain berarti ada yang salah.
Penilai daring membaca angka ini — program yang berakhir dengan kode selain
`0` dinilai *Runtime Error* walaupun keluarannya sudah benar.

::: note
Kerangka lima baris ini sama untuk hampir setiap soal OSN. Ketik ulang dari
awal setiap kali berlatih, jangan disalin-tempel, sampai jari hafal. Peserta
yang harus berpikir dulu untuk menulis kerangkanya kehilangan waktu di menit
pertama lomba, saat pikiran justru masih paling segar.
:::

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

### Teks dan nilai adalah dua hal berbeda

Apa pun yang berada di dalam tanda kutip ganda dicetak **apa adanya**. Apa
pun yang berada di luarnya **dihitung dulu**, baru dicetak:

```cpp
cout << "1 + 2" << "\n";     // teks
cout << 1 + 2 << "\n";       // perhitungan
```

    1 + 2
    3

Kesalahan sebaliknya juga sering terjadi: nilai yang dicetak berdempetan
karena tidak ada spasi yang ikut dicetak. Spasi di antara `<<` tidak ikut
tercetak — spasi harus ditulis sebagai teks:

```cpp
int a = 3, b = 4;
cout << a << b << "\n";        // 34
cout << a << " " << b << "\n"; // 3 4
```

::: try-this
Buka <a class="src-link" href="../exercises/02/02-baris-dan-spasi.cpp" target="_blank" rel="noopener"><code>exercises/02/02-baris-dan-spasi.cpp</code></a>. Hapus satu `endl`, compile ulang,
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
Buka <a class="src-link" href="../exercises/02/03-komentar.cpp" target="_blank" rel="noopener"><code>exercises/02/03-komentar.cpp</code></a>. Ubah satu baris kode menjadi komentar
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

Contoh kedua, salah huruf besar-kecil:

```cpp
int nilai = 90;
cout << Nilai << "\n";
```

    salah.cpp: In function 'int main()':
    salah.cpp:6:13: error: 'Nilai' was not declared in this scope; did you mean 'nilai'?
        6 |     cout << Nilai << "\n";
          |             ^~~~~
          |             nilai

Compiler bahkan menebak maksudmu di baris terakhir: `did you mean 'nilai'`.
Pesan `was not declared in this scope` hampir selalu berarti salah satu dari
tiga hal — salah eja, salah huruf besar-kecil, atau variabelnya memang belum
dibuat.

Contoh ketiga, kurung kurawal penutup yang hilang:

    salah2.cpp: In function 'int main()':
    salah2.cpp:6:14: error: expected '}' at end of input
        6 |     return 0;
          |              ^
    salah2.cpp:4:12: note: to match this '{'
        4 | int main() {
          |            ^

Perhatikan baris `note:` di bawahnya: compiler menunjukkan `{` mana yang
belum punya pasangan. Baris `note:` sering lebih berguna daripada baris
`error:` itu sendiri, jadi jangan berhenti membaca di baris pertama.

::: note
Kebiasaan yang mempercepat semuanya: **compile setiap selesai menulis lima
sampai sepuluh baris**, jangan menunggu seluruh program jadi. Satu kesalahan
di antara sepuluh baris baru mudah ditemukan; tiga kesalahan di antara
delapan puluh baris saling menutupi dan menghasilkan pesan yang
membingungkan.
:::

## Kesalahan yang paling sering

| Yang tertulis                       | Akibatnya                                   |
|-------------------------------------|---------------------------------------------|
| titik koma hilang                   | `expected ';' before ...` di baris berikutnya |
| `Cout`, `Main`, `Int`               | `was not declared in this scope`            |
| `#include <iostream>;`              | titik koma tidak perlu pada baris `#include` |
| kutip pembuka tanpa kutip penutup   | `missing terminating " character`           |
| `{` tanpa `}`                       | `expected '}' at end of input`              |
| `cout << Halo;` (tanpa tanda kutip) | dianggap nama variabel, bukan teks          |
| `cout >> x;`                        | arah tanda salah; `cout` memakai `<<`       |

## Ringkasan

- Kerangka wajib setiap program: `#include <iostream>`,
  `using namespace std;`, `int main() { ... return 0; }`.
- `cout << nilai;` mencetak; `<<` boleh dirangkai berkali-kali dalam satu
  pernyataan.
- Di dalam tanda kutip dicetak apa adanya, di luar tanda kutip dihitung
  dulu.
- `"\n"` dan `endl` sama-sama memindahkan baris; `"\n"` lebih cepat untuk
  keluaran yang banyak.
- Escape yang perlu dihafal: `\n`, `\t`, `\"`, `\\`.
- Baca pesan error dari **atas**, perhatikan nomor baris dan kolomnya, dan
  periksa juga baris di atas baris yang ditunjuk.

## Pekerjaan rumah

::: homework
### Soal 1 — Biodata

Buka <a class="src-link" href="../exercises/02/homework/01-biodata.cpp" target="_blank" rel="noopener"><code>exercises/02/homework/01-biodata.cpp</code></a>. Cetak empat baris: nama,
kelas, asal sekolah, dan satu kalimat alasan ingin ikut OSN. Pakai satu
pernyataan `cout` untuk setiap baris.

### Soal 2 — Kartu nama

Buka <a class="src-link" href="../exercises/02/homework/02-kartu-nama.cpp" target="_blank" rel="noopener"><code>exercises/02/homework/02-kartu-nama.cpp</code></a>. Cetak kotak dari karakter
`+`, `-`, dan `|` dengan namamu di tengah, misalnya:

    +----------------+
    |   Budi Santoso |
    +----------------+

Belum boleh memakai perulangan — tulis barisnya satu per satu.

### Soal 3 — Tabel dengan tab

Buka <a class="src-link" href="../exercises/02/homework/03-tabel-tab.cpp" target="_blank" rel="noopener"><code>exercises/02/homework/03-tabel-tab.cpp</code></a>. Cetak tabel tiga baris
berisi nama dan nilai tiga teman, dipisahkan `\t` sehingga kolomnya rapi.

### Soal 4 — Perbaiki error

Buka <a class="src-link" href="../exercises/02/homework/04-perbaiki-error.cpp" target="_blank" rel="noopener"><code>exercises/02/homework/04-perbaiki-error.cpp</code></a>. File ini sengaja dibuat
gagal compile dan berisi tiga kesalahan. Compile, baca pesan pertama,
perbaiki satu kesalahan, compile lagi — sampai program berjalan dan mencetak
`Semua error sudah diperbaiki.`

### Tantangan — Kutipan berlapis

Buka <a class="src-link" href="../exercises/02/homework/05-kutipan.cpp" target="_blank" rel="noopener"><code>exercises/02/homework/05-kutipan.cpp</code></a>. Cetak persis baris berikut,
termasuk tanda kutip dan garis miringnya:

    Guru berkata: "tulis \n untuk pindah baris"
:::

Bingung atau sudah selesai? Buka
[halaman pembahasan PR](02-program-pertama-solutions.html).
