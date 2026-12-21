# Mini-proyek Bagian 5: Petualangan Teks

Proyek terbesar sejauh ini. Proyek ini memakai semua ide Bagian 5
(fungsi, list, dictionary, module) untuk membangun petualangan teks
kecil: pemain berjalan melewati ruangan dengan mengetik perintah
seperti `go north` dan `take torch`.

## Apa yang dibangun

Sebuah program yang, ketika dijalankan:

1. Menaruh pemain di ruangan pertama dan mencetak nama ruangan,
   deskripsinya, item dan exit-nya.
2. Melakukan loop:
    - Meminta perintah dengan prompt `> `.
    - Menjalankan perintah itu:
        - `look`: deskripsikan ruangan saat ini lagi.
        - `go <direction>`: bergerak lewat sebuah exit (north, south,
          east, west, up, down) dan deskripsikan ruangan baru.
        - `take <item>`: ambil sebuah item di ruangan. `take` tanpa
          item mencetak `Take what?`.
        - `inv` atau `inventory`: tampilkan apa yang dibawa pemain.
        - `quit`: hentikan game.
        - Baris kosong mencetak
          `Type a command: look, go, take, inv or quit.`
        - Kata lain apa pun mencetak `I do not understand '<word>'.`
3. Berakhir dengan kemenangan ketika pemain mengambil `gold coin`:
   cetak `You found the treasure! You win!` lalu berhenti.

Perintah bekerja dengan campuran huruf kapital dan huruf kecil apa pun:
`Go East` sama dengan `go east`.

Sesi yang berhenti lebih awal:

Input:

```text
go north
take torch
go east
quit
```

Output:

```text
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
A cool, damp cave mouth leads down into the dark.
Items here: rope
Exits: west, down
> quit
Goodbye.
```

Sesi yang menang:

Input:

```text
go north
take torch
Go East
go down
inv
take gold coin
```

Output:

```text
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
> Go East
-- Cave Entrance --
A cool, damp cave mouth leads down into the dark.
Items here: rope
Exits: west, down
> go down
-- Treasure Chamber --
Crystals glitter on the walls. A stone pedestal stands in the center.
Items here: gold coin
Exits: up
> inv
You are carrying: torch
> take gold coin
You pick up the gold coin.
You found the treasure! You win!
```

## File

Proyek ini punya dua file Python yang berada di folder yang sama:

- `world.py` mendefinisikan ruangan: sebuah dictionary dari nomor
  ruangan ke ruangan (Bab 23). Setiap ruangan adalah dictionary dengan
  `"name"`, `"description"`, `"exits"` dan `"items"`.
- `main.py` berisi fungsi-fungsi dan loop game. File ini membaca
  ruangan dengan `import world` dan `world.rooms` (Bab 25).

Ada dua versi, masing-masing dengan kedua file itu:

```text
projects/04-text-adventure/
    starter/
        world.py
        main.py
    finished/
        world.py
        main.py
```

Kerjakan di starter. Jalankan dari folder kerja kamu:

```bash
python projects/04-text-adventure/starter/main.py
```

Untuk memainkan versi jadinya:

```bash
python projects/04-text-adventure/finished/main.py
```

## Starter

`starter/world.py` sudah lengkap. `starter/main.py` bisa dijalankan
apa adanya: file itu berisi fungsi `parse`, loop game, dan perintah
`quit` yang sudah bekerja sebagai contoh:

```python
    if verb == "quit":
        print("Goodbye.")
        break
```

Empat fungsi `describe`, `go`, `show_inventory` dan `take` hanya
mencetak satu baris yang mengatakan bahwa fungsi itu belum ditulis.
Setiap fungsi punya komentar di atasnya yang menjelaskan apa yang harus
dilakukannya.

## Urutan pengerjaan

Tulis satu fungsi setiap kali, dan jalankan game-nya setelah setiap
langkah.

1. **`describe(room)`**, lalu tambahkan `elif verb == "look":` ke loop.
   Sekarang game menampilkan ruangan pertama di awal, dan `look`
   bekerja. Tambahkan juga `elif verb == "":` untuk baris kosong, yang
   mencetak `Type a command: look, go, take, inv or quit.`
2. **`go(direction)`**, lalu perintah `go`. Kalau pemain mengetik `go`
   tanpa arah, `arg` bernilai `""`: cetak `Go where?`.
3. **`show_inventory()`**, lalu perintah `inv`. Terima juga
   `inventory`: `verb == "inv" or verb == "inventory"`. Tes sekarang:
   hasilnya harus mengatakan kamu tidak membawa apa-apa.
4. **`take(item_name)`**, lalu perintah `take`. Tanpa item, `arg`
   bernilai `""`: cetak `Take what?`. Tes `take torch` di clearing,
   lalu `inv`. Terakhir, kemenangan: ketika item-nya gold coin, `take`
   mencetak `You found the treasure! You win!` dan mengembalikan
   `True`, lalu loop berakhir dengan `break`.

## Petunjuk

- **Nomor ruangan.** `world.rooms[current_room_id]` adalah ruangan
  saat ini. `"exits"` sebuah ruangan memetakan arah ke nomor ruangan:
  `{"south": 1, "east": 3}`. Berpindah berarti menyimpan nomor baru di
  `current_room_id`.
- **`global`.** `go` meng-assign ke `current_room_id`, jadi baris
  pertamanya harus `global current_room_id` (Bab 21a). Tanpa baris itu,
  `go` yang pertama berhenti dengan `UnboundLocalError`. `take` hanya
  mengubah list, dengan `.remove` dan `.append`, jadi tidak butuh baris
  `global`.
- **Nama exit.** Loop `for` pada `room["exits"]` memberikan arah-arahnya.
  Tambahkan setiap arah ke sebuah list, lalu `join` list itu dengan
  `", "`.
- **Mengambil item.** Periksa dengan `item_name in room["items"]`, lalu
  `room["items"].remove(item_name)` dan `inventory.append(item_name)`.
- **Item dua kata.** `parse` mengubah `take gold coin` menjadi verb
  `"take"` dan argumen `"gold coin"`, jadi item dua kata tiba utuh.
  `parse` juga mengubah baris itu menjadi huruf kecil, jadi
  `Take Torch` bekerja.
- **Berhenti.** Ctrl + C menghentikan game kapan saja (Bab 15).

## Yang belum boleh dipakai

- Kelas dan objek (Bab 26 dan 27). Fungsi biasa dan variabel global
  untuk ruangan saat ini dan inventory sudah cukup:
  `take(item_name)`, bukan `player.take(item)`.
- Inheritance (Bab 29) juga tidak dibutuhkan.

## Tambahan (opsional)

- Tambahkan perintah `read` yang mencetak teks sebuah papan atau surat.
  Simpan teksnya di dictionary ruangan, misalnya di bawah key
  `"sign"`.
- Kunci satu exit sampai pemain membawa item tertentu: misalnya,
  `go down` dari gua hanya bekerja kalau `"torch"` ada di inventory,
  dan selain itu mencetak `It is too dark to go down.`
- Tambahkan `sword` ke item Forest Path, dan troll yang menghalangi
  jalan turun dari gua sampai pemain mengetik `use sword`.

Tidak satu pun dari ini wajib untuk menyelesaikan proyek.

## Selesai?

Ketika kamu bisa berjalan melewati setiap ruangan, mengambil item-nya,
dan menang dengan mengambil gold coin, proyek ini selesai. Lanjutkan ke
[Bab 26 — Kelas dan objek](26-classes-and-objects.html), bab pertama
tentang kelas di Python.
