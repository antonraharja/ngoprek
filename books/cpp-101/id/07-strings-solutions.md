# 07. String — Solusi PR

File solusinya ada di `exercises/07/homework/solutions/`.

## Soal 1 — Nama pengguna

**Cara memikirkannya.** Tiga potongan yang digabung dengan `+`. Tahunnya
berupa angka, jadi ubah menjadi teks sebelum dipotong.

```cpp
std::string username = first.substr(0, 1) + last + std::to_string(year).substr(2);
std::cout << username << "\n";
```

**Kesalahan umum.**

- `year % 100` memberikan angka 9, sehingga nama penggunanya berakhir
  dengan `9`, bukan `09`. Angka tidak punya nol di depan. Teks punya.
- `first[0] + last` memang bekerja, karena `char` bisa ditambahkan ke
  string. `first[0] + last[0]` tidak. Itu menjumlahkan dua `char`
  sebagai angka.

## Soal 2 — Nama file

**Cara memikirkannya.** Ekstensi ada setelah titik *terakhir*, jadi cari
dari belakang dengan `rfind`.

```cpp
auto dot = file.rfind('.');
std::cout << "name: " << file.substr(0, dot) << "\n";
std::cout << "extension: " << file.substr(dot + 1) << "\n";
```

**Kesalahan umum.**

- Memakai `find`, yang menghasilkan `holiday` dan `photo.jpg`.
- Lupa `+ 1`. Ekstensinya jadi diawali titik.

## Soal 3 — Sensor

**Cara memikirkannya.** Cari di mana kata itu dimulai. Panjangnya sudah
kamu ketahui. Lalu kamu butuh bintang sebanyak itu. `std::string(7, '*')`
membuat string berisi tujuh bintang, dan angka 7-nya boleh berapa saja.

```cpp
auto position = text.find(secret);
text.replace(position, secret.size(), std::string(secret.size(), '*'));
std::cout << text << "\n";
```

**Kesalahan umum.**

- Mengetik `"*******"`. Itu hanya benar untuk kata dengan tujuh
  karakter.

## Tantangan — Menukar nama

**Cara memikirkannya.** Pemisahnya adalah koma *dan* spasi, dua
karakter. Cari keduanya, dan lewati keduanya saat memotong nama depan.

```cpp
auto comma = name.find(", ");
std::string last = name.substr(0, comma);
std::string first = name.substr(comma + 2);
std::cout << first + " " + last << "\n";
```

**Kesalahan umum.**

- `comma + 1` menyisakan spasi di awal nama depan, jadi sepertinya tidak
  ada yang salah sampai kamu melihat ` Keiko`.
