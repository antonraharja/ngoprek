# Mini-proyek Bagian 5: Inventaris

Buat daftar stok sebuah toko kecil, berupa program dengan struct, class,
dan beberapa file.

## Apa yang harus dibuat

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

    $ cd projects/04-inventory/starter
    $ g++ -std=c++20 -Wall -Wextra -pedantic -o inventory main.cpp inventory.cpp
    $ ./inventory

## Mengapa class-nya tidak mencetak

`Inventory::add` mengembalikan `false` kalau ada yang salah. Fungsi itu
tidak mengatakannya sendiri kepada pengguna. Dengan begitu, aturan toko
terpisah dari cara program berbicara dengan pengguna. Class yang sama
nantinya bisa dipakai oleh program dengan jendela dan tombol, atau oleh
test otomatis.

## Petunjuk

- Cari sebuah barang dengan projection:

    ```cpp
    auto item = std::ranges::find(items_, name, &Item::name);
    ```

    Hasilnya adalah iterator. Kalau sama dengan `items_.end()`, barang
    itu tidak ada. Kalau tidak, `item->quantity` mengakses sebuah member.
    Tanda panah itu singkatan dari `(*item).quantity`.
- `items_.erase(item)` menghapus elemen yang ditunjuk iterator itu.
- Tulis dan uji `add` dan `list` dulu, baru `remove`.

## Ide pengembangan

- Perintah `low N` yang menampilkan barang dengan jumlah kurang dari N.
- Ganti vector-nya dengan `std::map<std::string, Item>`. Seharusnya hanya
  `inventory.h` dan `inventory.cpp` yang perlu banyak berubah. Bagaimana
  dengan `items()`?

Berikutnya [Bab 21, Pointer dan masa hidup](21-pointers.html).
