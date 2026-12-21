# 21a. Tuple dan scope — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/21/homework/solutions/`.

## Soal 1 — Swap

**Soal.** `swap(a, b)` mengembalikan dua nilai dengan urutan terbalik;
pemanggilnya meng-unpack keduanya kembali ke nama yang sama.

**Cara berpikir.** Isinya satu baris: kembalikan `b` dulu, lalu `a`.
Fungsi ini mengembalikan tuple berisi dua nilai, jadi pemanggilannya
ditulis di sisi kanan assignment dua nama: `x, y = swap(x, y)`.

**Solusi.**

```python
def swap(a, b):
    return b, a

x = 1
y = 2

print(f"Before: x={x} y={y}")
x, y = swap(x, y)
print(f"After:  x={x} y={y}")
```

Output:

```text
Before: x=1 y=2
After:  x=2 y=1
```

Hasilnya sama dengan `x, y = y, x`. Fungsi ini tidak menambah
kemampuan baru, tetapi memberi nama pada langkah itu.

**Kesalahan umum.**

- Memanggil `swap(x, y)` tanpa meng-assign hasilnya. Fungsi
  mengembalikan pasangan yang sudah ditukar, tetapi tidak ada yang
  menyimpannya, jadi `x` dan `y` tetap bernilai lama.
- Menulis `x = swap(x, y)`. Maka `x` berisi seluruh tuple `(2, 1)` dan
  `y` tidak berubah.

## Soal 2 — Terkecil dan terbesar

**Soal.** Kembalikan yang terkecil dan yang terbesar dari tiga
bilangan, dengan memakai `if`.

**Cara berpikir.** Cari masing-masing seperti di atas kertas. Untuk
yang terkecil: mulai dengan menganggap bilangan pertama yang terkecil,
lalu lihat setiap bilangan lain dan simpan jika lebih kecil. Yang
terbesar dicari dengan cara yang sama memakai `>`. Kembalikan
keduanya, dipisahkan koma.

**Solusi.**

```python
def smallest_and_largest(a, b, c):
    smallest = a
    if b < smallest:
        smallest = b
    if c < smallest:
        smallest = c

    largest = a
    if b > largest:
        largest = b
    if c > largest:
        largest = c

    return smallest, largest

low, high = smallest_and_largest(7, 2, 9)
print(f"Smallest: {low}")
print(f"Largest: {high}")

low, high = smallest_and_largest(5, 5, 1)
print(f"Smallest: {low}")
print(f"Largest: {high}")
```

Output:

```text
Smallest: 2
Largest: 9
Smallest: 1
Largest: 5
```

**Kesalahan umum.**

- Memakai `elif` untuk pengecekan kedua: `if b < smallest: ... elif c <
  smallest: ...`. Jika `b` lebih kecil dari `a`, `c` tidak pernah
  dicek, jadi `smallest_and_largest(7, 2, 1)` akan menghasilkan `2`,
  bukan `1`.
- Menaruh `return smallest` di tengah. `return` mengakhiri fungsi,
  jadi yang terbesar tidak pernah dihitung. Kembalikan keduanya di
  akhir, dalam satu baris.

## Tantangan — Pencatat skor

**Soal.** `add_points(n)` dan `reset()` mengubah skor global dan list
riwayat global.

**Cara berpikir.** Periksa setiap fungsi dan tanyakan apa yang
dilakukannya pada setiap variabel global. `add_points` meng-assign
`score` (`score = score + n`), jadi butuh `global score`. Fungsi itu
hanya memanggil `.append` pada `history`, yang mengubah list-nya tetapi
tidak meng-assign namanya, jadi `history` tidak butuh baris `global`.
`reset` meng-assign `score`, jadi juga butuh `global score`.

**Solusi.**

```python
score = 0
history = []

def add_points(n):
    global score
    score = score + n
    history.append(f"+{n}")

def reset():
    global score
    score = 0

add_points(10)
add_points(5)
print(score)
print(history)

reset()
print(score)
```

Output:

```text
15
['+10', '+5']
0
```

**Kesalahan umum.**

- Tidak menulis `global score` di `add_points`. Pemanggilannya berhenti
  dengan `UnboundLocalError`, seperti di
  `exercises/21/06-unbound-local.py`.
- Tidak menulis `global score` di `reset`. Kali ini tidak ada error:
  `score = 0` membuat variabel lokal `score`, yang hilang saat `reset`
  kembali. Variabel global tetap bernilai lama, dan baris terakhir
  mencetak `15`.
- Menambahkan `global history` di `add_points`. Ini tidak merusak
  apa-apa, tetapi tidak diperlukan, dan menyamarkan variabel global
  mana yang benar-benar di-assign oleh fungsi itu.

## Selesai?

Lanjutkan ke [Bab 22 — List](22-lists.html).
