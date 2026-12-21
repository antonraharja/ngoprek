# 26. Kelas dan objek

Kamu sudah pernah memakai objek. String adalah objek, begitu juga list.
`"keiko".upper()` dan `scores.append(10)` memanggil **method**: fungsi
yang menjadi milik nilai di depan titik. Bab ini menunjukkan cara membuat
jenis objek sendiri, dengan data dan method-nya sendiri.

## Data dan fungsi, cara panjang

Mulai dari yang sudah kamu tahu. Sebuah dictionary (Bab 23) bisa
menyimpan penghitung, dan sebuah fungsi bisa mengubahnya:

```python
counter = {"count": 0}

def step(c):
    c["count"] = c["count"] + 1

step(counter)
step(counter)
step(counter)
print(counter["count"])
```

Output:

```text
3
```

Ini berjalan, tapi data dan fungsi yang mengubahnya terpisah. Setiap
pemanggilan harus menyerahkan dictionary-nya: `step(counter)`. Tidak ada
yang menyatakan bahwa `step` milik penghitung. Kelas menyatukan keduanya.

## Kelas dan instance

**Kelas** adalah deskripsi suatu jenis objek baru: data apa yang
disimpannya dan apa yang bisa dilakukannya. **Instance** adalah satu objek
yang dibuat dari sebuah kelas. Kata **objek** artinya sama dengan instance.

Satu kelas bisa membuat banyak instance, seperti satu cetakan kue membuat
banyak kue. Ini penghitung yang tadi, sebagai kelas:

```python
class Counter:
    def __init__(self):
        self.count = 0

    def step(self):
        self.count = self.count + 1


counter = Counter()
counter.step()
counter.step()
counter.step()
print(counter.count)
```

Output:

```text
3
```

`class Counter:` memulai kelas. Semua yang menjorok di bawahnya termasuk
kelas itu. Nama kelas diawali huruf besar menurut kebiasaan: `Counter`,
`Dog`, `Point`.

`counter = Counter()` memanggil kelas seperti fungsi. Itu membuat instance
baru dan menyimpannya di variabel `counter`.

Tiga bagian berikut menjelaskan isi kelas tersebut.

## `__init__`: method persiapan

`__init__` adalah method persiapan yang dijalankan Python tepat setelah
objek dibuat. Kamu tidak pernah memanggilnya sendiri: `Counter()` membuat
objek lalu menjalankan `__init__` padanya. Tugasnya memberi objek baru itu
data awalnya.

Namanya punya dua garis bawah sebelum dan dua sesudah `init`. Python
memakai nama berbentuk seperti ini untuk method khusus yang dipanggilnya
untukmu. Ketik keempat garis bawahnya; `_init_` dengan satu di tiap sisi
hanyalah method biasa yang tidak pernah dipanggil Python.

## `self`: objek itu sendiri

Parameter pertama setiap method adalah `self`. Saat method berjalan,
`self` adalah objek yang sedang dikerjakan method itu.

Di dalam `__init__`, `self` adalah penghitung yang baru dibuat, jadi
`self.count = 0` menyimpan nilai `0` *pada objek itu* dengan nama `count`.

`self` hanyalah kebiasaan, tapi semua program Python memakainya. Pakai
juga.

## Method: fungsi di dalam kelas

**Method** adalah fungsi yang didefinisikan di dalam kelas. `step` adalah
method dari `Counter`.

Saat kamu menulis `counter.step()`, Python meneruskan objek di depan titik
sebagai argumen pertama. Jadi `counter.step()` sama dengan
`Counter.step(counter)`: di dalam `step`, `self` adalah `counter`. Itulah
sebabnya pemanggilannya berkurung kosong, sedangkan definisinya punya satu
parameter.

Bandingkan dengan versi dictionary. `step(counter)` menyerahkan data
secara manual. `counter.step()` menyerahkannya untukmu, dan `step` kini
tinggal di dalam kelas yang memilikinya.

::: try-this
Buka `exercises/26/01-counter.py`. Tambahkan method `step_by(self, n)`
yang menambahkan `n` ke `self.count`. Panggil `counter.step_by(10)` di
bagian bawah file, lalu cetak `counter.count` lagi. Hasilnya harus `13`.
:::

## Attribute: data yang disimpan objek

`self.count` adalah **attribute**: nilai bernama yang disimpan pada
objek. Baca dengan `objek.nama`, seperti `print(counter.count)`. Ubah
dengan `objek.nama = nilai`. Beberapa bahasa lain menyebutnya *field*;
istilah Python adalah attribute.

`__init__` bisa menerima lebih banyak parameter, sehingga setiap objek
dimulai dengan nilainya sendiri. Ini seekor anjing dengan nama dan jumlah
gonggongan yang tersisa:

```python
class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left

    def bark(self):
        if self.barks_left <= 0:
            print(f"{self.name} is hoarse.")
            return
        print(f"{self.name}: Woof!")
        self.barks_left = self.barks_left - 1


dog = Dog("Rex", 3)
dog.bark()
dog.bark()
dog.bark()
dog.bark()
```

Output:

```text
Rex: Woof!
Rex: Woof!
Rex: Woof!
Rex is hoarse.
```

`Dog("Rex", 3)` membuat objek dan menjalankan `__init__` dengan
`name = "Rex"` dan `barks_left = 3`. Python mengisi `self` sendiri, jadi
kamu hanya memberikan dua nilai lainnya. Baris `self.name = name` menyalin
parameter ke attribute, sehingga nilainya tetap ada pada objek setelah
`__init__` selesai. Parameter `name` hilang begitu `__init__` kembali;
attribute `self.name` tetap ada.

Setiap `bark()` membaca dan mengubah `barks_left` milik anjing itu
sendiri. Itulah inti sebuah objek: data, ditambah method yang bekerja
padanya.

::: try-this
Buka `exercises/26/03-dog.py`. Buat anjing kedua dengan nama lain dan
`1` gonggongan, lalu suruh menggonggong dua kali. Periksa bahwa gonggongan
Rex tidak terpengaruh.
:::

## Tipe bawaan bekerja dengan cara yang sama

String, list, dan dictionary juga kelas, dan method-nya memakai mekanisme
yang sama. `name.upper()` meneruskan `name` ke method `upper` milik string
sebagai `self`:

```python
name = "keiko"

print(name.upper())
print(name.count("k"))
```

Output:

```text
KEIKO
2
```

Contoh ini ada di `exercises/26/02-string-methods.py`.

## Mencetak objek

Cetak objek dari kelas buatanmu, dan Python tidak tahu apa yang harus
ditampilkan:

```python
class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left


rex = Dog("Rex", 3)
print(rex)
```

Output:

```text
<__main__.Dog object at 0x77ed39e90d70>
```

`__main__` adalah file yang kamu jalankan (Bab 25), `Dog` adalah
kelasnya, dan angka heksadesimal itu adalah letak objek di memori. Angka
itu berbeda setiap kali program dijalankan.

Untuk memilih teksnya sendiri, tambahkan method `__str__` yang
mengembalikan string. Ini method khusus lain: `print()` memanggilnya
untukmu.

```python
class Dog:
    def __init__(self, name, barks_left):
        self.name = name
        self.barks_left = barks_left

    def __str__(self):
        return f"{self.name} ({self.barks_left} barks left)"


rex = Dog("Rex", 3)
print(rex)
print("My dog: " + str(rex))
```

Output:

```text
Rex (3 barks left)
My dog: Rex (3 barks left)
```

`str(rex)` (Bab 9) juga memakai `__str__`. `__str__` harus `return`
teksnya, bukan mencetaknya.

::: try-this
Buka `exercises/26/04-print-object.py` dan jalankan. Tambahkan method
`__str__` di atas dan jalankan lagi.
:::

## Kesalahan umum: lupa `self`

Tinggalkan `self` dari definisi method, dan pemanggilannya gagal:

```python
class Counter:
    def __init__(self):
        self.count = 0

    def step():
        self.count = self.count + 1


counter = Counter()
counter.step()
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/26/05-missing-self.py", line 14, in <module>
    counter.step()
    ~~~~~~~~~~~~^^
TypeError: Counter.step() takes 0 positional arguments but 1 was given
```

`counter.step()` berkurung kosong, tapi pesannya bilang satu argumen
diberikan. Satu argumen itu adalah objeknya sendiri, yang selalu diteruskan
Python. `step` tidak punya parameter untuk menerimanya. Perbaikannya:
taruh `self` paling depan di setiap method: `def step(self):`. File-nya
adalah `exercises/26/05-missing-self.py`. Di Windows, path di pesan itu
diawali `C:\Workspace\Python\`.

Kesalahan yang mirip: menulis `count = 0` alih-alih `self.count = 0` di
`__init__`. Itu membuat variabel biasa yang hilang saat `__init__` selesai,
dan `counter.count` nantinya gagal dengan `AttributeError`.

## Pekerjaan Rumah

::: homework
### Soal 1 — Objek penghitung

Buka `exercises/26/homework/01-counter-object.py`. Buat kelas `Counter`
dengan attribute dan method berikut:

- `self.count`: dimulai dari `0`.
- `inc()`: menambah `1`.
- `get()`: mengembalikan nilai hitungan saat ini.
- `reset()`: mengembalikan `count` ke `0`.

Panggil secara berurutan dan cetak nilainya di setiap langkah.

### Soal 2 — Anjing yang menggonggong

Buka `exercises/26/homework/02-dog.py`. Buat kelas `Dog` dengan attribute
`name`, method `bark()` yang mencetak `<name>: Woof!`, dan method
`__str__` yang mengembalikan `<name> the dog`. Buat dua anjing dengan nama
berbeda. Panggil `bark()` pada keduanya, lalu cetak keduanya.

### Soal 3 — Objek kalkulator

Buka `exercises/26/homework/03-calculator.py`. Buat kelas `Calculator`
dengan:

- `self.value`: dimulai dari `0`.
- `add(n)`: menambahkan `n` ke `self.value`.
- `sub(n)`: mengurangi dengan `n`.
- `mul(n)`: mengalikan dengan `n`.
- `show()`: mencetak `Value: ` dan nilai saat ini.

Lakukan beberapa pemanggilan berturut-turut dan periksa bahwa nilainya
berubah sesuai harapan.

### Tantangan — Stack

**Stack** adalah tumpukan nilai yang hanya bisa ditambah dan diambil dari
atas, seperti tumpukan piring. Nilai terakhir yang kamu taruh adalah yang
pertama kamu ambil. Menaruh nilai disebut *push*; mengambil nilai teratas
disebut *pop*.

Buka `exercises/26/homework/04-stack.py`. Buat kelas `Stack` dengan:

- `self.items`: sebuah list, kosong di awal.
- `push(v)`: menaruh `v` di atas.
- `pop()`: mengambil nilai teratas dan mengembalikannya.
- `peek()`: mengembalikan nilai teratas tanpa mengambilnya, atau `None`
  jika stack kosong.
- `size()`: mengembalikan jumlah nilai yang tersimpan.

Pakai ujung list sebagai bagian atas: `self.items.append(v)` dan
`self.items.pop()` tanpa indeks sama-sama bekerja di sana (Bab 22).

Masukkan tiga nilai dengan `push`, lalu cetak hasil `size()`, `peek()`,
`pop()`, `pop()` dan `size()`, berurutan.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](26-classes-and-objects-solutions.html).
