# 21a. Tuple dan scope

Halaman ini melanjutkan Bab 21. Isinya fungsi yang mengembalikan lebih
dari satu nilai, dan tempat variabel-variabel sebuah program "hidup".

## Tuple

**Tuple** adalah sekelompok nilai yang ditulis dengan koma, biasanya di
dalam tanda kurung:

```python
point = (3, 4)
print(point)
print(point[0])
print(point[1])
```

Output:

```text
(3, 4)
3
4
```

Kamu membaca satu nilai dengan posisinya di dalam kurung siku, sama
seperti membaca satu karakter string di Bab 14: nilai pertama ada di
posisi `0`.

**Unpacking** memasukkan setiap nilai tuple ke variabelnya sendiri,
secara berurutan:

```python
point = (3, 4)
x, y = point
print(x)
print(y)
```

Output:

```text
3
4
```

Jumlah nama di kiri harus sama dengan jumlah nilai. Assignment dua
variabel `name, level = "Keiko", 7` dari Bab 11 adalah hal yang sama:
sisi kanan adalah tuple tanpa tanda kurung, dan sisi kiri
meng-unpack-nya.

## Menukar dua variabel

Unpacking juga bisa menukar nilai dua variabel dalam satu baris:

```python
a = 1
b = 2
a, b = b, a
print(a, b)
```

Output:

```text
2 1
```

Python lebih dulu membuat tuple di sisi kanan, `(2, 1)`, dari nilai
yang lama, lalu meng-unpack-nya ke `a` dan `b`. Tanpa unpacking kamu
butuh variabel ketiga untuk menyimpan satu nilai sementara nilai itu
ditimpa.

Tuple tidak bisa diubah setelah dibuat. `point[0] = 5` menghentikan
program:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/point.py", line 2, in <module>
    point[0] = 5
    ~~~~~^^^
TypeError: 'tuple' object does not support item assignment
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di
antara folder.

Untuk mendapat titik yang lain, buat tuple baru: `point = (5, 4)`.

## Mengembalikan lebih dari satu nilai

Fungsi mengembalikan satu nilai, tetapi nilai itu bisa berupa tuple.
Tulis nilai-nilainya setelah `return` dengan koma:

```python
def divide(a, b):
    return a // b, a % b

q, r = divide(17, 5)
print(q, r)

result = divide(20, 6)
print(result)
print(result[0])
```

Output:

```text
3 2
(3, 2)
3
```

`divide(17, 5)` mengembalikan tuple `(3, 2)`: hasil `17 // 5` dan
sisanya, `17 % 5`. Pemanggilan pertama meng-unpack-nya ke `q` dan `r`.
Pemanggilan kedua menyimpan seluruh tuple di `result`.

::: try-this
Buka `exercises/21/02-divmod.py` dan jalankan. Tambahkan pemanggilan
`divide(100, 7)`, unpack hasilnya, dan cetak sebagai
`100 / 7 = 14 remainder 2`.
:::

## Variabel lokal

Variabel yang dibuat di dalam fungsi adalah **variabel lokal**. Ia
hanya ada selama pemanggilan itu berjalan. Saat fungsi kembali,
variabel itu hilang, dan pemanggilan berikutnya mulai tanpa variabel
itu:

```python
def counter_step():
    count = 0
    count = count + 1
    return count

print(counter_step())
print(counter_step())
print(counter_step())
```

Output:

```text
1
1
1
```

Setiap pemanggilan membuat `count` baru, mengisinya `0`, lalu `1`.
Parameter juga variabel lokal. Dua fungsi masing-masing boleh punya
variabel lokal bernama `count` tanpa saling memengaruhi.

Variabel yang dibuat di luar semua fungsi, di tingkat teratas file,
adalah **variabel global**. Ia ada sampai program selesai.

## Membaca global, meng-assign global

Fungsi bisa membaca variabel global tanpa kode tambahan:

```python
greeting = "Welcome"

def greet(name):
    print(f"{greeting}, {name}!")

greet("Keiko")
```

Output:

```text
Welcome, Keiko!
```

Meng-assign berbeda. Jika sebuah fungsi meng-assign sebuah nama di
mana pun di dalam isinya, Python menganggap nama itu variabel lokal
untuk seluruh fungsi. `exercises/21/06-unbound-local.py` crash karena
hal ini:

```python
score = 0

def add_point():
    score = score + 1

add_point()
print(score)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/21/06-unbound-local.py", line 14, in <module>
    add_point()
    ~~~~~~~~~^^
  File "/home/keiko/Workspace/Python/exercises/21/06-unbound-local.py", line 12, in add_point
    score = score + 1
            ^^^^^
UnboundLocalError: cannot access local variable 'score' where it is not associated with a value
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di
antara folder. Traceback ini punya dua baris `File`: pemanggilan di
baris 14, dan baris di dalam `add_point` tempat error terjadi. `score = score + 1` meng-assign `score`, jadi di dalam
`add_point` nama `score` adalah variabel lokal. Sisi kanan membaca
variabel lokal itu sebelum ia punya nilai.

Untuk meng-assign variabel global, tulis baris `global` di bagian atas
isi fungsi:

```python
total = 0

def step():
    global total
    total = total + 1
    return total

print(step())
print(step())
print(step())
```

Output:

```text
1
2
3
```

`global total` memberi tahu Python bahwa `total` di dalam `step`
adalah `total` yang global, bukan variabel lokal baru. Nilainya
sekarang terbawa dari satu pemanggilan ke pemanggilan berikutnya.

::: try-this
Jalankan `exercises/21/06-unbound-local.py` dan baca error-nya.
Perbaiki dengan menambahkan satu baris ke `add_point`. Lalu buka
`exercises/21/03-counter-scope.py` dan jalankan untuk membandingkan
`counter_step` dengan `step`.
:::

## Mengubah list global

**List** (Bab 22) menyimpan beberapa nilai di dalam kurung siku,
misalnya `["torch", "rope"]`. `inventory.append(item)` menambahkan
`item` ke akhir list `inventory`. Fungsi bisa melakukan ini pada list
global tanpa baris `global`:

`[]` adalah list kosong.

```python
inventory = []

def pick_up(item):
    inventory.append(item)
    print(f"You pick up the {item}.")

pick_up("torch")
pick_up("rope")
print(inventory)
```

Output:

```text
You pick up the torch.
You pick up the rope.
['torch', 'rope']
```

`.append` mengubah list itu sendiri. Nama `inventory` hanya dibaca,
tidak pernah di-assign, jadi tetap merujuk ke yang global. Baris
`inventory = ["sword"]` di dalam fungsi adalah assignment, dan akan
butuh `global inventory`.

| Di dalam fungsi | Contoh | Perlu `global`? |
|---|---|---|
| Membaca global | `print(greeting)` | Tidak |
| Meng-assign global | `score = score + 1` | Ya |
| Mengubah isi list global | `inventory.append("torch")` | Tidak |
| Meng-assign list baru ke nama global | `inventory = []` | Ya |

::: try-this
Buka `exercises/21/07-global-list.py` dan jalankan. Tambahkan fungsi
`shout()` yang mencetak `greeting` dalam huruf besar dengan `.upper()`
(Bab 12), lalu panggil setelah `greet("Keiko")`. Fungsi itu hanya
membaca `greeting`, jadi tidak perlu baris `global`. Baris output yang
baru adalah `WELCOME`.
:::

Pakai `global` seperlunya saja. Program yang banyak fungsinya mengubah
banyak variabel global sulit diikuti, karena fungsi mana pun bisa saja
mengubah nilai mana pun. Bab 26 menunjukkan kelas, cara yang lebih
rapi untuk menyimpan data bersama fungsi-fungsi yang mengubahnya.

## Pekerjaan Rumah

::: homework
### Soal 1 — Swap

Buka `exercises/21/homework/04-swap.py`. Tulis `swap(a, b)` yang
mengembalikan dua nilai dengan urutan terbalik. Buat dua variabel `x`
dan `y`, cetak keduanya, panggil `swap(x, y)` dan unpack hasilnya
kembali ke `x` dan `y`, lalu cetak lagi.

### Soal 2 — Terkecil dan terbesar

Buka `exercises/21/homework/06-min-max.py`. Tulis
`smallest_and_largest(a, b, c)` yang mengembalikan dua nilai: yang
terkecil dari tiga bilangan itu dan yang terbesar. Pakai `if`, bukan
`min` atau `max`. Unpack hasilnya dan cetak keduanya. Tes dengan
`7, 2, 9` dan dengan `5, 5, 1`.

### Tantangan — Pencatat skor

Buka `exercises/21/homework/07-score.py`. File ini punya variabel
global `score` dan list global `history`. Tulis `add_points(n)`, yang
menambahkan `n` ke `score` dan meng-append teks `+<n>` ke `history`,
dan `reset()`, yang mengembalikan `score` ke `0`. Beri baris `global`
hanya pada fungsi yang membutuhkannya.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](21a-tuples-and-scope-solutions.html).
Setelah itu, lanjutkan ke [Bab 22 — List](22-lists.html).
