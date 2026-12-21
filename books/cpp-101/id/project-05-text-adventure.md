# Mini-proyek Bagian 6: Petualangan Teks

Buat game kecil di mana pemain berjalan melewati ruangan dan mengumpulkan
barang. Ruangan-ruangannya saling menunjuk, jadi ini proyek tentang
pointer dan kepemilikan.

## Apa yang harus dibuat

`describe` mencetak baris kosong sebelum setiap ruangan, untuk
memisahkannya dari perintah sebelumnya. Blok di bawah ini tidak
menampilkan baris kosong pertama di layar.

Input:

```text
go down
go north
go east
take key
bag
go west
go south
go down
```

Output:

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
    1 item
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

Peta versi yang sudah jadi:

```
   Kitchen ---east/west--- Garden
      |                    (key)
 north/south
      |
    Hall
      |
   down/up
      |
    Vault (locked, needs the key)
```

## File

`starter/` dan `finished/` di `projects/05-text-adventure/` berisi
`world.h`, `world.cpp`, dan `main.cpp`. Di starter, `world.h` dan
`add_room` sudah lengkap.

```bash
cd projects/05-text-adventure/starter
g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o adventure main.cpp world.cpp
./adventure
```

Starter-nya bisa di-compile dan dijalankan. Ia menampilkan ruangan
pertama dan mengenal satu perintah:

Input:

```text
look
quit
```

Output:

    Hall
    Dust lies on the floor. A clock has stopped at four.
    > look
    I do not understand "look".
    > quit

Proyek ini sengaja dibagi menjadi dua bagian. `world.h` dan `world.cpp`
tahu tentang ruangan dan pintu, dan tidak tahu apa pun tentang pemain
atau perintah. `main.cpp` berisi game-nya: pemain, perintah, dan
aturannya. Kamu bisa mengubah aturan tanpa menyentuh world-nya, dan
baris compile-nya menyebutkan kedua file `.cpp`, seperti di Bab 20.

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

Setiap bagian dari rancangan ini menjawab sebuah pertanyaan:

| Pertanyaan | Pilihan | Alasan |
|---|---|---|
| siapa pemilik sebuah ruangan? | `World`, lewat `unique_ptr` | pemiliknya satu, dan ruangannya tidak pernah berpindah |
| bagaimana sebuah ruangan menyebut tetangganya? | `Room*` di pintu keluarnya | hanya melihat, dan pintu keluar bisa diubah belakangan |
| bagaimana pintu keluar ditemukan? | `std::map` dari arah ke ruangan | pencarian berdasarkan nama, dan `describe` menampilkannya dalam urutan yang tetap |
| apa yang dikembalikan `add_room`? | `Room&` | ruangannya selalu ada, jadi tidak ada kasus `nullptr` |
| apa yang diterima `connect`? | dua `Room&` | pintu butuh dua ruangan yang sungguhan |
| di mana pemainnya? | `Room* here` di dalam pemain | berganti di setiap `go` |
| apa yang dibawa pemain? | `std::vector<std::string>` | barang hanya berupa nama, dan urutan pengambilannya tetap tersimpan |

`add_room` bisa mengembalikan reference hanya karena ada `unique_ptr`.
Reference itu menunjuk ke object `Room` di heap, bukan ke elemen
vector, dan object itu tetap di tempatnya selagi vector-nya membesar.

::: try-this
Buktikan poin terakhir itu. Di salinan versi yang sudah jadi, ubah
`rooms_` di `world.h` menjadi `std::vector<Room>`, dan di `add_room`
masukkan `Room{}` lalu ambil `rooms_.back()` secara langsung. Compile
dengan sanitizer dan mulai game-nya. AddressSanitizer melaporkan
`heap-use-after-free` di `connect`, sebelum ruangan pertama
ditampilkan: reference-reference di `main` diambil sebelum vector
memindahkan ruangan-ruangannya.
:::

## Buat selangkah demi selangkah

Compile dan mainkan setelah setiap langkah, dengan sanitizer menyala.
Sebuah langkah selesai kalau game-nya berperilaku seperti yang
dijelaskan dan tidak ada pesan sanitizer yang muncul.

1. `connect`, dan `describe` dengan pintu keluarnya.
2. `go`. Ruangan saat ini adalah `Room*`, karena bisa berganti.
3. `take` dan `bag`.
4. Pintu yang terkunci dan akhir permainan.

### Langkah 1: pintu

`connect` menyimpan dua pointer: `&b` di pintu keluar `a` dengan kunci
`direction`, dan `&a` di pintu keluar `b` dengan kunci `back`. Lalu
lengkapi `describe` dengan satu baris yang menampilkan pintu keluarnya,
dan satu baris untuk setiap barang. Lakukan loop atas map-nya dengan
structured binding, seperti di Bab 15.

Uji: mulai game-nya. Aula harus menampilkan `Exits: north`. Tambahkan
`connect` kedua dari aula di `main` dan periksa bahwa kedua arah muncul,
dalam urutan abjad. Lalu tambahkan ruangan-ruangan lain yang kamu
inginkan.

### Langkah 2: berjalan

Buat struct `Player` dengan `Room* here` dan isi dengan aula. `go`
mencari arahnya di pintu keluar `here`. Kalau ada, `here` menjadi
ruangan di balik pintu itu, dan ruangan baru itu dideskripsikan. Kalau
tidak ada, katakan begitu dan tetap di tempat.

Perintah yang diikuti sebuah kata, seperti `go north`, membaca kata
pertama ke `command` dan kata kedua dengan satu `std::cin >> word` lagi.

Uji: berjalanlah ke setiap ruangan dan kembali. Coba arah yang tidak
ada, misalnya `go west` di aula, dan periksa bahwa kamu tetap di
tempatmu. Lalu `look` harus mendeskripsikan ruangan tempat kamu berada,
bukan aula.

### Langkah 3: barang

Taruh barang di beberapa ruangan di `main`. `take` mencari di barang
milik `here` dengan `std::ranges::find`. Kalau barangnya ada, masukkan
ke tas lalu hapus dari ruangannya. `bag` menampilkan apa yang kamu
bawa.

Uji: ambil sebuah barang, `look`, dan periksa bahwa barang itu sudah
tidak ada di ruangan. `take` lagi barang yang sama: game-nya harus
mengatakan bahwa barang itu tidak ada di sini. Ambil barang yang tidak
pernah ada. Lalu `bag` harus menampilkan persis apa yang sudah kamu
ambil.

### Langkah 4: tujuan

Pilih satu ruangan sebagai tujuan dan satu barang sebagai kuncinya. Di
`go`, sebelum berpindah, periksa apakah ruangan tujuannya adalah ruangan
yang terkunci dan pemain tidak membawa kuncinya. Loop utama berakhir
saat pemain sampai di tujuan.

Uji: coba pintu yang terkunci tanpa kunci, lalu ambil kuncinya dan coba
lagi. Uji juga `quit` dan Ctrl + D di prompt. Keduanya harus mengakhiri
game dengan rapi, tanpa pesan sanitizer. Ctrl + D mengakhiri input tanpa
newline, jadi setelah loop, cetak satu newline kalau `std::cin` gagal.
Kalau tidak, prompt shell akan muncul di baris `> `.

## Petunjuk

- `room.exits.find(direction)` mengembalikan iterator ke sebuah pasangan.
  `exit->first` adalah arahnya dan `exit->second` adalah `Room*`-nya.
  Bandingkan dulu dengan `room.exits.end()`.
- Jangan pakai `room.exits[direction]` untuk mencari sesuatu. Itu
  menambahkan pintu keluar yang menuju `nullptr`.
- Hapus barang dari ruangan hanya setelah barang itu disalin ke tas.
  `erase` menghancurkan elemennya, dan iterator yang dikembalikan `find`
  tidak valid lagi sesudahnya.
- `Room*` dan `Room&` sama-sama bisa merujuk ke ruangan saat ini. Pakai
  pointer di tempat yang harus berganti, dan kirim `*here` ke fungsi
  yang hanya mendeskripsikannya, sehingga fungsi itu menerima
  `const Room&`.

## Kesalahan umum

| Gejala | Kemungkinan penyebab |
|---|---|
| sebuah `go` crash dengan segmentation fault, atau sanitizer melaporkan `SEGV` | sebuah pintu keluar menuju `nullptr`: `connect` belum lengkap, atau `[]` dipakai untuk mencari |
| `describe` menampilkan pintu keluar yang tidak pernah kamu buat | pencarian dengan `exits[direction]` menambahkannya |
| pintu hanya bekerja satu arah | `connect` hanya menyimpan satu dari kedua pointer |
| `heap-use-after-free` di awal | ruangan disimpan di `std::vector<Room>`: reference ke ruangan yang diambil sebelum ruangan lain ditambahkan menjadi dangling begitu vector-nya membesar |

## Ide pengembangan

- `drop ITEM`.
- Ruangan yang deskripsinya berbeda pada kunjungan kedua.
- Perintah `map` yang menampilkan ruangan yang sudah dikunjungi.

Berikutnya [Bab 25, Pewarisan](25-inheritance.html).
