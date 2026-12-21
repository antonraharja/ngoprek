# 29. Inheritance — Solusi pekerjaan rumah

File solusi `.py`: `exercises/29/homework/solutions/`.

## Soal 1 — Vehicle, Car, dan Truck

**Soal.** `Car` yang mewarisi semuanya dari `Vehicle`, dan `Truck` dengan
attribute sendiri.

**Cara berpikir.** `Car` tidak menambahkan apa-apa, jadi badannya tetap
`pass` dan ia memakai `__init__` dan `describe` milik `Vehicle`. `Truck`
butuh satu data lagi, `load`, jadi ia butuh `__init__` sendiri dengan
parameter tambahan. `__init__`-nya menggantikan milik induk, jadi baris
pertamanya memanggil `super().__init__(name)` agar `Vehicle` mengisi
`self.name`; baris kedua menyimpan `load`.

**Solusi.**

```python
class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    pass


class Truck(Vehicle):
    def __init__(self, name, load):
        super().__init__(name)
        self.load = load

    def describe_load(self):
        print(f"{self.name} carries {self.load} tonnes.")


Car("Beetle").describe()

hauler = Truck("Hauler", 12)
hauler.describe()
hauler.describe_load()
```

Output:

```text
Beetle is a vehicle.
Hauler is a vehicle.
Hauler carries 12 tonnes.
```

`Car("Beetle").describe()` membuat mobil dan memanggil method-nya dalam
satu baris, tanpa menyimpannya di variabel.

**Kesalahan umum.**

- Menghilangkan `super().__init__(name)` di `Truck`. `describe()` lalu
  gagal dengan `AttributeError: 'Truck' object has no attribute 'name'`.
- Menulis `Vehicle.__init__(name)`. Itu memanggil method tanpa objek, jadi
  Python memunculkan `TypeError: Vehicle.__init__() missing 1 required
  positional argument: 'name'`. Pakai `super().__init__(name)`.
- Memberi `Car` sebuah `__init__` yang hanya memanggil
  `super().__init__(name)`. Itu berjalan, tapi tidak melakukan apa pun
  yang belum dilakukan versi warisannya.

## Soal 2 — Override

**Soal.** `Car.describe()` bilang "car", bukan "vehicle".

**Cara berpikir.** Untuk meng-override, anak mendefinisikan method dengan
nama yang persis sama. Untuk mobil, Python menemukan versi anak lebih dulu,
dan untuk vehicle biasa tetap menemukan versi induk. `Car` tidak butuh
`__init__`, karena versi warisannya sudah mengisi `name`.

**Solusi.** Ganti `Car` di starter dengan:

```python
class Car(Vehicle):
    def describe(self):
        print(f"{self.name} is a car.")


Vehicle("Cart").describe()
Car("Beetle").describe()
```

Output:

```text
Cart is a vehicle.
Beetle is a car.
```

**Kesalahan umum.**

- Salah ketik nama, misalnya `def descibe(self):`. Itu menambah method
  baru alih-alih meng-override, dan `Car("Beetle").describe()` tetap
  mencetak `Beetle is a vehicle.`.
- Mengubah `Vehicle.describe` alih-alih menambahkan satu ke `Car`. Maka
  semua vehicle bilang "car".

## Soal 3 — Memperluas induk

**Soal.** `Car.describe()` menjalankan versi induk, lalu menambah satu
baris.

**Cara berpikir.** Memperluas adalah override ditambah satu pemanggilan:
`describe` milik anak lebih dulu meminta induk mengerjakan bagiannya
dengan `super().describe()`, lalu mencetak barisnya sendiri. Urutan kedua
baris di method adalah urutan output-nya.

**Solusi.** Ganti `Car` di starter dengan:

```python
class Car(Vehicle):
    def describe(self):
        super().describe()
        print("  It has four wheels.")


Car("Beetle").describe()
```

Output:

```text
Beetle is a vehicle.
  It has four wheels.
```

**Kesalahan umum.**

- Menulis `self.describe()` alih-alih `super().describe()`. Itu memanggil
  `describe` milik `Car` lagi, yang memanggil dirinya lagi, dan
  seterusnya. Python menghentikannya setelah sekitar seribu pemanggilan
  dengan `RecursionError: maximum recursion depth exceeded`.
- Lupa kurung: `super.describe()`. `super` harus dipanggil:
  `super().describe()`.

## Tantangan — Dua anak

**Soal.** `Bird` dan `Fish` sama-sama mewarisi `Animal` dan meng-override
`move`.

**Cara berpikir.** Taruh bagian yang sama, yaitu nama, di `Animal`. Setiap
anak hanya meng-override `move`; tidak ada yang butuh `__init__` sendiri.
Di dalam loop, `c.move()` adalah baris yang sama untuk setiap objek, tapi
Python mencari `move` di kelas milik masing-masing objek, jadi burung
terbang dan ikan berenang.

**Solusi.**

```python
class Animal:
    def __init__(self, name):
        self.name = name

    def move(self):
        print(f"{self.name} moves.")


class Bird(Animal):
    def move(self):
        print(f"{self.name} flies.")


class Fish(Animal):
    def move(self):
        print(f"{self.name} swims.")


creatures = [Bird("Robin"), Fish("Nemo")]
for c in creatures:
    c.move()
```

Output:

```text
Robin flies.
Nemo swims.
```

Loop-nya tidak memeriksa jenis hewan yang dipegangnya. Setiap objek
membawa `move`-nya sendiri. Tambahkan anak ketiga nanti, dan loop tetap
berjalan tanpa perubahan.

**Kesalahan umum.**

- Menguji jenisnya di dalam loop, seperti
  `if isinstance(c, Bird): print("flies")`. Itu berjalan, tapi setiap jenis
  hewan baru berarti satu `if` lagi. Meng-override `move` menyimpan
  pengetahuan itu di kelasnya.

## Selesai?

Kamu bisa berbagi kode di kelas induk dan menyesuaikannya di anak:
mewarisi, meng-override, memperluas, dan menambah attribute dengan
`super().__init__()`. Bab terakhir Bagian 6, **Merancang kelas kecil**,
membahas cara membuat kelas yang aman dan nyaman dipakai.
