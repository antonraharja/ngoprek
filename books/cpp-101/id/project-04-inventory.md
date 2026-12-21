# Mini-proyek Bagian 5: Inventaris

Buat daftar stok sebuah toko kecil, berupa program dengan struct, class,
dan beberapa file.

## Apa yang harus dibuat

Input:

```text
add rice 20 14000
add eggs 30 2500
add rice 5 14500
remove eggs 12
remove eggs 50
list
quit
```

Output:

    Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit
    > add rice 20 14000
    > add eggs 30 2500
    > add rice 5 14500
    > remove eggs 12
    > remove eggs 50
    Cannot remove 50 x eggs.
    > list
    Item           Qty     Price       Value
    eggs            18      2500       45000
    rice            25     14500      362500
    Total                             407500
    > quit

Persyaratan:

- Menambahkan barang yang sudah ada menaikkan jumlahnya dan memasang
  harga yang baru.
- Mengambil lebih banyak daripada yang ada menghasilkan pesan dan tidak
  mengubah apa pun. Barang dengan jumlah 0 hilang dari daftar.
- Daftarnya urut menurut nama dan menampilkan nilai setiap barang serta
  totalnya.
- Class `Inventory` tidak pernah membaca input atau mencetak. Hanya
  `main.cpp` yang melakukannya.

Ikuti sesi di atas baris demi baris sebelum kamu mulai. Setelah
`add rice` yang kedua, ada 25 unit beras dengan harga baru 14500, jadi
nilainya 25 × 14500 = 362500. Telurnya berkurang dari 30 menjadi 18.
`remove eggs` yang kedua meminta 50 dan ditolak, jadi jumlahnya tetap
18. Totalnya adalah jumlah kedua nilai itu.

## File

Folder `starter/` dan `finished/` di `projects/04-inventory/` berisi
empat file yang sama:

| File | Isi |
|---|---|
| `item.h` | struct `Item` |
| `inventory.h` | class `Inventory` |
| `inventory.cpp` | isi fungsi-fungsinya |
| `main.cpp` | perintah-perintahnya |

Di starter, `item.h` dan `inventory.h` sudah lengkap. Baca keduanya dulu.
Isinya menjelaskan apa yang harus kamu buat.

```cpp
// All the items of the shop. Names are unique.
#pragma once

#include "item.h"

#include <string>
#include <vector>

class Inventory {
public:
    // Adds pieces. A new name creates an item; a known one gets the
    // new price. False if the quantity or the price is not valid.
    bool add(const std::string& name, int quantity, long long price);

    // Takes pieces out; an item that reaches 0 is erased. False for an
    // unknown name, a quantity of 0 or less, or more than there is.
    bool remove(const std::string& name, int quantity);

    long long total_value() const;
    const std::vector<Item>& items() const { return items_; }

private:
    std::vector<Item> items_;
};
```

Komentar di atas setiap fungsi adalah kontraknya: apa yang dilakukan
fungsi itu dan kapan ia mengembalikan `false`. Tugasmu di
`inventory.cpp` adalah membuat badan fungsinya memenuhi kontrak itu.
`main.cpp` akan mengandalkannya.

Starter-nya bisa di-compile dan dijalankan, tetapi hanya mengenal
`quit`:

Input:

```text
add rice 20 14000
quit
```

Output:

    Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit
    > add rice 20 14000
    Unknown command: add
    > Unknown command: rice
    > Unknown command: 20
    > Unknown command: 14000
    > quit
    0 items

`add` tidak dikenal, begitu juga `rice`, `20`, dan `14000`: loop-nya
membaca satu kata setiap kali, dan setiap kata dianggap sebagai
perintah. Tahap 1 menangani
`add` beserta tiga nilainya; tahap 6 membuat perintah yang tidak dikenal
melewati sisa barisnya.

## Pilihan rancangan

Beberapa keputusan sudah diambil di kedua header. Masing-masing punya
alasan.

- **Struct untuk `Item`, class untuk `Inventory`.** Kombinasi nama,
  jumlah, dan harga apa pun sudah merupakan barang yang valid. Aturannya
  ("nama tidak boleh kembar", "tidak ada jumlah 0") berlaku untuk
  seluruh koleksi, jadi class yang memegang koleksi itulah yang
  melindunginya.
- **Harganya `long long`, dalam rupiah utuh.** Tidak ada desimal, jadi
  tidak ada kesalahan pembulatan. `long long` karena total nilai sebuah
  toko bisa melewati 2147483647, `int` terbesar.
- **`items()` mengembalikan reference `const` ke vector-nya.**
  `main.cpp` bisa membaca setiap barang untuk daftarnya, tanpa copy,
  tetapi tidak bisa mengubahnya. Setiap perubahan melewati `add` dan
  `remove`, yang memeriksanya.
- **`add` dan `remove` mengembalikan `bool`.** Class-nya melaporkan
  apakah operasinya berhasil. `main.cpp` yang memutuskan apa yang
  disampaikan kepada pengguna. Dua pesan berbeda untuk dua kesalahan
  berbeda mudah ditambahkan nanti, di satu tempat.

## Mengapa class-nya tidak mencetak

`Inventory::add` mengembalikan `false` kalau ada yang salah. Fungsi itu
tidak mengatakannya sendiri kepada pengguna. Dengan begitu, aturan toko
terpisah dari cara program berbicara dengan pengguna. Class yang sama
nantinya bisa dipakai oleh program dengan jendela dan tombol, atau oleh
test otomatis.

Ada sisi praktisnya juga. Class yang mencetak sulit diperiksa: kamu
harus membaca layarnya. Class yang mengembalikan `true` atau `false`
bisa diperiksa dengan beberapa baris kode. Bab 29 menunjukkan cara
menulis pemeriksaan seperti itu sebagai test.

## Bangun secara bertahap

Compile dan jalankan setelah setiap tahap. Langkah kecil yang berjalan
lebih berharga daripada langkah besar yang mungkin berjalan.

**Tahap 1: `add` untuk nama baru.** Di `inventory.cpp`, buat `add`
menolak jumlah 0 atau kurang dan harga negatif. Untuk nama yang belum
ada di vector, tambahkan `Item` baru. Di `main.cpp`, tangani perintah
`add`: baca nama, jumlah, dan harganya dengan `std::cin`, lalu panggil
`inventory.add`. Uji dengan dua barang yang berbeda. Pesan di akhir
starter, `2 items`, menunjukkan bahwa hal itu berhasil sebelum kamu
punya `list`.

**Tahap 2: `list`.** Cetak judul kolom dan satu baris per barang, dengan
`std::format` dan lebar yang tetap, seperti di sesi di atas. Cetak nilai
setiap baris sebagai jumlah × harga. Biarkan totalnya 0 dulu. Uji bahwa
kolom-kolomnya tetap lurus dengan nama 12 huruf dan harga yang besar.
Lebar adalah batas bawah, bukan batas atas: nama yang lebih panjang
dicetak utuh dan mendorong sisa barisnya ke kanan. Setelah `list` berjalan, hapus baris di akhir `main.cpp` yang
mencetak jumlah barang; program yang sudah jadi tidak mencetaknya.

**Tahap 3: `add` untuk nama yang sudah ada, dan urutannya.** Kalau
namanya sudah ada, naikkan jumlahnya dan pasang harga yang baru. Jaga
vector tetap terurut menurut nama: urutkan setelah menambahkan barang
baru, dengan projection seperti di Bab 17. Uji dengan tiga baris
pertama dari sesi di atas. Beras harus muncul sekali, dengan 25 unit.

**Tahap 4: `total_value`.** Sebuah loop atas barang-barangnya, yang
menjumlahkan jumlah × harga. Cetak hasilnya di baris terakhir `list`.
Periksa dengan angka-angka dari sesi tadi.

**Tahap 5: `remove`.** Cari barangnya. Tolak nama yang tidak dikenal,
jumlah 0 atau kurang, dan jumlah yang melebihi stok. Selain itu,
kurangi jumlahnya, dan hapus barangnya kalau jumlahnya mencapai 0. Di
`main.cpp`, cetak pesan kalau `remove` mengembalikan `false`. Uji empat
kasus: nama yang tidak dikenal, terlalu banyak, sebagian stok, dan
seluruh stok.

**Tahap 6: input yang salah.** Ketik `add rice lots 100`. Membaca
jumlahnya gagal, dan `std::cin` tetap berada dalam fail state (Bab 8)
sampai di-reset. Reset dan lewati sisa barisnya dengan `clear` dan
`ignore`, seperti di Bab 10, lalu cetak cara memakai perintah itu.
Lakukan hal yang sama untuk perintah yang tidak dikenal, supaya
kata-kata lainnya tidak dibaca sebagai perintah.

Begini program yang sudah selesai menjawab kasus-kasus dari tahap 5 dan
6:

Input:

```text
add salt 0 1000
add rice lots 100
remove tea 1
add tea 2 9000
remove tea 2
sell tea
list
quit
```

Output:

    Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit
    > add salt 0 1000
    The quantity must be above 0 and the price not below 0.
    > add rice lots 100
    Usage: add NAME QUANTITY PRICE
    > remove tea 1
    Cannot remove 1 x tea.
    > add tea 2 9000
    > remove tea 2
    > sell tea
    Unknown command: sell
    > list
    Item           Qty     Price       Value
    Total                                  0
    > quit

- `add salt 0 1000` ditolak oleh class-nya. `main.cpp` menjelaskan
  alasannya.
- `add rice lots 100` sama sekali tidak bisa dibaca. Itu masalah
  input-nya, bukan masalah toko, jadi `main.cpp` menanganinya tanpa
  memanggil class-nya.
- `remove tea 2` mengambil semua teh, jadi barangnya hilang dan daftar
  kembali kosong.
- `sell tea` tidak dikenal. Sisa barisnya, `tea`, dilewati, jadi tidak
  dianggap sebagai perintah berikutnya.

## Petunjuk

- Cari sebuah barang dengan projection:

    ```cpp
    auto item = std::ranges::find(items_, name, &Item::name);
    ```

    Hasilnya adalah iterator. Kalau sama dengan `items_.end()`, barang
    itu tidak ada. Kalau tidak, `item->quantity` mengakses sebuah member.
    Tanda panah itu singkatan dari `(*item).quantity`, dengan `*` pada
    iterator dari Bab 16. Bab 21 memakai `->` lagi, dengan pointer.
- `items_.erase(item)` menghapus elemen yang ditunjuk iterator itu.
- Tulis dan uji `add` dan `list` dulu, baru `remove`.
- Periksa input untuk `remove` sebelum kamu memakai iterator-nya.
  Dengan nama yang tidak dikenal, `item` sama dengan `items_.end()`, dan
  `item->quantity` akan membaca melewati ujung vector.
- `push_back` di `add` bisa memindahkan semua elemen ke memori baru.
  Iterator dari sebelumnya lalu tidak valid lagi, dan memakainya adalah
  undefined behaviour. Pengurutan membuat iterator tetap valid, tetapi
  memindahkan barang-barangnya, jadi iterator lama bisa menunjuk ke
  barang lain. Selesaikan semua pekerjaan dengan iterator sebelum kamu
  mengubah vector-nya, atau cari barangnya lagi.
- `std::cin >> name >> quantity >> price` bernilai `false` kalau salah
  satu dari ketiganya gagal. Pakai sebagai kondisi sebuah `if`, seperti
  di Bab 10.

## Daftar periksa pengujian

Sebelum kamu menganggapnya selesai, coba setiap input ini dan
bandingkan dengan persyaratannya:

| Input | Yang diharapkan |
|---|---|
| `add rice 20 14000`, lalu `add rice 5 14500` | satu baris beras, 25 unit, harga 14500 |
| `add salt 0 1000` | ditolak, tidak ada yang ditambahkan |
| `add salt 3 -5` | ditolak, tidak ada yang ditambahkan |
| `remove eggs 50` dengan 18 telur | ditolak, tetap 18 |
| `remove eggs 18` dengan 18 telur | telur hilang dari daftar |
| `remove tea 1` tanpa teh | ditolak |
| `add rice lots 100` | pesan cara pakai, program tetap berjalan |
| nama ditambahkan sebagai `tea`, `eggs`, `rice` | ditampilkan sebagai eggs, rice, tea |

## Ide pengembangan

- Perintah `low N` yang menampilkan barang dengan jumlah kurang dari N.
- Ganti vector-nya dengan `std::map<std::string, Item>`. Seharusnya hanya
  `inventory.h` dan `inventory.cpp` yang perlu banyak berubah. Bagaimana
  dengan `items()`?
- Perintah `price NAME PRICE` yang hanya mengubah harga. Haruskah itu
  menjadi member function baru, atau bisakah `add` dengan jumlah 0
  melakukannya? Lihat apa yang dijanjikan `add` di komentarnya sebelum
  kamu memutuskan.

Berikutnya [Bab 21, Pointer dan masa hidup](21-pointers.html).
