# 23. Dictionary — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/23/homework/solutions/`.

## Soal 1 — Data pemain

**Soal.** Buat dictionary pemain, cetak jumlah key-nya, lalu setiap
key dan value.

**Cara berpikir.** Tulis dictionary-nya dengan satu pasangan
`key: value` per baris. `len(player)` menghitung key-nya. Loop pada
`player.items()` memberikan setiap key beserta value-nya; unpack
keduanya ke dua variabel loop lalu cetak keduanya.

**Solusi.**

```python
player = {
    "name": "Keiko",
    "class": "Mage",
    "level": 7,
    "alive": True,
}

print("Keys:", len(player))
for key, value in player.items():
    print(key, value)
```

Output:

```text
Keys: 4
name Keiko
class Mage
level 7
alive True
```

Pasangan-pasangannya dicetak sesuai urutan penulisannya.

**Kesalahan umum.**

- Menulis `player.name` sebagai ganti `player["name"]`. Dictionary
  dibaca dengan kurung siku; bentuk titik dipakai untuk attribute
  objek (Bab 26), dan di sini berhenti dengan `AttributeError`.
- Menulis `player[name]` tanpa tanda kutip. Python lalu mencari
  *variabel* bernama `name`, dan berhenti dengan `NameError` kalau
  variabel itu tidak ada.
- Lupa koma di antara dua pasangan. Python berhenti dengan
  `SyntaxError` dan menunjuk baris setelah koma yang hilang.

## Soal 2 — Berat inventory

**Soal.** Jumlahkan value-value sebuah dictionary, lalu daftar item
yang berat.

**Cara berpikir.** Totalnya hanya butuh berat, jadi lakukan loop pada
`inventory.values()` dengan total berjalan. Bagian kedua butuh nama
(untuk dicetak) sekaligus berat (untuk dibandingkan), jadi lakukan
loop pada `inventory.items()`.

**Solusi.**

```python
inventory = {
    "sword": 3.5,
    "shield": 5.0,
    "potion": 0.2,
    "map": 0.1,
    "coins": 0.05,
}

total = 0
for weight in inventory.values():
    total = total + weight

print(f"Total weight: {total:.2f}")

for item, weight in inventory.items():
    if weight > 1:
        print(item)
```

Output:

```text
Total weight: 8.85
sword
shield
```

`sum(inventory.values())` memberikan total yang sama dalam satu
panggilan. Format `:.2f` (Bab 12) mencetak totalnya dengan tepat dua
angka desimal. Dengan berat lain, jumlah float bisa berakhir dengan
ekor panjang, seperti `0.1 + 0.2` yang menghasilkan
`0.30000000000000004` (Bab 13), dan format ini menyembunyikannya.

**Kesalahan umum.**

- Menulis loop `for weight in inventory:`. Loop pada dictionary
  memberikan key-nya, jadi `weight` bernilai `"sword"`, dan
  `total + "sword"` berhenti dengan `TypeError`.
- Menulis loop `for i, weight in enumerate(inventory):`. `enumerate`
  memberikan posisi dan key, jadi `weight` lagi-lagi berisi nama item,
  bukan beratnya. Pakai `.values()` atau `.items()`.

## Soal 3 — Pencarian aman

**Soal.** `lookup(d, key)` mengembalikan value-nya, atau
`"(not found)"` kalau key-nya tidak ada.

**Cara berpikir.** Cek dulu dengan `key in d`. Kalau key-nya ada,
kembalikan value-nya. Kalau fungsi sampai melewati `if` itu, berarti
key-nya tidak ada, jadi kembalikan teks penggantinya.

**Solusi.**

```python
def lookup(d, key):
    if key in d:
        return d[key]
    return "(not found)"

player = {"name": "Keiko", "level": 7}

print(lookup(player, "name"))
print(lookup(player, "email"))

key = "level"
print(lookup(player, key))
```

Output:

```text
Keiko
(not found)
7
```

`.get` dengan nilai default melakukan hal yang sama dalam satu baris:
`return d.get(key, "(not found)")`.

**Kesalahan umum.**

- Menulis `if d[key]:` untuk mengecek apakah key-nya ada. Kalau key-nya
  tidak ada, `d[key]` berhenti dengan `KeyError` sebelum `if` sempat
  memutuskan apa pun.
- Menulis `if d.get(key):`. Itu bernilai false untuk key yang tidak
  ada, tetapi juga untuk key yang value-nya `0`, `False` atau `""`
  (Bab 17). Pemain dengan `"level": 0` akan dilaporkan tidak ditemukan.
  `key in d` hanya mengecek apakah key-nya ada.

## Tantangan — Menghitung kata

**Soal.** Hitung berapa kali setiap kata muncul di sebuah list.

**Cara berpikir.** Telusuri list-nya sekali, dengan dictionary kosong
`counts`. Untuk setiap kata ada dua kemungkinan. Kalau kata itu sudah
menjadi key, tambahkan 1 ke hitungannya. Kalau belum, berarti ini
kemunculan pertamanya, jadi simpan dengan hitungan 1.

**Solusi.**

```python
words = ["apple", "banana", "apple", "cherry", "apple", "banana"]

counts = {}
for word in words:
    if word in counts:
        counts[word] = counts[word] + 1
    else:
        counts[word] = 1

for word, count in counts.items():
    print(word, count)
```

Output:

```text
apple 3
banana 2
cherry 1
```

`.get` dengan nilai default menjadikan dua kemungkinan itu satu baris:
`counts[word] = counts.get(word, 0) + 1`. Kata yang belum menjadi key
memberikan `0`, dan `0 + 1` menyimpan `1`.

**Kesalahan umum.**

- Hanya menulis `counts[word] = counts[word] + 1`. Saat sebuah kata
  pertama kali muncul, `counts[word]` berhenti dengan `KeyError`,
  karena key-nya belum ada.
- Membuat `counts = {}` di dalam loop. Dictionary-nya dikosongkan untuk
  setiap kata, jadi di akhir isinya hanya kata terakhir, dengan
  hitungan 1.

## Selesai?

Berikutnya, [Bab 24 — Bekerja dengan list](24-working-with-lists.html)
membahas pengurutan, membuat list dari list lain, dan menghapus item
dengan aman. Bab 25 memecah program ke beberapa file dengan module.
Setelah itu, proyek Bagian 5, sebuah petualangan teks, memakai fungsi,
list, dictionary dan module bersama-sama.
