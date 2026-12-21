# 25. Module dan import

Semua program sejauh ini terdiri dari satu file. Ketika program
tumbuh, satu file menjadi panjang dan sulit ditelusuri. Python
memungkinkan kamu membagi program ke beberapa file. **Module** adalah
file `.py` yang fungsi dan variabelnya bisa dipakai oleh file lain.

Kamu sudah memakai module sejak Bab 13: `import math` dan
`import random` memuat module yang ikut terpasang bersama Python. Bab
ini menunjukkan cara menulis module sendiri.

## Module adalah file Python

File `.py` apa pun bisa menjadi module. Tidak ada yang perlu
ditambahkan. Ini `exercises/25/examples/greet.py`:

```python
# Chapter 25 example: a module with two functions.
#
# Run with: python exercises/25/examples/main.py
# main.py in this folder imports it.

def hello(name):
    print(f"Hello, {name}!")

def bye(name):
    print(f"Goodbye, {name}.")
```

File ini hanya mendefinisikan dua fungsi. Kalau dijalankan sendiri, ia
tidak mencetak apa pun, karena tidak ada yang memanggil fungsinya.

## Memakai module dengan `import`

File lain di folder yang sama memuatnya dengan `import`, memakai nama
file tanpa `.py`. Ini `exercises/25/examples/main.py`:

```python
import greet

greet.hello("Keiko")
greet.bye("Keiko")
```

Jalankan dari folder kerja kamu:

```bash
python exercises/25/examples/main.py
```

Output:

```text
Hello, Keiko!
Goodbye, Keiko.
```

`import greet` melakukan tiga hal:

1. Mencari file `greet.py`.
2. **Menjalankan** file itu, dari atas ke bawah. Di sini isinya hanya
   mendefinisikan `hello` dan `bye`.
3. Membuat nama `greet` di `main.py`. Semua yang didefinisikan module
   itu dicapai dengan titik: `greet.hello`, `greet.bye`.

Ini titik yang sama seperti di `math.sqrt` dan `random.randint`.

Kalau beberapa file meng-import module yang sama, Python hanya
menjalankannya pada kali pertama, dan semua file memakai hasil yang
sama.

::: try-this
Jalankan `exercises/25/examples/main.py`. Lalu tambahkan fungsi
`welcome_back(name)` ke `greet.py` yang mencetak
`Welcome back, <name>!`, dan panggil dari `main.py`.
:::

## Di mana Python mencari module

Ketika kamu menjalankan `python exercises/25/examples/main.py`, Python
mencari `greet.py` pertama-tama di folder script yang kamu jalankan,
`exercises/25/examples/`. Setelah itu Python mencari di folder tempat
ia menyimpan module-nya sendiri, seperti `math` dan `random`, dan
module yang nanti kamu install, seperti pygame.

Jadi aturannya: **simpan module di folder yang sama dengan script yang
meng-import-nya.** Folder tempat terminal berada tidak berpengaruh;
jalankan setiap perintah dari folder kerja kamu, seperti di bagian
lain buku ini.

Kalau Python tidak menemukan module-nya, program berhenti dengan
`ModuleNotFoundError: No module named 'greet'`. Periksa ejaan nama
file-nya, dan pastikan file itu ada di folder yang sama dengan
script-nya.

::: warn
Jangan memberi file kamu nama module yang kamu pakai: `random.py`,
`math.py` atau `pygame.py`. Python mencari di folder script kamu lebih
dulu, jadi `import random` akan memuat file *kamu*, bukan milik Python.
Program dadu ini disimpan sebagai `random.py`:

```python
# my dice game
import random

print(random.randint(1, 6))
```

Program itu berhenti seperti ini:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/random.py", line 2, in <module>
    import random
  File "/home/keiko/Workspace/Python/random.py", line 4, in <module>
    print(random.randint(1, 6))
          ^^^^^^^^^^^^^^
AttributeError: module 'random' has no attribute 'randint' (consider renaming '/home/keiko/Workspace/Python/random.py' since it has the same name as the standard library module named 'random' and prevents importing that standard library module)
```

Perbaikannya adalah mengganti nama file kamu, misalnya menjadi
`dice_game.py`. Di Ubuntu, error yang sama bisa diikuti laporan kedua
yang lebih panjang, diawali `Error in sys.excepthook`; mengganti nama
file memperbaiki keduanya.
:::

## `from module import name`

Untuk memakai fungsi tanpa nama module di depannya, import nama itu
sendiri:

```python
from greet import hello, bye

hello("Keiko")
bye("Keiko")
```

Panggilannya lebih pendek, tetapi pembaca tidak lagi melihat dari mana
`hello` berasal. Di program kecil kedua cara sama baiknya; di program
yang lebih besar, `import greet` dan `greet.hello` lebih mudah diikuti.

## `import module as name`

Sebuah module bisa diberi nama lain, biasanya yang lebih pendek, untuk
file ini:

```python
import random as r

print(r.randint(1, 6))
```

`r` sekarang adalah nama lain untuk module `random`, jadi `r.randint`
sama dengan `random.randint`. Program ini mencetak angka acak dari 1
sampai 6.

## Menjalankan module sendiri: `__name__`

Module sering punya beberapa baris tes: panggilan yang menunjukkan
bahwa fungsinya bekerja. Taruh baris-baris itu di bagian bawah
`dice.py` tanpa pelindung apa pun:

```python
import random

def roll():
    return random.randint(1, 6)

def roll_two():
    return roll() + roll()

print("Testing dice.py")
print("One die:", roll())
print("Two dice:", roll_two())
```

Lalu sebuah game yang meng-import-nya:

```python
import dice

print("You roll", dice.roll_two())
```

Game-nya ikut mencetak baris-baris tes.

Output:

```text
Testing dice.py
One die: 6
Two dice: 10
You roll 6
```

Angkamu akan berbeda: angkanya acak. Baris tes ikut berjalan di dalam
game, karena `import` menjalankan seluruh module.

Python memberi setiap file sebuah variabel `__name__` (dua garis bawah
di setiap sisi). Di file yang kamu jalankan, `__name__` berisi teks
`"__main__"`. Di file yang di-import, isinya nama module, di sini
`"dice"`. Jadi `if` ini hanya bernilai benar ketika file-nya dijalankan
langsung:

```python
if __name__ == "__main__":
    print("Testing dice.py")
    print("One die:", roll())
    print("Two dice:", roll_two())
```

Begitulah akhir `exercises/25/examples/dice.py`. Kalau dijalankan
sendiri, file itu mencetak tesnya. Kalau di-import oleh
`exercises/25/examples/game.py`, file itu hanya menyediakan `roll` dan
`roll_two`, dan game-nya mencetak satu baris:

```text
You roll 5
```

::: try-this
Jalankan `exercises/25/examples/dice.py`, lalu
`exercises/25/examples/game.py`. Kemudian pindahkan tiga baris tes di
`dice.py` keluar dari blok `if` (hapus indentasinya dan baris `if`-nya),
lalu jalankan `game.py` lagi untuk melihat tesnya berjalan di dalam
game.
:::

## Folder `__pycache__`

Setelah kamu menjalankan script yang meng-import module kamu, muncul
folder `__pycache__` di samping module itu, berisi file seperti
`greet.cpython-314.pyc` (angkanya adalah versi Python kamu). Python
menyimpan salinan module yang sudah
disiapkan di sana, supaya import berikutnya lebih cepat. Kamu tidak
perlu membuka atau mengubahnya, dan folder itu aman dihapus; Python
membuatnya lagi saat dibutuhkan.

## Nama untuk pemakaian internal: `_name`

Sebuah module bisa punya fungsi pembantu yang hanya dimaksudkan untuk
dipanggil oleh fungsi di module itu sendiri. Kebiasaannya, nama fungsi
seperti itu diawali garis bawah. Sebuah module `stats.py` bisa
berisi:

```python
def _clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

def heal(hp, amount):
    return _clamp(hp + amount, 0, 100)
```

`_clamp` memberi tahu pembaca: "dipakai di dalam module ini, jangan
dipanggil dari luar". File lain memanggil `stats.heal(95, 20)`, yang
memberikan `100`. Python tidak melarang file itu juga memanggil
`stats._clamp`; garis bawah itu kesepakatan antar-programmer,
bukan kunci.

## Pekerjaan Rumah bab ini

Setiap soal punya folder sendiri dengan dua file: sebuah module dan
`main.py` yang memakainya. `main.py` sudah disediakan; kamu menulis
module-nya. Jalankan setiap soal dari folder kerja kamu, misalnya:

```bash
python exercises/25/homework/01-greet-module/main.py
```

Selama module-nya belum mendefinisikan fungsinya, menjalankan `main.py`
berhenti dengan error seperti `AttributeError: module 'greet' has no
attribute 'welcome'`. Itu memang seharusnya: error-nya hilang begitu
module-nya punya fungsi dengan nama itu.

## Pekerjaan Rumah

::: homework
### Soal 1 — Module greet

Folder: `exercises/25/homework/01-greet-module/`.

Lengkapi `greet.py` supaya punya dua fungsi:

- `welcome(name)` mencetak `Welcome, <name>!`.
- `farewell(name, place)` mencetak
  `Goodbye, <name>. See you at the <place>.`

File `main.py` sudah disediakan dan sudah memanggil kedua fungsi itu.

### Soal 2 — Math helpers

Folder: `exercises/25/homework/02-math-helpers/`.

Tulis `math_helpers.py` dengan dua fungsi:

- `double(x)` mengembalikan `x * 2`.
- `triple(x)` mengembalikan `x * 3`.

`main.py` memanggil keduanya dan mencetak hasilnya.

### Soal 3 — Counter

Folder: `exercises/25/homework/03-counter/`.

Tulis `counter.py` dengan variabel `_count` di bagian atas, mulai dari
`0`, dan tiga fungsi:

- `increment()` menambah counter sebanyak 1.
- `get()` mengembalikan nilai saat ini.
- `reset()` mengembalikan counter ke 0.

Beri baris `global` hanya pada fungsi yang meng-assign ke `_count`
(Bab 21a).

### Tantangan — String utilities

Folder: `exercises/25/homework/04-string-utils/`.

Tulis `string_utils.py` dengan tiga fungsi ini, dengan nama persis
seperti ini, karena `main.py` memanggilnya:

- `shout(s)` mengembalikan `s` dalam huruf kapital dengan `!` di
  akhirnya.
- `echo(s, n)` mengembalikan `s` yang ditulis `n` kali dengan satu
  spasi di antaranya, misalnya `echo("hi", 3)` memberikan
  `"hi hi hi"`. Buat list di dalam loop, lalu `join`.
- `reverse_words(s)` mengembalikan kata-kata `s` dalam urutan terbalik:
  `"one two three"` memberikan `"three two one"`.

Tambahkan blok tes `__name__ == "__main__"` di bagian bawah
`string_utils.py` yang mencoba setiap fungsi.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](25-modules-and-import-solutions.html).
