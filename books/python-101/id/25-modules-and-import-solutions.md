# 25. Module dan import — Solusi Pekerjaan Rumah

Setiap soal punya folder sendiri di bawah
`exercises/25/homework/solutions/`. Jalankan solusinya dari folder
kerja kamu, misalnya:

```bash
python exercises/25/homework/solutions/01-greet-module/main.py
```

## Soal 1 — Module greet

**Soal.** Lengkapi module `greet.py` dengan `welcome` dan `farewell`.

**Cara berpikir.** Baca `main.py` lebih dulu: file itu memanggil
`greet.welcome("Keiko")` dan `greet.farewell("Keiko", "castle")`. Jadi
`greet.py` butuh dua fungsi dengan nama persis itu: `welcome` menerima
satu argumen dan `farewell` menerima dua, dengan urutan itu.
Module-nya sendiri adalah file Python biasa dengan dua `def`.

**Solusi.** `greet.py`:

```python
def welcome(name):
    print(f"Welcome, {name}!")

def farewell(name, place):
    print(f"Goodbye, {name}. See you at the {place}.")
```

`main.py`:

```python
import greet

greet.welcome("Keiko")
greet.farewell("Keiko", "castle")
```

Output:

```text
Welcome, Keiko!
Goodbye, Keiko. See you at the castle.
```

**Kesalahan umum.**

- Menyimpan `greet.py` di folder yang berbeda dari `main.py`. Python
  mencari di folder script yang kamu jalankan, dan berhenti dengan
  `ModuleNotFoundError: No module named 'greet'`.
- Mengeja fungsi berbeda dari panggilannya, misalnya `Welcome` atau
  `goodbye`. `main.py` lalu berhenti dengan `AttributeError`, misalnya
  `module 'greet' has no attribute 'welcome'`.
- Memberi `farewell` hanya satu parameter. Panggilan
  `greet.farewell("Keiko", "castle")` lalu berhenti dengan
  `TypeError: farewell() takes 1 positional argument but 2 were given`.

## Soal 2 — Math helpers

**Soal.** Sebuah module dengan `double` dan `triple`.

**Cara berpikir.** Bentuknya sama dengan Soal 1, tetapi fungsi-fungsi
ini **mengembalikan** hasilnya, bukan mencetaknya (Bab 21). `main.py`
yang mencetak, dan ia bisa memberikan hasil satu panggilan ke
panggilan lain: `mh.double(mh.triple(5))`.

**Solusi.** `math_helpers.py`:

```python
def double(x):
    return x * 2

def triple(x):
    return x * 3
```

`main.py`:

```python
import math_helpers as mh

print(mh.double(7))
print(mh.triple(7))
print(mh.double(mh.triple(5)))
```

Output:

```text
14
21
30
```

**Kesalahan umum.**

- Mencetak di dalam `double` dan `triple`, bukan mengembalikan nilai.
  Setiap panggilan lalu mencetak angkanya, dan `main.py` mencetak
  `None` sesudahnya. Baris terakhir berhenti dengan `TypeError`, karena
  `mh.triple(5)` bernilai `None` dan `None * 2` tidak punya arti.
- Memberi nama file `math.py`. Nama itu menutupi module `math` milik
  Python (lihat peringatan di bab ini); `math_helpers.py` tidak.

## Soal 3 — Counter

**Soal.** Sebuah module dengan `increment`, `get` dan `reset`, dan
counter yang nilainya bertahan di antara panggilan.

**Cara berpikir.** Variabel lokal dimulai dari awal di setiap panggilan
(Bab 21a), jadi counter-nya harus variabel global milik module:
`_count = 0` di bagian atas `counter.py`. Garis bawah menandainya
untuk dipakai di dalam module saja; `main.py` membacanya lewat
`get()`. Lalu periksa setiap fungsi: `increment` dan `reset`
meng-assign ke `_count`, jadi keduanya butuh `global _count`. `get`
hanya membacanya, jadi tidak butuh apa-apa.

**Solusi.** `counter.py`:

```python
_count = 0

def increment():
    global _count
    _count = _count + 1

def get():
    return _count

def reset():
    global _count
    _count = 0
```

`main.py`:

```python
import counter

counter.increment()
counter.increment()
counter.increment()
print(counter.get())

counter.reset()
print(counter.get())
```

Output:

```text
3
0
```

**Kesalahan umum.**

- Membuat `_count = 0` di dalam `increment`, tanpa `global`. `_count`
  itu variabel lokal baru di setiap panggilan: nilainya naik dari `0`
  ke `1` lalu hilang saat panggilan selesai. `_count` milik module
  tetap `0`, jadi `main.py` mencetak `0` dua kali. Dengan
  `global _count` di atasnya, setiap panggilan mengembalikan counter
  ke `0` sebelum menambah 1, dan `main.py` mencetak `1`, lalu `0`.
- Tidak menulis `global _count` di `increment`. Panggilannya berhenti
  dengan `UnboundLocalError`, karena `_count = _count + 1` membuat
  `_count` menjadi variabel lokal yang belum punya nilai.
- Tidak menulis `global _count` di `reset`. Tidak ada error, tetapi
  `_count = 0` membuat variabel lokal yang langsung hilang. Counter
  milik module tetap dengan nilainya, dan baris terakhir mencetak `3`.

## Tantangan — String utilities

**Soal.** Sebuah module dengan `shout`, `echo` dan `reverse_words`,
plus blok tes.

**Cara berpikir.** Kerjakan fungsinya satu per satu.

- `shout`: `.upper()` (Bab 12) memberikan teks dalam huruf kapital;
  tambahkan `"!"` dengan `+`.
- `echo`: spasi berada *di antara* salinan, bukan setelah salinan
  terakhir. Itu tugas `join` (Bab 22a). Buat list berisi `n` salinan
  `s` di dalam loop, lalu `join` dengan `" "`.
- `reverse_words`: `.split()` (Bab 14) memotong teks menjadi list
  kata, slice `[::-1]` membalik list-nya, dan `join` merekatkannya
  kembali.

Blok tes ditaruh di bawah `if __name__ == "__main__":`, supaya berjalan
ketika kamu menjalankan `string_utils.py` sendiri, tetapi tidak ketika
`main.py` meng-import-nya.

**Solusi.** `string_utils.py`:

```python
def shout(s):
    return s.upper() + "!"

def echo(s, n):
    copies = []
    for _ in range(n):
        copies.append(s)
    return " ".join(copies)

def reverse_words(s):
    words = s.split()
    return " ".join(words[::-1])

if __name__ == "__main__":
    print(shout("test"))
    print(echo("ok", 3))
    print(reverse_words("a b c"))
```

`main.py`:

```python
import string_utils as su

print(su.shout("hello"))
print(su.echo("hi", 4))
print(su.reverse_words("one two three four"))
```

Menjalankan `main.py` mencetak tiga hasilnya.

Output:

```text
HELLO!
hi hi hi hi
four three two one
```

Menjalankan `string_utils.py` sendiri menjalankan blok tesnya.

Output:

```text
TEST!
ok ok ok
c b a
```

**Kesalahan umum.**

- Membuat `echo` dengan menambahkan `s + " "` di dalam loop. Hasilnya
  diakhiri satu spasi berlebih, `"hi hi hi hi "`, yang sulit terlihat
  tetapi bukan teks yang sama.
- Menulis `s.split(" ")`, bukan `s.split()`. Kalau ada dua spasi di
  antara kata, `split(" ")` memberikan string kosong di dalam list, dan
  hasilnya mendapat spasi berlebih. `split()` tanpa argumen memotong di
  setiap deretan spasi.
- Menaruh baris tes di bagian bawah tanpa `if`. Baris-baris itu lalu
  ikut tercetak ketika `main.py` berjalan, di atas tiga baris
  miliknya sendiri.

## Selesai?

Bagian 5 selesai begitu keempat program pekerjaan rumah berjalan.
Mini-proyek Bagian 5, [Petualangan Teks](project-04-text-adventure.html),
memakai fungsi, list, dictionary dan module bersama-sama dalam sebuah
dunia game kecil.
