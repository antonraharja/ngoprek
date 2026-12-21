# 27. Attribute dan instance — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/27/homework/solutions/`.

## Soal 1 — Kelas Point dengan move

**Soal.** Kelas `Point` dengan `__init__`, `distance`, dan `move`.

**Cara berpikir.** Mulai dari kelas `Point` di bab ini. `move` mengubah
objek, jadi ia mengisi `self.x` dan `self.y` dan tidak mengembalikan
apa-apa. Setelah digeser, `distance` membaca nilai yang baru, karena ia
selalu membaca attribute pada saat dipanggil.

**Solusi.**

```python
import math


class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def distance(self, other):
        dx = self.x - other.x
        dy = self.y - other.y
        return math.sqrt(dx * dx + dy * dy)

    def move(self, dx, dy):
        self.x = self.x + dx
        self.y = self.y + dy


a = Point(0, 0)
b = Point(3, 4)
print(a.distance(b))

a.move(1, 1)
print(a.x, a.y)
print(a.distance(b))
```

Output:

```text
5.0
1 1
3.605551275463989
```

Setelah digeser, selisihnya `2` dan `3`, dan akar kuadrat dari
`2 * 2 + 3 * 3 = 13` sekitar `3.6056`. Pakai `round(a.distance(b), 2)`
(Bab 13) kalau ingin angka di belakang koma lebih sedikit.

**Kesalahan umum.**

- Lupa `self` pada `move`. Pemanggilannya gagal dengan
  `TypeError: Point.move() takes 2 positional arguments but 3 were given`:
  Python memberikan objeknya ditambah dua angkamu.
- Menulis `x = x + dx` alih-alih `self.x = self.x + dx`. Itu mengubah
  variabel lokal di dalam `move`, dan titiknya tidak bergeser.

## Soal 2 — Kelas Character

**Soal.** `Character` dengan kerusakan, penyembuhan, dan method `report`.

**Cara berpikir.** Setiap perubahan `hp` lewat sebuah method, jadi
batasnya diperiksa di satu tempat: `take_damage` berhenti di `0`, `heal`
berhenti di `max_hp`. `max_hp` disimpan di `__init__` dari `hp` awal,
karena `hp` sendiri berubah nanti. `report` hanya membaca attribute dan
boleh memanggil method lain, `self.is_alive()`.

**Solusi.**

```python
class Character:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp

    def take_damage(self, amount):
        self.hp = self.hp - amount
        if self.hp < 0:
            self.hp = 0

    def heal(self, amount):
        self.hp = self.hp + amount
        if self.hp > self.max_hp:
            self.hp = self.max_hp

    def is_alive(self):
        return self.hp > 0

    def report(self):
        print(f"{self.name}: {self.hp} / {self.max_hp} HP (alive: {self.is_alive()})")


c = Character("Keiko", 100)
c.report()
c.take_damage(30)
c.report()
c.take_damage(80)
c.report()
c.heal(20)
c.report()
```

Output:

```text
Keiko: 100 / 100 HP (alive: True)
Keiko: 70 / 100 HP (alive: True)
Keiko: 0 / 100 HP (alive: False)
Keiko: 20 / 100 HP (alive: True)
```

**Kesalahan umum.**

- Menghilangkan kedua pemeriksaan `if`. `hp` lalu menjadi `-10` setelah
  serangan kedua.
- Menulis `is_alive()` alih-alih `self.is_alive()` di dalam `report`.
  `is_alive` adalah method, bukan fungsi biasa, jadi Python memunculkan
  `NameError: name 'is_alive' is not defined. Did you mean: 'self.is_alive'?`
  Petunjuk di akhir pesan itu adalah perbaikannya.

## Soal 3 — Kelas Rectangle

**Soal.** `Rectangle` dengan `area` dan `perimeter`.

**Cara berpikir.** Persegi panjang hanya butuh lebar dan tingginya; yang
lain dihitung dari keduanya. Jadi `__init__` menyimpan dua attribute, dan
kedua method mengembalikan hasil hitungan alih-alih menyimpan data
tambahan. Kelilingnya adalah keempat sisi dijumlahkan: `w + h + w + h`,
yaitu `2 * (w + h)`.

**Solusi.**

```python
class Rectangle:
    def __init__(self, w, h):
        self.w = w
        self.h = h

    def area(self):
        return self.w * self.h

    def perimeter(self):
        return 2 * (self.w + self.h)


r1 = Rectangle(3, 4)
r2 = Rectangle(10, 2)

print(r1.area())
print(r1.perimeter())
print(r2.area())
print(r2.perimeter())
```

Output:

```text
12
14
20
24
```

**Kesalahan umum.**

- Menulis `2 * self.w + self.h`. Perkalian dikerjakan dulu (Bab 13), jadi
  ini bukan keliling; kurungnya diperlukan.
- Mencetak di dalam `area` alih-alih mengembalikan. Maka
  `print(r1.area())` mencetak angkanya lalu `None`.

## Tantangan — Salinan, bukan nama kedua

**Soal.** Tunjukkan perbedaan antara `q = p` dan `r = p.copy()`.

**Cara berpikir.** Hanya memanggil kelas yang membuat objek baru.
`q = p` tidak memanggil apa pun, jadi `q` hanyalah nama lain untuk titik
yang sama. Karena itu `copy()` harus memanggil `Point(...)` dengan nilai
saat ini dan mengembalikan hasilnya. `is` lalu memberi tahu nama mana yang
berbagi objek.

**Solusi.**

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y

    def copy(self):
        return Point(self.x, self.y)


p = Point(1, 2)
q = p
q.x = 10
print(p.x, q.x)

r = p.copy()
r.x = 20
print(p.x, r.x)

print(p is q)
print(p is r)

# q = p creates no object: p and q are two names for one Point.
# copy() calls Point(...), which creates a second, separate Point.
```

Output:

```text
10 10
10 20
True
False
```

Mengubah `q.x` mengubah `p.x`, karena keduanya satu objek. Mengubah
`r.x` membiarkan `p` tetap `10`, karena `r` objek baru.

**Kesalahan umum.**

- Menulis `return self` di `copy`. Itu mengembalikan objek yang sama,
  jadi `r` berperilaku persis seperti `q`.
- Mengira salinannya ikut berubah nanti: `p.copy()` menyalin nilai pada
  saat itu; perubahan pada `p` sesudahnya tidak sampai ke `r`.

## Kesalahan terkait: list di badan kelas

List yang ditulis di badan kelas adalah class attribute, jadi setiap
instance memakainya bersama (Bab 27, "Jebakan list bersama"):

```python
class Bag:
    items = []

    def add(self, item):
        self.items.append(item)


mine = Bag()
yours = Bag()
mine.add("sword")
print(yours.items)
```

Output:

```text
['sword']
```

Buat list-nya di `__init__` dengan `self.items = []` agar setiap tas punya
miliknya sendiri.

## Selesai?

Kamu tahu bagaimana instance menyimpan attribute-nya sendiri, apa itu
class attribute, dan bahwa `b = a` memberi nama kedua, bukan salinan. Bab
berikutnya, **Banyak objek bersama**, menaruh banyak instance dalam list dan
membiarkan satu objek memegang objek lain.
