# Mini-proyek Bagian 6: Petualangan Teks

Buat game kecil di mana pemain berjalan melewati ruangan dan mengumpulkan
barang. Ruangan-ruangannya saling menunjuk, jadi ini proyek tentang
pointer dan kepemilikan.

## Apa yang harus dibuat


    Hall
    Dust lies on the floor. A clock has stopped at four.
    Exits: down north
    > go down
    The door is locked.
    > go north

    Kitchen
    It smells of old soup.
    Exits: east south
    There is a spoon here.
    > go east

    Garden
    The grass is as high as your knees.
    Exits: west
    There is a key here.
    > take key
    You take the key.
    > bag
    key
    1 items
    > go west

    Kitchen
    It smells of old soup.
    Exits: east south
    There is a spoon here.
    > go south

    Hall
    Dust lies on the floor. A clock has stopped at four.
    Exits: down north
    > go down

    Vault
    Gold everywhere.
    Exits: up
    You win.

Persyaratan:

- Paling sedikit empat ruangan, terhubung dua arah.
- Perintah `go DIRECTION`, `take ITEM`, `bag`, `look`, dan `quit`.
- Satu pintu yang hanya terbuka dengan sebuah barang, dan satu cara untuk
  menang.
- Tidak ada pesan dari sanitizer.

## File

`starter/` dan `finished/` di `projects/05-text-adventure/` berisi
`world.h`, `world.cpp`, dan `main.cpp`. Di starter, `world.h` dan
`add_room` sudah lengkap.

    $ cd projects/05-text-adventure/starter
    $ g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o adventure main.cpp world.cpp
    $ ./adventure

## Siapa pemilik ruangannya?

```cpp
struct Room {
    std::string name;
    std::string description;
    std::map<std::string, Room*> exits;  // direction to room, not owned
    std::vector<std::string> items;
};
```

Dapur punya pintu keluar ke aula, dan aula punya pintu keluar ke dapur.
Keduanya tidak bisa saling memiliki. Jadi `World` memiliki semua ruangan,
dan pintu keluarnya adalah pointer biasa yang hanya melihat.

Mengapa `std::vector<std::unique_ptr<Room>>`, dan bukan
`std::vector<Room>`? Vector yang membesar memindahkan elemennya, dan
semua pintu keluar akan menjadi dangling pointer. Dengan `unique_ptr`,
hanya pointer kecilnya yang berpindah. Ruangannya tetap di tempat.

Pintu keluar valid selama world-nya ada, dan di `main` world dibuat
paling awal dan dihancurkan paling akhir.

## Buat selangkah demi selangkah

1. `connect`, dan `describe` dengan pintu keluarnya.
2. `go`. Ruangan saat ini adalah `Room*`, karena bisa berganti.
3. `take` dan `bag`.
4. Pintu yang terkunci dan akhir permainan.

## Petunjuk

- `room.exits.find(direction)` mengembalikan iterator ke sebuah pasangan.
  `exit->first` adalah arahnya dan `exit->second` adalah `Room*`-nya.
  Bandingkan dulu dengan `room.exits.end()`.
- Jangan pakai `room.exits[direction]` untuk mencari sesuatu. Itu
  menambahkan pintu keluar yang menuju `nullptr`.

## Ide pengembangan

- `drop ITEM`.
- Ruangan yang deskripsinya berbeda pada kunjungan kedua.
- Perintah `map` yang menampilkan ruangan yang sudah dikunjungi.

Berikutnya [Bab 25, Pewarisan](25-inheritance.html).
