# 29. Inheritance

Anjing dan ikan sama-sama hewan: masing-masing punya nama dan bisa
dideskripsikan. Mereka berbeda dalam beberapa hal: anjing bisa mengambil
bola, ikan tidak. **Inheritance** (pewarisan) membiarkan satu kelas
dibangun di atas kelas lain, sehingga bagian yang sama ditulis sekali dan
setiap kelas baru hanya menambahkan yang berbeda.

## Induk dan anak

Kelas yang menjadi dasar disebut **kelas induk** (parent class). Kelas baru
yang dibangun di atasnya disebut **kelas anak** (child class). Kamu juga
akan membaca *base class* untuk induk dan *subclass* untuk anak; artinya
sama.

Mulai dari induknya. Semua yang dimiliki bersama oleh keluarga itu
ditaruh di sini:

```python
class Animal:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is an animal.")
```

## Anak yang mewarisi semuanya

Tulis nama induk di dalam kurung setelah nama anak. Anak mendapat semua
method induk, termasuk `__init__`:

```python
class Dog(Animal):
    def fetch(self):
        print(f"{self.name} fetches the ball.")


rex = Dog("Rex")
rex.describe()
rex.fetch()
```

Output:

```text
Rex is an animal.
Rex fetches the ball.
```

`Dog` tidak punya `__init__` sendiri, jadi `Dog("Rex")` menjalankan
`__init__` milik `Animal`, yang mengisi `self.name`. `Dog` juga tidak punya
`describe`. Saat kamu memanggil `rex.describe()`, Python mencari
`describe` di objeknya, lalu di `Dog`, lalu di `Animal`, dan memakai yang
pertama ditemukan.

`fetch` hanya didefinisikan di `Dog`. `Animal` biasa tidak punya `fetch`.

### Anak yang kosong: `pass`

Badan kelas tidak boleh kosong; Python butuh setidaknya satu baris. Kalau
anak tidak menambahkan apa-apa, tulis `pass`, perintah yang tidak
melakukan apa-apa:

```python
class Fish(Animal):
    pass


nemo = Fish("Nemo")
nemo.describe()
```

Output:

```text
Nemo is an animal.
```

`Fish` adalah kelas baru yang berperilaku persis seperti `Animal`. `pass`
juga bisa dipakai di badan fungsi yang kosong atau cabang `if` yang kosong.

::: try-this
Buka `exercises/29/01-animals.py`. Tambahkan kelas `Cat` yang mewarisi
`Animal` dan punya method `meow()` yang mencetak `<name>: Meow.`. Buat satu
kucing lalu panggil `describe()` dan `meow()` padanya.
:::

## Override: mengganti method induk

Jika anak mendefinisikan method dengan nama yang sama dengan milik induk,
Python menemukan versi anak lebih dulu dan memakainya. Ini disebut
**override**:

```python
class Dog(Animal):
    def describe(self):
        print(f"{self.name} is a dog.")


Animal("Thing").describe()
Dog("Rex").describe()
```

Output:

```text
Thing is an animal.
Rex is a dog.
```

Induknya tidak berubah. `Animal` biasa tetap memakai `describe`-nya
sendiri.

## Memperluas: memanggil versi induk juga

Kadang kamu ingin method induk *ditambah* sesuatu. `super()` memberimu
kelas induk, jadi `super().describe()` menjalankan `describe` milik
`Animal` pada objek ini:

```python
class Cat(Animal):
    def describe(self):
        super().describe()
        print("  It is also a cat.")


Cat("Tom").describe()
```

Output:

```text
Tom is an animal.
  It is also a cat.
```

::: try-this
Buka `exercises/29/02-override.py` dan jalankan. Lalu tukar dua baris di
dalam `describe()` milik `Cat`, agar `print` ada sebelum
`super().describe()`, dan jalankan lagi. Urutan baris di dalam method
adalah urutan output-nya.
:::

## Anak dengan attribute sendiri

Sering anak butuh data yang tidak dimiliki induk. Anjing tahu sebuah
trik; hewan lain tidak. Anak lalu butuh `__init__` sendiri:

```python
class Dog(Animal):
    def __init__(self, name, trick):
        super().__init__(name)
        self.trick = trick

    def show_trick(self):
        print(f"{self.name} can {self.trick}.")


rex = Dog("Rex", "roll over")
rex.describe()
rex.show_trick()
```

Output:

```text
Rex is an animal.
Rex can roll over.
```

Saat anak mendefinisikan `__init__`, itu menggantikan milik induk, jadi
Python tidak lagi menjalankan `__init__` milik `Animal` dengan sendirinya.
`super().__init__(name)` menjalankannya secara manual, dan itu mengisi
`self.name`. Lalu anak mengisi attribute-nya sendiri. Panggil
`super().__init__(...)` lebih dulu, agar persiapan induk selesai sebelum
anak menambahkan miliknya.

Pola ini penting nanti. Di pygame, objek game sering merupakan anak dari
kelas `Sprite` milik pygame, dan `__init__`-nya diawali
`super().__init__()` sebelum mengisi attribute-nya sendiri. Bab 36a memakai
persis pola itu.

Contoh ini ada di `exercises/29/03-own-attribute.py`. Coba buat anjing
kedua dengan trik lain.

### Kesalahan umum: lupa `super().__init__()`

Tinggalkan pemanggilan itu, dan attribute induk tidak pernah diisi:

```python
class Dog(Animal):
    def __init__(self, name, trick):
        self.trick = trick


rex = Dog("Rex", "roll over")
rex.describe()
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/29/04-forgot-super.py", line 19, in <module>
    rex.describe()
    ~~~~~~~~~~~~^^
  File "/home/keiko/Workspace/Python/exercises/29/04-forgot-super.py", line 10, in describe
    print(f"{self.name} is an animal.")
             ^^^^^^^^^
AttributeError: 'Dog' object has no attribute 'name'
```

Traceback-nya punya dua tempat. Baca dari bawah: error terjadi di dalam
`describe` (baris 10), yang dipanggil dari baris 19. `__init__` milik
`Dog` tidak pernah mengisi `self.name`, dan `__init__` milik `Animal`
tidak pernah berjalan. File-nya adalah `exercises/29/04-forgot-super.py`.

Kalau anak tidak butuh `__init__` sendiri, hilangkan sama sekali, seperti
pada `Dog` pertama dan `Fish`. `__init__` yang hanya memanggil
`super().__init__(name)` tanpa melakukan hal lain tidak diperlukan.

## Catatan samping: `isinstance`

`isinstance(obj, NamaKelas)` mengembalikan `True` jika `obj` dibuat oleh
kelas itu atau oleh salah satu anaknya. Contoh ini memakai `Dog` yang
punya trik, dari "Anak dengan attribute sendiri":

```python
rex = Dog("Rex", "sit")
print(isinstance(rex, Dog))
print(isinstance(rex, Animal))
print(isinstance(Animal("Thing"), Dog))
```

Output:

```text
True
True
False
```

Anjing adalah hewan, tapi hewan belum tentu anjing. Kamu tidak akan
sering butuh `isinstance`; biasanya lebih baik memberi setiap kelas versi
method-nya sendiri dan membiarkan Python memilih yang tepat.

## Pekerjaan Rumah

File pekerjaan rumah ada di `exercises/29/homework/`.

::: homework
### Soal 1 — Vehicle, Car, dan Truck

Buka `exercises/29/homework/01-vehicle.py`. Kelas `Vehicle` dengan
`__init__(name)` dan `describe()` yang mencetak `<name> is a vehicle.`
sudah disediakan, bersama `Car` yang badannya hanya `pass`. Buat sebuah
mobil dan panggil `describe()`. Lalu tambahkan anak `Truck` dengan
attribute sendiri, `load`, dan method `describe_load()` yang mencetak
`<name> carries <load> tonnes.`. Buat sebuah truk dan panggil kedua
method-nya.

### Soal 2 — Override

Buka `exercises/29/homework/02-override.py`. Ubah `Car` agar meng-override
`describe()` untuk mencetak `<name> is a car.`. Periksa bahwa `Vehicle`
tetap bilang "vehicle" dan `Car` bilang "car".

### Soal 3 — Memperluas induk

Buka `exercises/29/homework/03-extend.py`. Ubah `Car` agar `describe()`-nya
lebih dulu memanggil `super().describe()`, lalu mencetak
`  It has four wheels.`. Kedua baris harus muncul.

### Tantangan — Dua anak

Buka `exercises/29/homework/04-two-children.py`. Buat `Animal` dengan
method `move()`, ditambah dua anak, `Bird` dan `Fish`. Masing-masing
meng-override `move()` untuk mencetak cara bergeraknya (`flies`, `swims`).
Buat satu dari masing-masing, taruh dalam list, lalu loop dan panggil
`move()`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](29-inheritance-solutions.html).
