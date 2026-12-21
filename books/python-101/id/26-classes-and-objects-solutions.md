# 26. Kelas dan objek — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/26/homework/solutions/`.

## Soal 1 — Objek penghitung

**Soal.** Kelas `Counter` dengan method `inc`, `get`, dan `reset`.

**Cara berpikir.** Objek menyimpan keadaannya di satu attribute,
`self.count`, yang diisi `0` oleh `__init__`. Setiap method mengubah
attribute itu (`inc`, `reset`) atau mengembalikannya (`get`). Python
meneruskan objek sebagai `self` saat kamu memanggil method padanya, jadi
setiap method diawali `self`.

**Solusi.**

```python
class Counter:
    def __init__(self):
        self.count = 0

    def inc(self):
        self.count = self.count + 1

    def get(self):
        return self.count

    def reset(self):
        self.count = 0


counter = Counter()
print(counter.get())
counter.inc()
print(counter.get())
counter.inc()
print(counter.get())
counter.inc()
print(counter.get())
counter.reset()
print(counter.get())
```

Output:

```text
0
1
2
3
0
```

**Kesalahan umum.**

- Lupa `self` sebagai parameter pertama method. Pemanggilannya gagal
  dengan `TypeError: Counter.inc() takes 0 positional arguments but 1
  was given`.
- Menulis `count = 0` di `__init__` alih-alih `self.count = 0`. Itu
  variabel biasa yang hilang saat `__init__` selesai, sehingga `get()`
  gagal dengan `AttributeError`.
- Menulis `print(counter.get)` tanpa kurung. Yang tercetak adalah
  keterangan tentang method itu, bukan hasil pemanggilannya.

## Soal 2 — Anjing yang menggonggong

**Soal.** Dua objek `Dog` dengan nama masing-masing, masing-masing dengan
`bark()` dan `__str__()`.

**Cara berpikir.** Setiap pemanggilan `Dog(name)` membuat objek terpisah
dengan `self.name`-nya sendiri. Kode method ditulis sekali di kelas, tapi
`self` adalah objek yang berbeda di setiap pemanggilan, jadi setiap anjing
mencetak namanya sendiri. `__str__` menyusun teks dari attribute yang sama
lalu mengembalikannya; `print()` memanggilnya.

**Solusi.**

```python
class Dog:
    def __init__(self, name):
        self.name = name

    def bark(self):
        print(f"{self.name}: Woof!")

    def __str__(self):
        return f"{self.name} the dog"


rex = Dog("Rex")
lassie = Dog("Lassie")

rex.bark()
lassie.bark()
print(rex)
print(lassie)
```

Output:

```text
Rex: Woof!
Lassie: Woof!
Rex the dog
Lassie the dog
```

**Kesalahan umum.**

- Memakai variabel global `name` di dalam `bark` alih-alih `self.name`.
  Kedua anjing lalu mencetak nama yang sama.
- Mencetak di dalam `__str__` alih-alih mengembalikan teks.
  `print(rex)` lalu gagal dengan `TypeError: __str__ returned non-string
  (type NoneType)`.

## Soal 3 — Objek kalkulator

**Soal.** Objek `Calculator` dengan method aritmetika yang mengubah nilai
yang disimpan.

**Cara berpikir.** Nilainya harus bertahan dari satu pemanggilan ke
pemanggilan berikutnya, jadi ia tinggal di attribute, `self.value`, bukan
di variabel lokal. Setiap method aritmetika membaca `self.value`, menghitung
angka baru, lalu menyimpannya kembali. `show` hanya membacanya.

**Solusi.**

```python
class Calculator:
    def __init__(self):
        self.value = 0

    def add(self, n):
        self.value = self.value + n

    def sub(self, n):
        self.value = self.value - n

    def mul(self, n):
        self.value = self.value * n

    def show(self):
        print(f"Value: {self.value}")


calc = Calculator()
calc.add(10)
calc.show()
calc.mul(3)
calc.show()
calc.sub(5)
calc.show()
```

Output:

```text
Value: 10
Value: 30
Value: 25
```

**Kesalahan umum.**

- Menulis `value = self.value + n` tanpa `self.` di sebelah kiri. Itu
  membuat variabel lokal; nilai yang disimpan tidak pernah berubah dan
  setiap `show()` mencetak `Value: 0`.
- Mengembalikan nilai baru dari setiap method alih-alih menyimpannya di
  `self.value`. Soalnya meminta objek yang mengingatnya.

## Tantangan — Stack

**Soal.** Stack dengan `push`, `pop`, `peek`, dan `size`.

**Cara berpikir.** List sudah mengerjakan sebagian besar tugasnya. Pilih
salah satu ujung list sebagai bagian atas stack. Ujung belakang paling
mudah: `append(v)` menambah di sana, dan `pop()` tanpa indeks mengambil dari
sana sekaligus mengembalikan nilainya. `peek` membaca item terakhir,
`self.items[-1]`, tapi harus memeriksa dulu apakah item itu ada. `size`
adalah `len(self.items)`.

**Solusi.**

```python
class Stack:
    def __init__(self):
        self.items = []

    def push(self, v):
        self.items.append(v)

    def pop(self):
        return self.items.pop()

    def peek(self):
        if len(self.items) == 0:
            return None
        return self.items[-1]

    def size(self):
        return len(self.items)


stack = Stack()
stack.push("a")
stack.push("b")
stack.push("c")
print(stack.size())
print(stack.peek())
print(stack.pop())
print(stack.pop())
print(stack.size())
```

Output:

```text
3
c
c
b
1
```

`"c"` ditaruh terakhir, jadi diambil pertama.

**Kesalahan umum.**

- Memanggil `self.items.pop(0)`. Itu mengambil dari *depan*, sehingga
  nilai yang pertama masuk keluar pertama. Itu antrean (queue), bukan
  stack.
- Tidak memeriksa stack kosong di `peek`. `self.items[-1]` pada list
  kosong memunculkan `IndexError`. `pop()` di sini punya masalah yang
  sama; Bab 30 memperbaikinya.
- Lupa `return` di `pop` atau `peek`. Fungsi tanpa `return`
  mengembalikan `None` (Bab 21).

## Selesai?

Bab berikutnya melihat attribute lebih dekat: apa yang disimpan setiap
instance untuk dirinya sendiri, apa yang dipakai bersama oleh semua instance
sebuah kelas, dan kapan dua nama menunjuk ke objek yang sama.
