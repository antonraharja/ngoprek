# 21. Fungsi — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/21/homework/solutions/`.

## Soal 1 — Greet

**Soal.** Fungsi `greet(name)` yang mencetak salam, dipanggil tiga
kali.

**Cara berpikir.** Satu parameter, satu baris `print` di dalam isi
fungsi. Setiap pemanggilan memberikan string yang berbeda sebagai
argumen.

**Solusi.**

```python
def greet(name):
    print(f"Hello, {name}!")

greet("Keiko")
greet("Budi")
greet("World")
```

Output:

```text
Hello, Keiko!
Hello, Budi!
Hello, World!
```

**Kesalahan umum.**

- Lupa titik dua di akhir `def greet(name):`. Python berhenti dengan
  `SyntaxError` sebelum menjalankan apa pun.
- Memanggil `greet("Keiko")` di atas `def`. Python belum membaca
  definisinya dan berhenti dengan `NameError`.
- Menulis `greet()` tanpa argumen. Fungsi ini butuh satu argumen, dan
  pemanggilan itu berhenti dengan `TypeError: greet() missing 1
  required positional argument: 'name'`.

## Soal 2 — is_even

**Soal.** Kembalikan `True` atau `False` sesuai apakah `n` genap.
Tidak ada pencetakan di dalam fungsi.

**Cara berpikir.** Sebuah bilangan genap jika sisa pembagiannya dengan
2 adalah 0: `n % 2 == 0`. Perbandingan itu sudah bernilai `True` atau
`False`, jadi fungsi bisa langsung mengembalikannya. Yang mencetak
adalah pemanggilnya.

**Solusi.**

```python
def is_even(n):
    return n % 2 == 0

print(is_even(4))
print(is_even(7))
print(is_even(0))
print(is_even(-2))
```

Output:

```text
True
False
True
True
```

**Kesalahan umum.**

- Mencetak di dalam fungsi alih-alih mengembalikan. Setiap pemanggilan
  lalu mencetak jawabannya, kemudian `None`, karena fungsi tidak
  mengembalikan apa-apa.
- Menulis empat baris padahal satu baris cukup:

  ```python
  def is_even(n):
      if n % 2 == 0:
          return True
      else:
          return False
  ```

  Ini berjalan, tetapi `n % 2 == 0` sudah merupakan `True` atau
  `False` yang kamu inginkan.

## Soal 3 — Clamp

**Soal.** `clamp(x, lo, hi)` mengembalikan `x` yang dijaga tetap di
dalam rentang dari `lo` sampai `hi`.

**Cara berpikir.** Dua guard di bagian atas menangani kasus di luar
rentang. Jika tidak ada yang kembali, berarti `x` ada di dalam rentang
dan dikembalikan apa adanya.

**Solusi.**

```python
def clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

print(clamp(5, 0, 10))
print(clamp(-3, 0, 10))
print(clamp(99, 0, 10))
```

Output:

```text
5
0
10
```

Kedua blok `if` tidak butuh `elif` atau `else`: masing-masing
melakukan `return`, jadi begitu salah satunya cocok, sisa isi fungsi
tidak dijalankan.

**Kesalahan umum.**

- Mengira `clamp(99, 0, 10)` menghasilkan `99`. Tugas `clamp` adalah
  menjaga hasil tetap di dalam rentang, jadi hasilnya `10`.
- Menukar urutan argumen: `clamp(0, 10, 99)` berarti `x` bernilai `0`,
  `lo` bernilai `10` dan `hi` bernilai `99`, dan hasilnya `10`. Urutan
  parameter adalah urutan argumen.

## Tantangan — Heal

**Soal.** `heal(hp, amount)` mengembalikan HP baru, tidak pernah di
atas 100, dengan memakai `clamp`. `report(name, hp)` mencetak HP-nya.

**Cara berpikir.** Penyembuhan berarti penambahan: HP baru adalah
`hp + amount`. Menjaganya tetap di antara 0 dan 100 persis tugas
`clamp`, jadi `heal` cukup satu baris yang memanggil `clamp`. `report`
hanya mencetak, jadi tidak mengembalikan apa-apa. Pemanggilan seperti
`report("Keiko", heal(40, 30))` menjalankan `heal` lebih dulu, lalu
memberikan hasilnya ke `report`.

**Solusi.**

```python
def clamp(x, lo, hi):
    if x < lo:
        return lo
    if x > hi:
        return hi
    return x

def heal(hp, amount):
    return clamp(hp + amount, 0, 100)

def report(name, hp):
    print(f"{name} has {hp} HP")

report("Keiko", heal(hp=40, amount=30))
report("Budi", heal(90, 25))
report("Sari", 0)
```

Output:

```text
Keiko has 70 HP
Budi has 100 HP
Sari has 0 HP
```

**Kesalahan umum.**

- Mencetak di dalam `heal` alih-alih mengembalikan. `report` lalu
  menerima `None` dan mencetak `Keiko has None HP`.
- Menulis ulang pengecekan batas di dalam `heal` alih-alih memanggil
  `clamp`. Ini berjalan, tetapi pengecekan yang sama sekarang ada di
  dua tempat, dan perbaikan di satu tempat mudah terlupa di tempat
  lain.
- Salah menulis nama keyword: `heal(health=40, amount=30)` berhenti
  dengan `TypeError: heal() got an unexpected keyword argument
  'health'`. Keyword-nya harus sama dengan nama parameter.

## Selesai?

Lanjutkan ke [Bab 21a — Tuple dan scope](21a-tuples-and-scope.html).
