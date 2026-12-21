# 07. String — Solusi PR

File solusinya ada di `exercises/07/homework/solutions/`.

## Soal 1 — Nama pengguna

**Cara memikirkannya.** Tiga potongan yang digabung dengan `+`. Tahunnya
berupa angka, jadi ubah menjadi teks sebelum dipotong.

Tulis dulu ketiga potongannya secara terpisah:

| Potongan | Dari | Caranya |
|---|---|---|
| `b` | `first` | `first.substr(0, 1)`, satu karakter mulai dari posisi 0 |
| `santoso` | `last` | seluruh string |
| `09` | `year` | `std::to_string(year)` adalah `"2009"`, lalu `.substr(2)` |

`substr(2)` menyalin mulai dari posisi 2 sampai akhir. `"2009"` punya 4
karakter, jadi itu adalah dua karakter terakhir.

```cpp
std::string username = first.substr(0, 1) + last + std::to_string(year).substr(2);
std::cout << username << "\n";
```

`first.substr(0, 1)` adalah `std::string`, jadi `+` yang pertama
menggabung dua string, begitu juga setiap `+` sesudahnya.

**Dua percobaan yang salah.** Dari `exercises/07/13-username-wrong.cpp`:

```cpp
std::cout << first.substr(0, 1) + last + std::to_string(year % 100) << "\n";
std::cout << first[0] + last[0] << "\n";
```

    bsantoso9
    213

- Baris pertama memakai `year % 100`, yaitu angka 9. Angka tidak punya
  nol di depan, jadi teksnya menjadi `"9"`. Teks menyimpan setiap
  karakter yang diberikan kepadanya.
- Baris kedua menjumlahkan dua `char`. Seperti yang ditunjukkan Bab 5,
  `char` di dalam perhitungan adalah kodenya: `b` adalah 98 dan `s`
  adalah 115, dan 98 + 115 adalah 213. Tidak ada string yang terlibat
  sama sekali, jadi tidak ada yang digabung.

**Kesalahan umum.**

- `year % 100` memberikan angka 9, sehingga nama penggunanya berakhir
  dengan `9`, bukan `09`. Angka tidak punya nol di depan. Teks punya.
- `first[0] + last` memang bekerja, karena `char` bisa ditambahkan ke
  string. `first[0] + last[0]` tidak. Itu menjumlahkan dua `char`
  sebagai angka.

## Soal 2 — Nama file

**Cara memikirkannya.** Ekstensi ada setelah titik *terakhir*, jadi cari
dari belakang dengan `rfind`.

Posisi karakter-karakter yang penting di `holiday.photo.jpg`:

| Karakter | Posisi |
|---|---|
| `.` pertama | 7 |
| `.` terakhir | 13 |
| akhir teks | 17 karakter |

Namanya adalah semua yang ada sebelum posisi 13, yaitu 13 karakter:
`substr(0, 13)`. Ekstensinya dimulai satu posisi setelah titik:
`substr(14)`.

```cpp
auto dot = file.rfind('.');
std::cout << "name: " << file.substr(0, dot) << "\n";
std::cout << "extension: " << file.substr(dot + 1) << "\n";
```

Jumlah di `substr(0, dot)` benar karena posisi titik juga sama dengan
jumlah karakter di depannya.

**Percobaan yang salah.** Mencari dari depan. Dari
`exercises/07/14-file-name-find.cpp`:

    name: holiday
    extension: photo.jpg

Programnya berjalan tanpa keluhan dan mencetak hasil yang tampak masuk
akal. Hanya uji dengan dua titik yang memperlihatkan kesalahannya. Itu
alasan yang bagus untuk menguji dengan input yang tidak biasa, bukan
hanya dengan `photo.jpg`.

**Kesalahan umum.**

- Memakai `find`, yang menghasilkan `holiday` dan `photo.jpg`.
- Lupa `+ 1`. Ekstensinya jadi diawali titik.
- Tidak memikirkan nama file tanpa titik. `rfind` lalu mengembalikan
  `npos`. Bab 9 menunjukkan cara memeriksanya.

## Soal 3 — Sensor

**Cara memikirkannya.** Cari di mana kata itu dimulai. Panjangnya sudah
kamu ketahui. Lalu kamu butuh bintang sebanyak itu. `std::string(7, '*')`
membuat string berisi tujuh bintang, dan angka 7-nya boleh berapa saja.

Tiga langkah, masing-masing dengan satu fungsi:

1. `text.find(secret)` memberi posisinya, 16.
2. `secret.size()` memberi panjangnya, 7.
3. `replace(16, 7, stars)` membuang 7 karakter itu dan memasukkan
   bintangnya.

```cpp
auto position = text.find(secret);
text.replace(position, secret.size(), std::string(secret.size(), '*'));
std::cout << text << "\n";
```

    The password is *******, do not tell.

Karena bintangnya sama panjang dengan kata rahasianya, sisa kalimatnya
tetap di tempatnya.

**Bagaimana kalau katanya tidak ada?** Dari
`exercises/07/15-censor-missing.cpp`, dengan kata rahasia diganti
menjadi `tiger`:

    terminate called after throwing an instance of 'std::out_of_range'
      what():  basic_string::replace: __pos (which is 18446744073709551615) > this->size() (which is 37)
    Aborted (core dumped)

`find` mengembalikan `npos`, dan `replace` diminta mulai dari posisi
itu. `replace` memeriksa posisi awalnya, seperti `at()`, lalu
menghentikan program. Angka besar di pesan itu adalah `npos`. Kalau kamu
melihat 18446744073709551615 di sebuah error, `find` yang tidak
diperiksa adalah tersangka pertama.

**Kesalahan umum.**

- Mengetik `"*******"`. Itu hanya benar untuk kata dengan tujuh
  karakter.
- `std::string(secret.size(), "*")`, dengan tanda kutip ganda. Nilai
  kedua harus berupa `char`, dalam tanda kutip tunggal.

## Tantangan — Menukar nama

**Cara memikirkannya.** Pemisahnya adalah koma *dan* spasi, dua
karakter. Cari keduanya, dan lewati keduanya saat memotong nama depan.

| Bagian | Posisi | Caranya |
|---|---|---|
| `Tanaka` | 0 sampai 5 | `substr(0, comma)`, dengan `comma` bernilai 6 |
| `, ` | 6 dan 7 | dilewati |
| `Keiko` | 8 sampai akhir | `substr(comma + 2)` |

```cpp
auto comma = name.find(", ");
std::string last = name.substr(0, comma);
std::string first = name.substr(comma + 2);
std::cout << first + " " + last << "\n";
```

Tidak ada bagian kode yang bergantung pada panjang kedua nama. Hanya
pemisahnya yang tetap, dan itulah yang diminta oleh "nama apa pun yang
ditulis sebagai `Last, First`".

**Percobaan yang salah.** Mencari koma saja dan melewati satu karakter.
Dari `exercises/07/16-swap-names-wrong.cpp`, yang mencetak hasilnya di
antara kurung siku:

    [ Keiko Tanaka]

Tanpa kurung siku, spasi tambahan di awal mudah terlewat di terminal.
Kurung siku adalah kebiasaan murah untuk teks apa pun yang karakternya
harus tepat.

**Kesalahan umum.**

- `comma + 1` menyisakan spasi di awal nama depan, jadi sepertinya tidak
  ada yang salah sampai kamu melihat ` Keiko`.
- Memotong nama belakang dengan `substr(0, comma - 1)`. Jumlahnya sudah
  sama dengan banyaknya karakter sebelum koma, jadi cara ini kehilangan
  huruf terakhir: `Tanak`.
