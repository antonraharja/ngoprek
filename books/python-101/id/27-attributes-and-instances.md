# 27. Attribute dan instance

Bab 26 membuat kelas dengan `__init__`, `self`, method, dan attribute.
Bab ini melihat apa yang terjadi ketika ada beberapa instance: apa yang
disimpan masing-masing untuk dirinya sendiri, apa yang mereka pakai
bersama, dan kapan dua variabel memegang objek yang persis sama.

## Method yang memakai dua objek

Sebuah method bisa menerima objek lain dari kelas yang sama sebagai
parameter. Ini `Point` dengan method `distance`. Ia memakai `math.sqrt`
dari Bab 13:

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


a = Point(0, 0)
b = Point(3, 4)
print(a.distance(b))
```

Output:

```text
5.0
```

Pada `a.distance(b)`, Python mengisi `self` dengan `a`, dan kamu
memberikan `b` sebagai `other`. Di dalam method, `self.x` adalah x milik
`a` dan `other.x` adalah x milik `b`. Kedua titik dibuat oleh kelas yang
sama, tapi masing-masing punya `x` dan `y` sendiri.

::: try-this
Buka `exercises/27/01-point.py`. Tambahkan method `describe(self)` yang
mencetak titik sebagai `Point at (x, y)`, dengan angka sebenarnya.
Panggil pada `a` dan pada `b`.
:::

## Setiap instance punya attribute sendiri

Setiap pemanggilan kelas membuat objek baru yang terpisah. Mengubah
attribute pada satu instance tidak menyentuh yang lain:

```python
class Point:
    def __init__(self, x, y):
        self.x = x
        self.y = y


a = Point(1, 2)
b = Point(1, 2)
b.x = 99
print(a.x, b.x)
```

Output:

```text
1 99
```

`a` dan `b` dimulai dengan angka yang sama, tapi keduanya dua objek.
`b.x = 99` hanya mengubah `b`.

## `b = a` bukan salinan

Bab 22a menunjukkan bahwa memasukkan list ke variabel kedua tidak
menyalinnya. Objek berperilaku sama. Lanjutkan program di atas: `c = a`
menjadikan `c` nama kedua untuk objek yang sudah dinamai `a`:

```python
c = a
c.x = 50
print(a.x, c.x)
print(a is c)
print(a is b)
```

Output:

```text
50 50
True
False
```

Bab 17 memakai `is` dengan `None`. Secara umum, `is` menanyakan apakah
dua nama menunjuk ke objek yang persis sama. `a is c` bernilai `True`: satu objek, dua nama, jadi perubahan lewat
`c` terlihat lewat `a`. `a is b` bernilai `False`: dua objek yang
kebetulan mirip. Untuk mendapat titik kedua yang terpisah, panggil kelasnya
lagi: `Point(a.x, a.y)`.

Hal yang sama terjadi saat kamu memberikan objek ke sebuah fungsi.
Parameternya adalah nama lain untuk objekmu, jadi perubahan di dalam
fungsi tetap ada.

Baris-baris ini ada di `exercises/27/03-same-object.py`.

## Kelas kedua: Character

Ini kelas dengan tiga attribute dan tiga method. Method-nya menjaga `hp`
tetap di antara `0` dan `max_hp`:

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


c = Character("Keiko", 100)
c.take_damage(30)
print(c.hp)
c.heal(50)
print(c.hp)
print(c.is_alive())
```

Output:

```text
70
100
True
```

`heal(50)` akan membawa `hp` ke `120`, tapi `if` menghentikannya di
`max_hp`. Setiap `Character(...)` mendapat `name`, `hp`, dan `max_hp`
sendiri. Method-nya ditulis sekali, di kelas, dan setiap instance
memakainya.

::: try-this
Buka `exercises/27/02-character.py`. Buat karakter kedua, `Bo`, dengan
`40` hp, lalu beri Bo kerusakan `50`. Cetak `hp` dan `is_alive()` kedua
karakter. Periksa bahwa Keiko tidak berubah.
:::

## Class attribute: dipakai bersama oleh setiap instance

Sejauh ini setiap attribute diisi pada `self` di `__init__`. Itu
**instance attribute**: setiap objek punya miliknya sendiri.

Variabel yang ditulis langsung di badan kelas, di luar method mana pun,
adalah **class attribute**. Ia milik kelas, dan setiap instance bisa
membacanya:

```python
class Character:
    max_level = 99

    def __init__(self, name):
        self.name = name
        self.level = 1


a = Character("Ada")
b = Character("Ben")
print(a.max_level, b.max_level, Character.max_level)

a.max_level = 5
print(a.max_level, b.max_level, Character.max_level)
```

Output:

```text
99 99 99
5 99 99
```

Saat Python mencari `a.max_level`, ia memeriksa objeknya dulu, lalu
kelasnya. Assignment `a.max_level = 5` tidak mengubah class attribute. Ia
membuat instance attribute baru hanya pada `a`, yang menutupi milik kelas
untuk `a`. `b` tetap membaca `99` dari kelas.

Class attribute cocok untuk nilai yang sama bagi setiap objek dan tidak
pernah berubah, seperti `max_level`.

### Jebakan list bersama

List di badan kelas adalah masalah sungguhan. Mengubah list dengan
`append` bukan assignment, jadi tidak ada instance attribute yang dibuat.
Setiap instance mengubah satu list yang sama milik kelas:

```python
class Team:
    members = []

    def __init__(self, name):
        self.name = name

    def add(self, person):
        self.members.append(person)


red = Team("Red")
blue = Team("Blue")
red.add("Ada")
blue.add("Ben")
print(red.members)
print(blue.members)
```

Output:

```text
['Ada', 'Ben']
['Ada', 'Ben']
```

Kedua tim menampilkan kedua orang, karena `red.members` dan
`blue.members` adalah list yang sama. Perbaikannya: buat list di
`__init__`, sehingga setiap tim mendapat miliknya sendiri:

```python
    def __init__(self, name):
        self.name = name
        self.members = []
```

Dengan perubahan itu, dan `members = []` dihapus dari badan kelas,
program mencetak `['Ada']` lalu `['Ben']`. Aturannya: apa pun yang milik
satu objek, terutama list, diisi pada `self` di `__init__`.

::: try-this
Buka `exercises/27/04-shared-list.py` dan jalankan. Perbaiki bug-nya
seperti dijelaskan di atas, lalu jalankan lagi.
:::

## Dictionary atau kelas?

Dictionary bisa menyimpan data yang sama dengan objek sederhana:

```python
hero = {"name": "Keiko", "hp": 100}
```

```python
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp


hero = Hero("Keiko", 100)
```

| | Dictionary | Kelas |
|---|---|---|
| Membaca nilai | `hero["hp"]` | `hero.hp` |
| Fungsi yang mengolahnya | Terpisah, datanya diberikan | Method, di dalam kelas |
| Salah ketik nama saat membaca | `KeyError: 'hpp'` | `AttributeError: 'Hero' object has no attribute 'hpp'. Did you mean: 'hp'?` |
| Membuat banyak yang serupa | Tulis setiap dictionary | Panggil `Hero(...)` |
| Cocok untuk | Mencari sesuatu lewat key: harga, skor per nama | Benda dengan attribute yang sama dan perilakunya sendiri: pahlawan, musuh, koin |

Keduanya alat yang bagus. Saat kamu mulai menulis beberapa fungsi yang
semuanya menerima jenis dictionary yang sama, kelas biasanya lebih cocok.

## Pekerjaan Rumah

::: homework
### Soal 1 — Kelas Point dengan move

Buka `exercises/27/homework/01-point.py`. Buat kelas `Point` dengan
`distance(other)` seperti di atas, ditambah method `move(dx, dy)` yang
menambahkan `dx` ke `x` dan `dy` ke `y`. Buat `Point(0, 0)` dan
`Point(3, 4)`, cetak jaraknya, geser titik pertama sebesar `(1, 1)`, cetak
posisinya, lalu cetak jaraknya lagi.

### Soal 2 — Kelas Character

Buka `exercises/27/homework/02-character.py`. Buat kelas `Character`
dengan `__init__(name, hp)`, `take_damage(amount)`, `heal(amount)`, dan
`is_alive()`. Tambahkan method `report()` yang mencetak nama, HP saat ini,
HP maksimum, dan apakah karakternya hidup. Jalankan pertarungan kecil:
report, kerusakan 30, report, kerusakan 80, report, heal 20, report.

### Soal 3 — Kelas Rectangle

Buka `exercises/27/homework/03-rectangle.py`. Buat kelas `Rectangle`
dengan `__init__(w, h)`, `area()`, dan `perimeter()`. Uji dengan dua
persegi panjang berbeda ukuran.

### Tantangan — Salinan, bukan nama kedua

Buka `exercises/27/homework/04-copy-point.py`. Buat `Point` dengan method
`copy()` yang mengembalikan `Point` baru dengan `x` dan `y` yang sama.
Tunjukkan perbedaan antara `q = p` dan `r = p.copy()`: ubah `x` lewat
setiap nama dan cetak apa yang terjadi pada `p`. Cetak `p is q` dan
`p is r`, lalu jelaskan hasilnya dalam sebuah komentar.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](27-attributes-and-instances-solutions.html).
