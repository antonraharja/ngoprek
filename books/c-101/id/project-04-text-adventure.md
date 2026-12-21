# Mini-proyek Bagian 5: Petualangan Teks

Proyek terbesar sejauh ini. Proyek ini memakai semua ide Bagian 5
(fungsi, array, array 2D, `static`, dan program yang dipecah menjadi
modul) untuk membuat petualangan teks kecil: pemain berjalan melewati
ruangan dengan mengetik perintah seperti `go north` dan `take torch`.

## Apa yang harus dibuat

Program yang, ketika dijalankan:

1. Menempatkan pemain di ruangan awal dan mendeskripsikannya.
2. Mengulang:
    - Menampilkan prompt `> ` dan membaca sebuah perintah.
    - Menjalankan perintahnya:
        - `look` mendeskripsikan ruangan saat ini lagi.
        - `go <arah>` bergerak lewat sebuah jalan keluar (north, south,
          east, west, up, down) dan mendeskripsikan ruangan barunya.
        - `take <benda>` mengambil benda yang ada di ruangan.
        - `inv` (atau `inventory`) menampilkan apa yang dibawa pemain.
        - `quit` menghentikan permainan.
3. Menang ketika pemain mengambil `gold coin`: mencetak pesan kemenangan
   lalu berhenti.
4. Berhenti dengan `Goodbye.` ketika input berakhir (Ctrl+D).

Deskripsi ruangan terdiri dari nama, deskripsi, benda yang ada di sana
(hanya kalau ada), dan jalan keluarnya:

Input:

```text
go north
take torch
go east
inv
quit
```

Output:

    -- Forest Path --
    You are on a moss covered forest path. Birdsong drifts on the air.
    Exits: north
    > go north
    -- Clearing --
    A small clearing of wildflowers.
    Items here: torch
    Exits: south, east
    > take torch
    You pick up the torch.
    > go east
    -- Cave Entrance --
    A cool, damp cave mouth opens below you.
    Items here: rope
    Exits: west, down
    > inv
    You are carrying: torch
    > quit
    Goodbye.

Menang, dari awal:

    > go north
    ...
    > go east
    ...
    > go down
    -- Treasure Chamber --
    Crystals glitter on the walls. In the centre stands a stone pedestal.
    Items here: gold coin
    Exits: up
    > take gold coin
    You pick up the gold coin.
    You found the treasure! You win!

Perintah yang tidak berhasil:

    > go west
    You cannot go that way.
    > go sideways
    'sideways' is not a direction.
    > take rope
    There is no rope here.
    > dance
    I do not understand 'dance'.

Perintah dibaca dalam huruf kecil, jadi `GO North` juga berhasil, dan
spasi berlebih diabaikan. Baris kosong hanya memunculkan prompt lagi.

## Susunan file

Programnya punya tiga bagian, masing-masing dengan tugasnya sendiri:

- **`world.h` / `world.c`**: dunianya. Nama ruangan, deskripsi, jalan
  keluar, dan benda, semuanya di array yang `static` di `world.c`. File
  lain hanya bisa menjangkaunya lewat fungsi-fungsi di `world.h`.
- **`input.h` / `input.c`**: membaca perintah dan memecahnya menjadi
  kata kerja dan argumen.
- **`main.c`**: loop permainan, yang menentukan apa yang dilakukan setiap
  perintah.

Kedua versi ada di `projects/04-text-adventure/`:

    starter/
        input.c
        input.h
        main.c
        world.c
        world.h
    finished/
        input.c
        input.h
        main.c
        world.c
        world.h

Di folder `~/c-work`-mu, compile dan jalankan starter dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o adventure projects/04-text-adventure/starter/main.c projects/04-text-adventure/starter/world.c projects/04-text-adventure/starter/input.c
    ./adventure

Starter bisa langsung di-compile dan dijalankan. Ia mencetak nama dan
deskripsi ruangan, lalu baris pengganti, dan `quit` menghentikannya.
`input.c`, `input.h`, dan `world.h` sudah selesai. Pekerjaannya ada di
empat tempat:

- `world.c`: sisa `world_describe` (baris benda dan jalan keluar) dan
  `world_print_inventory`.
- `main.c`: `go_to` dan `take`.

Loop perintah di `main` sudah ditulis untukmu. Baca dulu: loop itu
menunjukkan bagaimana fungsi-fungsinya dimaksudkan untuk dipakai. Untuk
memainkan versi jadinya, pakai perintah yang sama dengan `finished` di
tempat `starter`.

## Bagaimana dunianya disimpan

Belum ada struct (Bab 31), jadi sebuah ruangan bukan satu nilai.
Sebagai gantinya, setiap jenis informasi punya array sendiri, dan
**nomor ruangan adalah indeks** ke semuanya: ruangan `1` adalah
Clearing, `ROOM_NAMES[1]` namanya, dan `ROOM_TEXTS[1]` deskripsinya.
Ruangan dinomori mulai dari 0, jadi ruangan awal adalah `0`.

Jalan keluar disimpan di array 2D dengan satu baris per ruangan dan satu
kolom per arah:

```c
// EXITS[room][direction] is the room that exit leads to.
static const int EXITS[ROOM_COUNT][DIRECTION_COUNT] = {
    //  north    south    east     west     up       down
    {   1,       NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM },  // Forest Path
    {   NO_ROOM, 0,       2,       NO_ROOM, NO_ROOM, NO_ROOM },  // Clearing
    {   NO_ROOM, NO_ROOM, NO_ROOM, 1,       NO_ROOM, 3       },  // Cave Entrance
    {   NO_ROOM, NO_ROOM, NO_ROOM, NO_ROOM, 2,       NO_ROOM },  // Treasure Chamber
};
```

Pergi ke timur dari Clearing adalah `EXITS[1][2]`, yaitu `2`, Cave
Entrance. `NO_ROOM` adalah `-1`, angka yang tidak pernah menjadi nomor
ruangan.

Benda punya nama di `ITEM_NAMES` dan tempat di `item_room`: nomor ruangan
tempat benda itu berada. Mengambil benda mengubah tempatnya menjadi
`NO_ROOM`, yang berarti "dibawa pemain". Jadi inventory bukan daftar
terpisah: inventory adalah semua benda yang tempatnya `NO_ROOM`.

`item_room` adalah satu-satunya array yang berubah, jadi hanya array itu
yang tidak `const`.

## Petunjuk

- **Ukurannya berupa `#define`** di bagian atas `world.c`: `ROOM_COUNT`,
  `DIRECTION_COUNT`, `ITEM_COUNT`. Ketiganya menentukan ukuran array di
  luar fungsi, hal yang tidak bisa dilakukan `const int` (Bab 25).
  Ketiganya ada di `world.c`, bukan di header, karena tidak ada file lain
  yang membutuhkannya. `START_ROOM` dan `NO_ROOM` ada di `world.h`,
  karena `main.c` memakainya.
- **Items here.** Loop semua benda dan cetak yang `item_room[item] ==
  room`. Untuk mendapat koma *di antara* nama, hitung berapa yang sudah
  kamu cetak: sebelum yang pertama, cetak `Items here: `; sebelum yang
  lainnya, cetak `, `. Kalau hitungannya masih `0` sesudah loop, jangan
  cetak apa pun, kalau tidak, akhiri barisnya.
- **Exits.** Pola yang sama, atas arah, dengan
  `EXITS[room][direction] != NO_ROOM`. Setiap ruangan punya setidaknya
  satu jalan keluar, jadi `Exits:` selalu dicetak. Arahnya keluar dalam
  urutan `DIRECTION_NAMES`.
- **Inventory.** Pola yang sama lagi, dengan
  `item_room[item] == NO_ROOM`, dan `You are carrying nothing.` kalau
  hitungannya tetap `0`.
- **`go_to`** menerima ruangan tempat pemain berada dan arah yang
  diketik, lalu **mengembalikan** ruangan tempat pemain berada
  sesudahnya: ruangan baru, atau ruangan yang sama kalau gagal pindah.
  `main` menyimpannya dengan `room = go_to(room, arg);`. Fungsi tidak bisa
  mengubah variabel `room` milik `main` sendiri (pass by value, Bab 21),
  jadi mengembalikannya adalah caranya.
- **`take`** mengembalikan `bool`: `true` hanya kalau pemain baru saja
  mengambil harta karunnya. `main` lalu keluar dari loop dengan `break`.
- `world_find_direction` dan `world_find_item` mengembalikan `-1` untuk
  "tidak ditemukan", pola mencari dari Bab 23.
- Rantai `if` di `main` membandingkan string dengan `strcmp(...) == 0`.
  Bentuknya rantai, bukan `switch`: `switch` tidak bisa membandingkan
  string.

## Apa yang belum boleh kamu gunakan

- Struct (Bab 31). Satu struct per ruangan akan menyimpan nama,
  deskripsi, dan jalan keluarnya bersama-sama; untuk sekarang, array
  paralel sudah cukup.
- Pointer dan string (Bab 26 dan 28). Fungsi tidak mengembalikan teks; `world.c` mencetak
  nama-namanya sendiri, dan `main.c` bekerja dengan angka.

## Tantangan tambahan (opsional)

- Tambahkan perintah `drop <benda>`: kebalikan dari `take`. Perintah ini
  butuh fungsi baru di `world.c` dan prototype-nya di `world.h`.
- Terima `n`, `s`, `e`, `w`, `u`, `d` saja sebagai bentuk singkat
  `go north` dan seterusnya.
- Kunci jalan turun dari Cave Entrance sampai pemain membawa `torch`,
  dengan pesan `It is too dark to go down.`
- Tambahkan ruangan kelima. Hitung berapa tempat di `world.c` yang harus
  kamu ubah, dan perhatikan bahwa `main.c` sama sekali tidak perlu
  diubah.

Tidak satu pun dari ini wajib untuk menyelesaikan proyek.

## Selesai?

Kalau kamu bisa berjalan melewati setiap ruangan, melihat benda dan
jalan keluar tercantum dengan benar, mengambil benda, menampilkannya
dengan `inv`, dan menang dengan gold coin, proyeknya selesai, begitu
juga Bagian 5. Lanjut ke [Bab 26 — Pointer](26-pointers.html), yang
memulai Bagian 6.
