# Mini-proyek Bagian 6: Inventaris

Proyek ini memakai bab 26 sampai 30: kelas, `__init__`, method, list
berisi objek di dalam objek lain, dan, sebagai langkah terakhir yang tidak
wajib, inheritance. `Item` dan `Inventory` mengelola tas berisi loot.

## Apa yang dibangun

Dua kelas dalam satu file module:

**`Item`**: satu benda yang bisa dibawa.

- `Item(name, weight, value)`: menyimpan ketiga attribute.
- Attribute: `name` (string), `weight` (angka, dalam kg), `value` (angka,
  dalam emas).
- `describe()`: mengembalikan ringkasan satu baris seperti
  `"sword (3.5kg, 50 gold)"`.

**`Inventory`**: wadah untuk item.

- `Inventory()`: dimulai dengan list kosong.
- Attribute: `items` (list berisi objek `Item`).
- `add(item)`: menambahkan item ke list.
- `remove(name)`: menghapus item pertama dengan nama itu dan
  mengembalikannya, atau mengembalikan `None` kalau tidak ada yang cocok.
- `show()`: mencetak `describe()` setiap item di barisnya sendiri, lalu
  satu baris total.
- `total_weight()`: mengembalikan jumlah berat.
- `total_value()`: mengembalikan jumlah nilai.

`main.py`:

1. Membuat beberapa item.
2. Membuat inventaris dan menambahkan item-item itu.
3. Menampilkan inventaris.
4. Menghapus satu item berdasarkan nama.
5. Menampilkannya lagi.

Kalau sudah jadi, `main.py` mencetak:

Output:

```text
Inventory (3 items):
  - sword (3.5kg, 50 gold)
  - shield (5.0kg, 30 gold)
  - potion (0.2kg, 5 gold)
  Totals: 8.70kg, 85 gold

(removed sword)

Inventory (2 items):
  - shield (5.0kg, 30 gold)
  - potion (0.2kg, 5 gold)
  Totals: 5.20kg, 35 gold
```

## File

Kedua versi ada di `projects/05-inventory/`, masing-masing dengan dua file:

- `inventory.py`: mendefinisikan kelas `Item` dan `Inventory`. Di
  `starter/` setiap badan method berisi komentar `# TODO:` dan `pass`.
- `main.py`: meng-import kedua kelas dengan
  `from inventory import Item, Inventory` dan menjalankan lima langkah di
  atas. Di `starter/` file ini sudah lengkap.

Jalankan starter dari folder kerjamu:

```bash
python projects/05-inventory/starter/main.py
```

Python menemukan `inventory.py` karena file itu ada di folder yang sama
dengan `main.py` (Bab 25).

Sebelum kamu mengisi apa pun, starter hanya mencetak dua baris kosong. Itu
wajar: `show()` belum melakukan apa-apa, dan `remove()` mengembalikan
`None`, jadi `(removed sword)` tidak tercetak. Saat kamu mengisi
method-nya, output-nya tumbuh menjadi seperti di atas.

Bangun dengan urutan ini, dan jalankan `main.py` setelah setiap langkah.
Langkah 1 sampai 3 tidak mengubah apa pun di layar, karena hanya `show`
yang mencetak. Untuk langkah-langkah itu, tambahkan satu baris sementara
di akhir `main.py` untuk memeriksa hasilmu, lalu hapus setelah `show`
bekerja:

1. `Item.__init__` dan `Item.describe`. Baris sementara:
   `print(sword.describe())`, yang mencetak `sword (3.5kg, 50 gold)`.
2. `Inventory.__init__` dan `Inventory.add`. Baris sementara:
   `print(len(bag.items))`, yang mencetak `3`.
3. `total_weight` dan `total_value`. Baris sementara:
   `print(bag.total_weight(), bag.total_value())`, yang mencetak `8.7 85`.
4. `show`.
5. `remove`.

## Petunjuk

- Kedua kelas memakai `__init__` untuk mengisi attribute-nya pada `self`.
  Buat list-nya di `Inventory.__init__`, bukan di badan kelas (Bab 27).
- `Item.describe` mengembalikan string alih-alih mencetaknya, jadi
  `Inventory.show` yang menentukan cara setiap baris ditampilkan:
  `print("  - " + item.describe())`.
- `{self.weight:.1f}` menampilkan satu angka di belakang koma (Bab 12).
- Baris total:
  `f"  Totals: {self.total_weight():.2f}kg, {self.total_value()} gold"`.
- `Inventory.remove(name)` memakai loop
  `for i, item in enumerate(self.items):`. Saat `item.name == name`,
  `return self.items.pop(i)` menghapus sekaligus mengembalikannya dalam
  satu langkah. `return` langsung mengakhiri loop, jadi list-nya tidak
  berubah selagi loop masih berjalan (Bab 28). Setelah loop,
  `return None`.
- Method-nya bernama `show`, bukan `list`: `list` adalah nama fungsi
  bawaan (Bab 30).

## Tidak wajib: item Weapon

Tambahkan kelas anak dari `Item` di `inventory.py` (Bab 29):

```python
class Weapon(Item):
    def __init__(self, name, weight, value, damage):
        super().__init__(name, weight, value)
        self.damage = damage

    def describe(self):
        return super().describe() + f", {self.damage} damage"
```

Di `main.py`, import dengan `from inventory import Item, Weapon, Inventory`
dan jadikan pedangnya senjata: `sword = Weapon("sword", 3.5, 50, 8)`. Tidak
ada yang berubah di `Inventory`, karena senjata tetap sebuah item. Baris
pertama output-nya menjadi:

Output:

```text
Inventory (3 items):
  - sword (3.5kg, 50 gold), 8 damage
  - shield (5.0kg, 30 gold)
  - potion (0.2kg, 5 gold)
  Totals: 8.70kg, 85 gold
```

## Yang boleh digunakan

Apa pun dari Bagian 2 sampai 6: variabel, alur kontrol, fungsi, module,
list, dictionary, kelas, method, dan inheritance.

## Selesai?

Ketika skenarionya berjalan lancar dari `main.py`, kamu selesai.
Selanjutnya: [Mini-proyek: Pertempuran Monster](project-05a-monster-battle.html).
