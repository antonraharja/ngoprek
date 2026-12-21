# Mini-proyek Bagian 7: Inventaris

Sebuah toko kecil mencatat stoknya: apa yang dijualnya, berapa banyak
masing-masing, dan berapa nilai semuanya. Proyek ini membangunnya
sebagai modul dengan gaya Bab 35, dengan alat-alat Bagian 7 di
dalamnya: struct yang memiliki memori heap, `enum` dengan tabel nama,
array struct yang bisa membesar dan diurutkan dengan `qsort`, dan tipe
opaque dengan interface yang terdokumentasi. Loop perintah di `main.c`
memakai modul itu hanya lewat header-nya.

## Apa yang harus dibuat

Program yang menyimpan inventaris berisi barang-barang. Setiap barang
punya:

- **nama**, unik di inventaris, boleh sepanjang apa pun;
- **kategori**: `food`, `drink`, `household` atau `stationery`;
- **jumlah**: berapa unit yang ada di stok;
- **harga** per unit, dalam rupiah.

**Nilai** sebuah barang adalah jumlahnya dikali harganya.

Program membaca satu perintah per baris, sesudah prompt `> `:

| Perintah | Yang dilakukan |
|---|---|
| `add <name>` | menambah barang baru; menanyakan kategori, jumlah dan harganya |
| `remove <name>` | menghapus sebuah barang |
| `find <name>` | menampilkan satu barang |
| `list` | menampilkan setiap barang dalam tabel |
| `sort name`, `sort category`, `sort value` | mengurutkan barang: menurut nama; menurut kategori, lalu nama; menurut nilai, tertinggi dulu, lalu nama |
| `total` | menampilkan jumlah barang dan total nilainya |
| `help` | mendaftar perintah-perintahnya |
| `quit` | berhenti dengan `Goodbye.` |

Perintah dan nama dibaca dalam huruf kecil, dan spasi berlebih
diabaikan, seperti di Petualangan Teks. Akhir input (Ctrl+D) juga
menghentikan program dengan `Goodbye.`, bahkan di tengah `add`.

Sebuah sesi dengan program yang sudah jadi, di-compile dengan
`-g -fsanitize=address`:

```bash
./inventory
```

Input:

```text
help
add Rice
food
20
12000
add green tea
drink
two
24
4500
add rice
add soap bar
cleaning
household
15
6000
add notebook
stationery
40
8500
add instant noodles
food
60
3500
list
sort value
list
find green tea
remove soap bar
remove soap bar
sort category
list
total
sell rice
quit
```

Output:

    Inventory. Type help for the commands.
    > help
    Commands:
      add <name>       add a new item (asks for the details)
      remove <name>    remove an item
      find <name>      show one item
      list             show every item
      sort <order>     sort by name, category or value
      total            show the number of items and their value
      help             show this list
      quit             stop
    > add Rice
    Category (food, drink, household, stationery): food
    Quantity: 20
    Price per unit: 12000
    Added rice.
    > add green tea
    Category (food, drink, household, stationery): drink
    Quantity: two
    Enter a whole number from 0 to 1000000.
    Quantity: 24
    Price per unit: 4500
    Added green tea.
    > add rice
    There is already an item called 'rice'.
    > add soap bar
    Category (food, drink, household, stationery): cleaning
    'cleaning' is not a category.
    Category (food, drink, household, stationery): household
    Quantity: 15
    Price per unit: 6000
    Added soap bar.
    > add notebook
    Category (food, drink, household, stationery): stationery
    Quantity: 40
    Price per unit: 8500
    Added notebook.
    > add instant noodles
    Category (food, drink, household, stationery): food
    Quantity: 60
    Price per unit: 3500
    Added instant noodles.
    > list
      #  Name             Category       Qty     Price       Value
      1  rice             food            20     12000      240000
      2  green tea        drink           24      4500      108000
      3  soap bar         household       15      6000       90000
      4  notebook         stationery      40      8500      340000
      5  instant noodles  food            60      3500      210000
    > sort value
    Sorted by value.
    > list
      #  Name             Category       Qty     Price       Value
      1  notebook         stationery      40      8500      340000
      2  rice             food            20     12000      240000
      3  instant noodles  food            60      3500      210000
      4  green tea        drink           24      4500      108000
      5  soap bar         household       15      6000       90000
    > find green tea
    green tea: drink, 24 at Rp4500, value Rp108000
    > remove soap bar
    Removed soap bar.
    > remove soap bar
    No item called 'soap bar'.
    > sort category
    Sorted by category.
    > list
      #  Name             Category       Qty     Price       Value
      1  instant noodles  food            60      3500      210000
      2  rice             food            20     12000      240000
      3  green tea        drink           24      4500      108000
      4  notebook         stationery      40      8500      340000
    > total
    4 items, total value Rp898000
    > sell rice
    Unknown command 'sell'. Type help for the commands.
    > quit
    Goodbye.

Jalannya berakhir tanpa laporan dari AddressSanitizer: setiap barang
dan setiap nama sudah dibebaskan.

## Susunan file

Kedua versinya ada di `projects/06-inventory/`:

    starter/
        input.c
        input.h
        inventory.c
        inventory.h
        main.c
    finished/
        input.c
        input.h
        inventory.c
        inventory.h
        main.c

- **`inventory.h` / `inventory.c`**: modul inventaris. Kategori, struct
  barang, `struct inventory` yang opaque, dan fungsi-fungsinya.
- **`input.h` / `input.c`**: membaca perintah, sebaris teks dan sebuah
  bilangan. `read_command` adalah yang dari Petualangan Teks, sekarang
  dengan parameter `char *`.
- **`main.c`**: loop perintah. Ia memutuskan apa yang dilakukan setiap
  perintah dan mencetak hasilnya, dan ia mengenal inventaris hanya
  lewat `inventory.h`.

Di folder `~/c-work`-mu, compile dan jalankan starter-nya dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o inventory projects/06-inventory/starter/main.c projects/06-inventory/starter/inventory.c projects/06-inventory/starter/input.c
    ./inventory

Starter-nya bisa di-compile dan dijalankan apa adanya. `main.c`,
`input.c`, `input.h` dan `inventory.h` sudah selesai; begitu juga
fungsi-fungsi kategori, `inventory_new`, `inventory_free`,
`inventory_find`, `inventory_count` dan `inventory_item` di
`inventory.c`. Pekerjaannya ada di empat fungsi di `inventory.c`,
masing-masing ditandai `TODO`:

- `inventory_add`, dengan dua fungsi pembantu yang kamu tulis di
  atasnya: `grow` dan `copy_string`;
- `inventory_remove`;
- `inventory_sort`, dengan tiga fungsi pembanding dan tabelnya;
- `inventory_total_value`.

Sampai fungsi-fungsi itu ditulis, `add` mencetak baris placeholder lalu
`Not enough memory.`, karena `inventory_add` yang belum selesai
mengembalikan `false`. Untuk menjalankan versi yang sudah jadi, pakai
perintah yang sama dengan `finished` sebagai ganti `starter`.

## Interface-nya

Mulailah dengan membaca `inventory.h`. Itulah rancangan modulnya, dan
semua yang lain mengikutinya. Tipe-tipenya:

```c
enum category {
    CATEGORY_FOOD,
    CATEGORY_DRINK,
    CATEGORY_HOUSEHOLD,
    CATEGORY_STATIONERY,
    CATEGORY_COUNT
};

enum sort_order { SORT_BY_NAME, SORT_BY_CATEGORY, SORT_BY_VALUE, SORT_ORDER_COUNT };

// One kind of item. The inventory owns every item and its name: callers
// only read items, through the const pointers the functions return.
struct item {
    char *name;
    enum category category;
    int quantity;
    int price;              // per unit, in rupiah
};

struct inventory;
```

Dua pilihan yang berbeda dibuat di sini, dengan sengaja:

- **`struct inventory` opaque.** Ia memiliki memori (array-nya dan
  setiap nama), dan punya aturan: namanya unik, dan `count` adalah
  jumlah barang yang terpakai. Hanya `inventory.c` yang bisa
  mengubahnya.
- **`struct item` terlihat.** `main.c` perlu mencetak setiap member
  sebuah barang, dan getter untuk masing-masing akan menambah empat
  fungsi yang tidak melakukan apa-apa. Fungsi-fungsinya menyerahkan
  `const struct item *`, jadi `main.c` bisa membaca barang tapi tidak
  bisa mengubahnya, dan komentarnya mengatakan bahwa inventaris yang
  memilikinya.

Fungsi-fungsinya, dengan urutan pemakaiannya:

| Fungsi | Mengembalikan |
|---|---|
| `inventory_new(void)` | inventaris baru, atau `NULL` |
| `inventory_free(inv)` | tidak ada; menerima `NULL` |
| `inventory_add(inv, name, category, quantity, price)` | `false` untuk nama yang sudah ada, atau memori tidak cukup |
| `inventory_remove(inv, name)` | `false` kalau barangnya tidak ada |
| `inventory_find(inv, name)` | `const struct item *`, atau `NULL` |
| `inventory_count(inv)` dan `inventory_item(inv, index)` | jumlah barang, dan barang nomor `index` |
| `inventory_sort(inv, order)` | tidak ada |
| `inventory_total_value(inv)` | `long long` |
| `item_value(item)` | `long long`: jumlah dikali harga |
| `category_name(category)`, `category_from_name(name, &category)` | nama sebuah kategori, dan kebalikannya |

`inventory_count` dan `inventory_item` membuat `main.c` bisa menelusuri
barang-barangnya tanpa tahu cara penyimpanannya. Modulnya tidak mencetak
apa pun: `main.c` yang memutuskan seperti apa tampilan daftarnya, dan
program lain bisa memakai modul yang sama dengan tata letak yang
berbeda.

Baca komentar di `inventory_find` dan `inventory_item`: pointer yang
dikembalikannya berlaku sampai perubahan berikutnya. Barang-barangnya
ada di array yang bisa membesar, dan sebuah add bisa me-`realloc`-nya
ke alamat lain (Bab 30). Jadi `main.c` langsung memakai setiap pointer
dan tidak pernah menyimpannya melewati satu perintah.

## Petunjuk

- **`struct inventory`** adalah daftar yang bisa membesar dari Bab 32
  dengan elemen `struct item`: `items`, `count` dan `capacity`. Ia
  sudah didefinisikan di starter.
- **`grow`** adalah `grow` dari modul stack di Bab 35, untuk
  `struct item`: mulai dengan 4, gandakan, `realloc` ke `bigger`, dan
  `sizeof *bigger` untuk ukuran satu barang.
- **`inventory_add`** memeriksa dengan urutan yang menepati janji
  "tidak mengubah apa pun kalau gagal": pertama nama ganda
  (`find_index`), lalu ruang di array (`grow`), lalu salinan nama
  (`copy_string`). Baru kalau ketiganya berhasil, ia mengisi
  `inv->items[inv->count]` dan menambah `count` dengan 1. `grow` yang
  berhasil sebelum penyalinan yang gagal menyisakan kapasitas lebih,
  yang tidak bisa dilihat pemanggil mana pun.
- **`inventory_remove`** membebaskan nama barangnya dulu, lalu
  menggeser setiap barang sesudahnya satu tempat ke bawah, loop
  penghapusan dari Bab 23, dengan assignment struct:
  `inv->items[i] = inv->items[i + 1];`. Ini menyalin pointer `name`,
  dan itu benar di sini: barangnya pindah, dan namanya ikut. Tidak ada
  yang dibebaskan dua kali, karena slot terakhir tidak dihitung lagi.
- **Fungsi pembandingnya** mengikuti contoh pengurutan di Bab 33:
  masing-masing menerima dua `const void *`, mengubahnya menjadi
  `const struct item *`, dan mengembalikan -1, 1 atau 0. Untuk kategori,
  bandingkan nilai enum dengan `<` dan `>`, jadi urutannya adalah
  urutan enum. Untuk nilai, nilai yang lebih tinggi lebih dulu. Kalau
  kunci utamanya sama, pakai `strcmp` pada namanya, supaya urutannya
  selalu sama.
- **Tabel fungsi pembanding**, diindeks dengan `enum sort_order`:

  ```c
  typedef int (*compare_fn)(const void *a, const void *b);

  static const compare_fn COMPARERS[SORT_ORDER_COUNT] = {
      [SORT_BY_NAME] = compare_names,
      ...
  };
  ```

  Typedef-nya ada di bagian atas starter. Lalu `inventory_sort` adalah
  satu pemanggilan `qsort` dengan `COMPARERS[order]`. Periksa `order`
  terhadap `SORT_ORDER_COUNT` dulu, dan jangan lakukan apa-apa untuk
  inventaris kosong: `items`-nya mungkin masih `NULL`.
- **`item_value`** meng-cast jumlahnya ke `long long` sebelum dikali.
  60 000 unit dengan harga Rp100 000 adalah 6 000 000 000, yang tidak
  muat di `int`. `inventory_total_value` juga menjumlahkan nilainya di
  `long long`.
- **Tabel kategori** di `inventory.c` memakai designated initialiser,
  `[CATEGORY_FOOD] = "food"`, seperti di Bab 33. `category_from_name`
  melakukan loop atas enum dan membandingkan setiap nama dengan
  `strcmp`.

## Men-test

Compile dengan `-g -fsanitize=address` sejak awal, seperti perintah di
atas. Sesudah setiap fungsi selesai, test perintah-perintah yang
memakainya, dan kasus-kasus yang tidak biasa:

- `add` dengan nama yang sudah ada, kategori yang tidak dikenal, dan
  jumlah yang bukan bilangan;
- `remove` untuk barang pertama, barang terakhir, satu-satunya barang,
  dan nama yang tidak ada;
- `sort` dan `list` pada inventaris kosong;
- lebih dari empat barang, supaya array-nya membesar paling tidak
  sekali;
- Ctrl+D di tengah `add`.

`free` yang terlupa di `inventory_remove` memberi output yang benar,
dan laporan kebocoran ketika program selesai:

```bash
./inventory
```

Input:

```text
add soap bar
household
15
6000
remove soap bar
quit
```

Output:

    Inventory. Type help for the commands.
    > add soap bar
    Category (food, drink, household, stationery): household
    Quantity: 15
    Price per unit: 6000
    Added soap bar.
    > remove soap bar
    Removed soap bar.
    > quit
    Goodbye.

    =================================================================
    ==301535==ERROR: LeakSanitizer: detected memory leaks

    Direct leak of 9 byte(s) in 1 object(s) allocated from:
        #0 0x7b5e2e92b60f in malloc ../../../../src/libsanitizer/asan/asan_malloc_linux.cpp:67
        #1 0x5ce6d92317ca in copy_string projects/06-inventory/finished/inventory.c:50
        #2 0x5ce6d9231ce8 in inventory_add projects/06-inventory/finished/inventory.c:123
        #3 0x5ce6d9230cb4 in add projects/06-inventory/finished/main.c:94
        #4 0x5ce6d923130e in main projects/06-inventory/finished/main.c:158
        #5 0x7b5e2e42a600 in __libc_start_call_main ../sysdeps/nptl/libc_start_call_main.h:59
        #6 0x7b5e2e42a717 in __libc_start_main_impl ../csu/libc-start.c:360
        #7 0x5ce6d9230404 in _start (/home/budi/c-work/inventory+0x3404) (BuildId: 8155d0adcc4b8497f92b5ca6d41652658763536e)

    SUMMARY: AddressSanitizer: 9 byte(s) leaked in 1 allocation(s).

9 byte adalah `soap bar` dan `'\0'`-nya: nama yang dimiliki barang yang
dihapus. Laporannya menunjukkan di mana blok itu dibuat (`copy_string`,
dipanggil dari `inventory_add`), bukan di mana blok itu seharusnya
dibebaskan; itu bagianmu untuk dicari.

::: note
Test dengan input yang diketik, seperti di atas. Kalau input datang
dari pipe (`printf '...' | ./inventory`), output `printf` disimpan di
buffer dan ditulis dalam potongan yang lebih besar, dan ketika
LeakSanitizer melaporkan kebocoran, ia mengakhiri program sebelum
buffer itu ditulis. Laporannya ada, tapi output program itu sendiri
hilang.
:::

Kamu juga bisa menulis program test untuk modulnya, dengan gaya
`test_stack.c` di Bab 35: `test_inventory.c` dengan satu fungsi per
perilaku, di-compile dengan `inventory.c` sebagai ganti `main.c` dan
`input.c`. Ia bisa memeriksa hal-hal yang lambat diperiksa dengan
tangan, seperti urutan sesudah setiap pengurutan.

## Apa yang belum boleh kamu gunakan

- File (Bab 36). Inventarisnya hilang ketika program selesai. Perintah
  `save` dan `load` butuh `fopen` dan kawan-kawannya.
- Argumen baris perintah (Bab 37), seperti nama file inventaris yang
  akan dibuka.
- `strtol` (Bab 38). `read_number` memakai `sscanf`, yang menerima
  `12abc` sebagai 12.

## Tantangan tambahan (opsional)

- Perintah `stock <name>` yang menanyakan perubahan jumlah (`-5` untuk
  lima terjual, `10` untuk sepuluh datang) dan menolak perubahan yang
  membuat jumlahnya negatif. Ini butuh fungsi baru di modul: tulis
  komentar dan prototype-nya di `inventory.h` dulu.
- Perintah `low` yang mendaftar barang dengan kurang dari 10 unit.
  Putuskan apakah itu tempatnya di modul atau di `main.c`.
- Ganti array yang bisa membesar di `inventory.c` dengan linked list
  (Bab 34), dengan urutan penambahan. `main.c` dan `inventory.h` sama
  sekali tidak boleh berubah. Fungsi mana yang sulit ditulis untuk
  sebuah list?

Tidak satu pun dari ini wajib untuk menyelesaikan proyeknya.

## Selesai?

Kalau setiap perintah bekerja seperti di sesi di atas, kasus-kasus yang
tidak biasa berperilaku benar, dan setiap jalan berakhir tanpa laporan
dari AddressSanitizer, proyeknya selesai. Halaman berikutnya adalah
mini-proyek [Pertarungan Monster](project-monster-battle.html).
