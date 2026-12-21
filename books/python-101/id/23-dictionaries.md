# 23. Dictionary

List mencari nilai berdasarkan posisinya: `fruits[0]`, `fruits[1]`.
Sering kali sebuah nama lebih berguna daripada angka. Seorang pemain
punya nama, level dan HP, dan kodenya lebih mudah dibaca sebagai
`player["hp"]` daripada `player[2]`. Sebuah **dictionary** menyimpan
nilai di bawah nama, jadi kamu mencarinya seperti mencari kata di
kamus sungguhan.

## Membuat dictionary

Tulis pasangan `key: value` di dalam kurung kurawal, dipisahkan koma:

```python
player = {
    "name": "Keiko",
    "level": 7,
    "hp": 95,
    "alive": True,
}
```

Setiap **key** (`"name"`, `"level"`, ...) adalah nama yang kamu cari.
Setiap key punya satu **value** (`"Keiko"`, `7`, ...). Sebuah key hanya
muncul sekali di dalam satu dictionary. Menulis satu pasangan per
baris, dengan koma juga setelah pasangan terakhir, memudahkan
menambah baris nanti.

`{}` adalah dictionary kosong.

## Membaca value

Tulis key-nya di dalam kurung siku:

```python
print(player["name"])
print(player["level"])

field = "hp"
print(player[field])
```

Output:

```text
Keiko
7
95
```

Key-nya bisa disimpan di variabel, seperti `field` di sini. Perhatikan
tanda kutipnya: `player["name"]` memakai key `"name"`, sedangkan
`player[name]` akan memakai teks apa pun yang disimpan *variabel*
`name`.

Membaca key yang tidak ada di dictionary akan menghentikan program.
`exercises/23/04-key-error.py` membaca key `"email"` yang tidak ada:

```python
guest = {"name": "Keiko", "level": 7}
print(guest["email"])
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/23/04-key-error.py", line 8, in <module>
    print(guest["email"])
          ~~~~~^^^^^^^^^
KeyError: 'email'
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di
antara folder. Baris terakhir menyebut key yang tidak ada. Key
bersifat case-sensitive: `"Name"` adalah key yang berbeda dari
`"name"`.

## Menambah, mengubah dan menghapus

Meng-assign ke key yang belum ada akan menambahkannya. Meng-assign ke
key yang sudah ada akan mengganti value-nya. `del` menghapus sebuah key
beserta value-nya:

```python
player["mana"] = 30
player["hp"] = 100
del player["alive"]
print(player)
```

Output:

```text
{'name': 'Keiko', 'level': 7, 'hp': 100, 'mana': 30}
```

## Mengecek key: `in` dan `.get`

`key in player` bernilai `True` kalau dictionary punya key itu. Cek
dulu sebelum membaca, maka `KeyError` tidak mungkin terjadi:

```python
if "email" in player:
    print(player["email"])
else:
    print("No email on file.")
```

Output:

```text
No email on file.
```

`.get(key)` melakukan pengecekan itu untukmu: ia memberikan value-nya
kalau key-nya ada, dan `None` kalau tidak ada. Argumen kedua adalah
nilai yang diberikan sebagai ganti `None`:

```python
print(player.get("name"))
print(player.get("email"))
print(player.get("email", "n/a"))
```

Output:

```text
Keiko
None
n/a
```

## Loop pada dictionary

Loop `for` pada dictionary memberikan key-key-nya, sesuai urutan saat
ditambahkan. `len` memberikan jumlah key:

```python
player = {"name": "Keiko", "level": 7, "hp": 100}

print(len(player))
for key in player:
    print(key, player[key])
```

Output:

```text
3
name Keiko
level 7
hp 100
```

Tiga method memberikan isi dictionary dalam bentuk lain:

- `player.keys()` memberikan key-key-nya.
- `player.values()` memberikan value-value-nya, tanpa key.
- `player.items()` memberikan setiap key beserta value-nya, sebagai
  pasangan. Loop meng-unpack setiap pasangan ke dua variabel (unpacking
  ada di Bab 21a).

```python
for value in player.values():
    print(value)

for key, value in player.items():
    print(f"{key} = {value}")
```

Output:

```text
Keiko
7
100
name = Keiko
level = 7
hp = 100
```

::: warn
Jangan menambah atau menghapus key selama sebuah loop berjalan pada
dictionary yang sama. Python berhenti dengan `RuntimeError: dictionary
changed size during iteration`. Mengubah value dari key yang sudah ada
tidak masalah.
:::

::: try-this
Buka `exercises/23/01-dict.py` dan jalankan. Tambahkan key `"gold"`
dengan value pilihanmu, ubah level-nya, lalu jalankan lagi. Kemudian
ubah loop terakhir supaya hanya mencetak value-value-nya.

Lalu jalankan `exercises/23/04-key-error.py` untuk melihat error-nya,
dan ubah baris terakhirnya supaya memakai `.get` dengan nilai default.
:::

## Key berupa angka

Key tidak harus string. Angka juga bisa:

```python
rooms = {1: "Forest Path", 2: "Clearing", 3: "Cave Entrance"}
print(rooms[2])
```

Output:

```text
Clearing
```

`rooms[2]` di sini berarti "value di bawah key `2`", bukan posisi 2.
Key-nya boleh bilangan bulat apa saja, dalam urutan apa saja, dan boleh
ada yang dilompati. `1` dan `"1"` adalah key yang berbeda:
`rooms["1"]` memberikan `KeyError`.

## Dictionary di dalam dictionary

Sebuah value bisa berupa nilai apa pun, termasuk list atau dictionary
lain:

```python
player = {
    "name": "Keiko",
    "position": {"x": 0, "y": 5},
    "inventory": ["sword", "potion", "map"],
}

print(player["position"]["x"])
print(player["inventory"][0])
```

Output:

```text
0
sword
```

Baca `player["position"]["x"]` dari kiri ke kanan:
`player["position"]` adalah dictionary `{"x": 0, "y": 5}`, dan `["x"]`
membaca `0` dari dictionary itu.

::: try-this
Buka `exercises/23/02-nested.py` dan jalankan. Tambahkan key `"z"` ke
position, lalu cetak item terakhir dari inventory.
:::

## List berisi dictionary

Sebuah list bisa berisi dictionary: satu dictionary per pemain, per
musuh, atau per item. Ini bentuk yang biasa untuk papan skor:

```python
leaderboard = [
    {"name": "Keiko", "score": 120},
    {"name": "Budi", "score": 95},
    {"name": "Sari", "score": 140},
]

for number, entry in enumerate(leaderboard, 1):
    print(f"{number}. {entry['name']}: {entry['score']}")
```

Output:

```text
1. Keiko: 120
2. Budi: 95
3. Sari: 140
```

Di setiap putaran, `entry` adalah satu dictionary. Di dalam f-string,
key-nya memakai tanda kutip tunggal, karena f-string-nya sendiri
memakai tanda kutip ganda.

::: try-this
Buka `exercises/23/03-mixed.py` dan jalankan. Tambahkan pemain keempat,
lalu tambahkan loop yang hanya mencetak pemain dengan skor di atas 100.
:::

## Dictionary berisi dictionary

Proyek Bagian 5 menyimpan dunia game sebagai dictionary berisi
ruangan. Key-nya adalah nomor ruangan, dan setiap value adalah
dictionary yang menggambarkan ruangan itu. `"exits"` sebuah ruangan
juga berupa dictionary, dari arah ke nomor ruangan yang dituju:

```python
rooms = {
    1: {"name": "Forest Path", "exits": {"north": 2}},
    2: {"name": "Clearing", "exits": {"south": 1, "east": 3}},
    3: {"name": "Cave Entrance", "exits": {"west": 2}},
}

current = 1
print("You are at:", rooms[current]["name"])

current = rooms[current]["exits"]["north"]
print("You go north to:", rooms[current]["name"])
```

Output:

```text
You are at: Forest Path
You go north to: Clearing
```

`rooms[current]["exits"]["north"]` membaca tiga tingkat: ruangannya,
exit-nya, dan exit ke utara, yaitu `2`. Menyimpan `2` di `current`
memindahkan pemain.

::: try-this
Buka `exercises/23/05-rooms.py` dan jalankan. Tambahkan ruangan 4,
`"Hidden Lake"`, dengan exit `"south"` kembali ke ruangan 3, dan beri
ruangan 3 exit `"north"` ke ruangan 4. Lalu tambahkan baris-baris yang
berjalan dari clearing ke danau.
:::

## Pekerjaan Rumah

::: homework
### Soal 1 — Data pemain

Buka `exercises/23/homework/01-player-record.py`. Buat dictionary
pemain dengan setidaknya empat key ini: `"name"` (string), `"class"`
(string), `"level"` (angka), `"alive"` (`True` atau `False`). Cetak
jumlah key-nya, lalu cetak setiap key dan value, satu pasangan per
baris.

### Soal 2 — Berat inventory

Buka `exercises/23/homework/02-inventory-weights.py`. Sebuah dictionary
memetakan nama item ke beratnya. Cetak berat totalnya dengan dua angka
desimal, lalu nama setiap item yang beratnya lebih dari 1.

### Soal 3 — Pencarian aman

Buka `exercises/23/homework/03-safe-lookup.py`. Tulis fungsi
`lookup(d, key)` yang mengembalikan value-nya kalau key-nya ada, atau
string `"(not found)"` kalau tidak ada. Uji dengan tiga panggilan: satu
yang menemukan key-nya, satu yang tidak, dan satu dengan key yang
disimpan di variabel.

### Tantangan — Menghitung kata

Buka `exercises/23/homework/04-word-frequency.py`. Diberikan list
berisi kata-kata, sebagian berulang. Buat dictionary yang memetakan
setiap kata yang berbeda ke jumlah kemunculannya. Cetak satu kata dan
jumlahnya per baris.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](23-dictionaries-solutions.html).
