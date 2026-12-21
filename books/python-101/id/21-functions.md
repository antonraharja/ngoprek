# 21. Fungsi

Kamu sudah memanggil fungsi sejak Bab 7: `print`, lalu `input`,
`int`, `random.randint` dan `math.sqrt`. Sekarang kamu menulis fungsi
sendiri. **Fungsi** adalah sepotong pekerjaan yang diberi nama, yang
bisa kamu jalankan berulang kali dengan menulis namanya.

Di Bab 5 kamu memecah pekerjaan besar menjadi langkah-langkah kecil
yang diberi nama. Fungsi adalah cara menulis salah satu langkah itu di
Python.

## Mendefinisikan dan memanggil

Fungsi paling sederhana:

```python
def greet():
    print("Hello!")

greet()
greet()
```

Output:

```text
Hello!
Hello!
```

`def` memulai sebuah **definisi**: nama `greet`, tanda kurung kosong,
dan titik dua. Baris-baris yang menjorok di bawahnya adalah **isi**
(body) fungsi, jenis blok yang sama dengan isi sebuah `if` (Bab 16).
Mendefinisikan fungsi tidak menjalankan isinya. Menulis `greet()`
**memanggil** fungsi itu: Python menjalankan isinya, lalu melanjutkan
ke baris setelah pemanggilan.

Python menjalankan file dari atas ke bawah, jadi `def` harus ada
sebelum pemanggilan pertama. Taruh fungsi-fungsimu di bagian atas file
dan kode yang memanggilnya di bawah.

## Parameter dan argumen

Fungsi bisa menerima nilai untuk diolah. Kamu menamai nilai-nilai itu
di dalam tanda kurung; nama-nama ini disebut **parameter**:

```python
def greet(name):
    print(f"Hello, {name}!")

greet("Keiko")
greet("Budi")
```

Output:

```text
Hello, Keiko!
Hello, Budi!
```

Nilai yang kamu tulis di pemanggilan, misalnya `"Keiko"`, adalah
**argumen**. Pada setiap pemanggilan, Python mengisi parameter `name`
dengan argumen itu, lalu menjalankan isinya. Dengan dua parameter,
argumen dicocokkan menurut posisi: argumen pertama masuk ke parameter
pertama, argumen kedua ke parameter kedua:

```python
def add(a, b):
    print(f"{a} + {b} = {a + b}")

add(3, 4)
```

Output:

```text
3 + 4 = 7
```

Jumlah argumen harus sama dengan jumlah parameter. `add(1, 2, 3)`
menghentikan program:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/add.py", line 4, in <module>
    add(1, 2, 3)
    ~~~^^^^^^^^^
TypeError: add() takes 2 positional arguments but 3 were given
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di
antara folder.

Dengan argumen yang kurang, `add(1)`, pesannya adalah
`add() missing 1 required positional argument: 'b'`.

## Nilai default

Parameter bisa punya **nilai default**, ditulis `name=value` di
definisi. Jika pemanggilan tidak menyertakan argumen itu, nilai
default yang dipakai:

```python
def greet(name="World"):
    print(f"Hello, {name}!")

greet("Keiko")
greet()
```

Output:

```text
Hello, Keiko!
Hello, World!
```

Parameter dengan nilai default ditulis setelah parameter yang tidak
punya nilai default.

## Keyword argument

Pemanggilan juga bisa menyebut nama parameter yang diisinya:
`name=value` di dalam pemanggilan. Ini disebut **keyword argument**.
Kamu sudah memakainya sejak Bab 9: `sep=` dan `end=` adalah keyword
argument dari `print`.

```python
def describe(name, level, hp=100):
    print(f"{name}: level {level}, {hp} HP")

describe("Keiko", 7)
describe(name="Budi", level=3, hp=40)
describe(level=12, name="Sari")
```

Output:

```text
Keiko: level 7, 100 HP
Budi: level 3, 40 HP
Sari: level 12, 100 HP
```

Dengan keyword argument, urutan di pemanggilan tidak penting, dan
pemanggilan itu sendiri menunjukkan untuk apa setiap nilai. Dalam satu
pemanggilan, argumen menurut posisi ditulis lebih dulu, baru keyword
argument.

## `return`: mengembalikan nilai

Fungsi bisa mengembalikan sebuah nilai ke baris yang memanggilnya,
dengan `return`:

```python
def square(n):
    return n * n

result = square(5)
print(result)
print(square(7))
print(square(3) + 1)
```

Output:

```text
25
49
10
```

Pemanggilan `square(5)` diganti dengan nilai yang dikembalikannya,
`25`, jadi kamu bisa menyimpannya di variabel, mencetaknya, atau
memakainya dalam perhitungan. `return` juga langsung mengakhiri
fungsi: baris-baris setelahnya di dalam isi fungsi tidak dijalankan.

::: try-this
Buka `exercises/21/01-square.py` dan jalankan. Tambahkan fungsi
`cube(n)` yang mengembalikan `n ** 3`, lalu tambahkan `print(cube(3))`
di akhir. Baris terakhir output-nya seharusnya `27`.
:::

## `print` atau `return`?

Dalam tes kecil keduanya sama-sama menampilkan sesuatu di layar, jadi
mudah tertukar. Tugas keduanya berbeda:

```python
def add_print(a, b):
    print(a + b)

def add_return(a, b):
    return a + b

x = add_print(2, 3)
y = add_return(2, 3)

print("x is", x)
print("y is", y)
```

Output:

```text
5
x is None
y is 5
```

- `add_print` menampilkan `5` di layar, lalu selesai. Ia tidak
  mengembalikan apa-apa. Fungsi tanpa `return` mengembalikan `None`
  (Bab 17), jadi `x` bernilai `None`.
- `add_return` tidak menampilkan apa-apa. Ia mengembalikan `5`, jadi
  `y` bernilai `5`, dan program bisa terus mengolahnya.

Nilai yang hanya dicetak sudah hilang: program tidak bisa
menambahkannya atau membandingkannya. Aturan yang biasa dipakai: fungsi
yang menghitung sesuatu mengembalikan hasilnya, dan kode yang
memanggilnya yang memutuskan apakah hasil itu dicetak.

::: try-this
Buka `exercises/21/04-print-vs-return.py` dan jalankan. Lalu ubah
baris terakhir menjadi `print("y + 1 is", y + 1)` dan jalankan. Ubah
lagi menjadi `print("x + 1 is", x + 1)`. Perubahan kedua berhenti
dengan `TypeError`, karena `x` bernilai `None` dan `None + 1` tidak
punya arti.
:::

## Fungsi yang memanggil fungsi

Isi sebuah fungsi boleh memanggil fungsi lain, termasuk fungsi
buatanmu sendiri:

```python
def square(n):
    return n * n

def sum_of_squares(a, b):
    return square(a) + square(b)

print(sum_of_squares(3, 4))
```

Output:

```text
25
```

`sum_of_squares(3, 4)` memanggil `square(3)`, yang mengembalikan `9`,
lalu `square(4)`, yang mengembalikan `16`, dan mengembalikan `9 + 16`.
Inilah dekomposisi dari Bab 5 dalam bentuk kode: langkah yang lebih
besar ditulis dengan langkah-langkah kecil yang diberi nama, dan
setiap langkah kecil bisa dites sendiri.

::: try-this
Buka `exercises/21/05-calling-functions.py` dan jalankan. Salin fungsi
`cube` buatanmu dari `01-square.py` ke file ini, lalu tambahkan fungsi
`sum_of_cubes(a, b)` yang memakainya, dan cetak `sum_of_cubes(1, 2)`. Kemudian tambahkan pemanggilan `describe`
keempat yang memakai keyword argument dengan urutan pilihanmu.
:::

## `return` lebih awal

Karena `return` mengakhiri fungsi, kamu bisa menangani kasus yang
sederhana lebih dulu lalu keluar:

```python
def absolute(n):
    if n >= 0:
        return n
    return -n

print(absolute(5))
print(absolute(-7))
```

Output:

```text
5
7
```

Tidak perlu `else`. Jika `n >= 0`, fungsi kembali di situ dan baris
terakhir tidak pernah dijalankan. Pengecekan seperti ini di bagian atas
fungsi disebut **guard**.

`return` saja, tanpa nilai, mengakhiri fungsi tanpa mengembalikan
nilai apa pun (pemanggilannya menghasilkan `None`).

Bab 21a melanjutkan dengan fungsi yang mengembalikan lebih dari satu
nilai, dan dengan tempat variabel "hidup".

## Pekerjaan Rumah

::: homework
### Soal 1 — Greet

Buka `exercises/21/homework/01-greet.py`. Tulis fungsi `greet(name)`
yang mencetak `Hello, <name>!`. Panggil dengan tiga nama yang berbeda.

### Soal 2 — is_even

Buka `exercises/21/homework/02-is-even.py`. Tulis `is_even(n)` yang
**mengembalikan** (bukan mencetak) `True` atau `False`, sesuai apakah
`n` genap. Cetak hasil pemanggilannya untuk 4, 7, 0 dan -2.

### Soal 3 — Clamp

Buka `exercises/21/homework/03-clamp.py`. Tulis `clamp(x, lo, hi)` yang
mengembalikan `lo` jika `x` di bawah `lo`, `hi` jika `x` di atas `hi`,
dan `x` jika tidak keduanya. Tes dengan tiga pemanggilan: satu di dalam
rentang, satu di bawah, satu di atas.

### Tantangan — Heal

Buka `exercises/21/homework/05-heal.py`. Salin `clamp` dari Soal 3 ke
file ini. Tulis `heal(hp, amount)` yang mengembalikan HP baru setelah
penyembuhan, tidak pernah di atas 100, dengan memanggil `clamp`. Lalu
tulis `report(name, hp)` yang mencetak `<name> has <hp> HP`. Panggil
`heal` sekali dengan keyword argument, dan cetak tiga laporan: satu
yang tetap di bawah 100, satu yang akan melewati 100, dan satu dengan
HP 0.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](21-functions-solutions.html).
