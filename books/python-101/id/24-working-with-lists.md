# 24. Bekerja dengan list

Bab 22 membahas cara membuat list dan mengubahnya satu item demi satu
item. Bab ini membahas pekerjaan yang berlaku untuk seluruh list:
mengurutkannya, membuat list baru dari list lama, menyimpan hanya
sebagian item, dan menghapus item dengan aman selagi loop berjalan di
list itu. Game membutuhkan semuanya: tabel skor tertinggi yang
terurut, list musuh yang masih hidup, koin yang belum diambil.

## Mengurutkan: `.sort()` dan `sorted()`

Ada dua cara mengurutkan. `sorted(lst)` memberikan list **baru** yang
sudah terurut dan membiarkan list aslinya. `lst.sort()` mengurutkan
list itu sendiri dan tidak memberikan apa-apa:

```python
numbers = [30, 12, 7, 24]

ordered = sorted(numbers)
print(ordered)
print(numbers)

numbers.sort()
print(numbers)
```

Output:

```text
[7, 12, 24, 30]
[30, 12, 7, 24]
[7, 12, 24, 30]
```

Pakai `sorted` kalau kamu masih butuh urutan aslinya, dan `.sort()`
kalau tidak. Jangan menulis `numbers = numbers.sort()`: `.sort()`
mengembalikan `None`, jadi list-nya akan hilang.

Teks diurutkan menurut abjad, dengan satu kejutan. Setiap huruf
kapital datang sebelum setiap huruf kecil, jadi `"Cherry"` berada
sebelum `"apple"`:

```python
names = ["banana", "Cherry", "apple"]
print(sorted(names))
```

Output:

```text
['Cherry', 'apple', 'banana']
```

Pada sebuah dictionary, `sorted` memberikan key-nya secara terurut:
`sorted({"hp": 1, "attack": 2})` memberikan `['attack', 'hp']`.

### `reverse=` dan `key=`

`sorted` dan `.sort()` sama-sama menerima dua keyword argument
(Bab 21).

`reverse=True` mengurutkan dari besar ke kecil:

```python
numbers = [7, 12, 24, 30]
numbers.sort(reverse=True)
print(numbers)
```

Output:

```text
[30, 24, 12, 7]
```

`key=` menyatakan *berdasarkan apa* item diurutkan. Kamu memberinya
sebuah fungsi. Python memanggil fungsi itu sekali untuk setiap item,
lalu mengurutkan item menurut hasilnya. Dengan `key=len`, kata-kata
diurutkan menurut panjangnya:

```python
words = ["banana", "fig", "apple", "kiwi"]
print(sorted(words, key=len))
```

Output:

```text
['fig', 'kiwi', 'apple', 'banana']
```

Tulis `len` tanpa tanda kurung. `len` adalah fungsinya sendiri, yang
nanti dipanggil oleh `sorted` untukmu; `len()` adalah panggilan yang
langsung dijalankan saat itu juga, tanpa ada yang diukur, dan berhenti
dengan `TypeError`.

Untuk mengurutkan teks tanpa kejutan huruf kapital, urutkan menurut
bentuk huruf kecil dari setiap item. `str.lower` adalah method
`.lower()` dari Bab 12, disebut sebagai fungsi:

```python
names = ["banana", "Cherry", "apple"]
print(sorted(names, key=str.lower))
```

Output:

```text
['apple', 'banana', 'Cherry']
```

Item-nya tetap dengan ejaannya sendiri; hanya urutannya yang berubah.

::: try-this
Buka `exercises/24/01-sort.py` dan jalankan. Ubah baris
`print(sorted(words, key=len))` supaya mengurutkan `words` menurut
panjangnya, yang terpanjang lebih dulu, dengan menambahkan
`reverse=True`. Baris output yang baru adalah
`['banana', 'apple', 'kiwi', 'fig']`.
:::

## Membuat list baru: comprehension

Sering kamu butuh list baru yang dibuat dari setiap item list lain:
setiap skor dikali dua, setiap angka diubah menjadi teks. Cara dengan
loop:

```python
nums = [1, 2, 3, 4, 5]
doubled = []
for x in nums:
    doubled.append(x * 2)
print(doubled)
```

**List comprehension** menulis hal yang sama dalam satu baris:

```python
doubled = [x * 2 for x in nums]
print(doubled)
```

Kedua versi mencetak list yang sama.

Output:

```text
[2, 4, 6, 8, 10]
```

Baca dari tengah: "untuk setiap `x` di `nums`, masukkan `x * 2` ke
list baru". Kurung siku menyatakan bahwa hasilnya sebuah list. Versi
loop sama benarnya; pakai yang menurutmu lebih mudah dibaca.

Comprehension adalah cara singkat untuk mengubah angka menjadi string
sebelum `join` (Bab 22a), yang hanya menerima string:

```python
scores = [7, 12, 24, 30]
texts = [str(n) for n in scores]
print(texts)
print(" ".join(texts))
```

Output:

```text
['7', '12', '24', '30']
7 12 24 30
```

## Menyimpan hanya sebagian item: filter

Tambahkan `if` dan sebuah kondisi di akhir comprehension, dan hanya
item yang lolos pengecekan yang masuk ke list baru:

```python
nums = [1, 2, 3, 4, 5]
evens = [x for x in nums if x % 2 == 0]
print(evens)
```

Output:

```text
[2, 4]
```

Versi loop-nya menaruh `if` di dalam loop:

```python
evens = []
for x in nums:
    if x % 2 == 0:
        evens.append(x)
```

::: try-this
Buka `exercises/24/02-comprehension.py` dan jalankan. Tambahkan
comprehension yang memberikan kuadrat setiap angka di `nums`, dan satu
lagi yang hanya menyimpan skor di atas 10.
:::

## Menghapus item selagi loop berjalan

Sebuah game menyimpan list musuh dan menghapus musuh yang HP-nya 0.
Ide pertama adalah menghapusnya di dalam loop:

```python
hp = [30, 0, 0, 15]
for value in hp:
    if value == 0:
        hp.remove(value)
print(hp)
```

Output:

```text
[30, 0, 15]
```

Masih ada satu `0`. Loop berjalan di list menurut posisi. Ketika loop
menghapus `0` di posisi 1, `0` yang kedua bergeser ke posisi 1, dan
loop lanjut ke posisi 2, yang sekarang berisi `15`. `0` yang kedua
tidak pernah diperiksa. Python tidak memberi error; hasilnya hanya
salah.

Cara yang aman adalah membiarkan list lama dan membuat list baru berisi
item yang **disimpan**:

```python
hp = [30, 0, 0, 15]
alive = []
for value in hp:
    if value > 0:
        alive.append(value)
hp = alive
print(hp)
```

Output:

```text
[30, 15]
```

Dengan comprehension cukup satu baris:

```python
hp = [value for value in hp if value > 0]
```

Hal yang sama berlaku untuk loop pada dictionary: buat dictionary baru
atau list berisi key yang mau dihapus, lalu ubah dictionary-nya setelah
loop selesai.

::: try-this
Buka `exercises/24/03-remove-dead.py` dan jalankan. Ubah list pertama
menjadi `[0, 0, 0, 0]`, lalu tebak apa yang tersisa dengan cara yang
salah sebelum kamu menjalankannya lagi.
:::

## Menggabungkan dua list: `.extend()`

`a.extend(b)` menambahkan setiap item `b` ke akhir `a`. Bandingkan
dengan `.append`, yang menambahkan argumennya sebagai satu item,
bahkan ketika argumen itu sebuah list:

```python
bag = ["torch", "rope"]
chest = ["coin", "map"]

bag.extend(chest)
print(bag)

other_bag = ["torch", "rope"]
other_bag.append(chest)
print(other_bag)
```

Output:

```text
['torch', 'rope', 'coin', 'map']
['torch', 'rope', ['coin', 'map']]
```

`other_bag` sekarang punya tiga item, dan item ketiga adalah satu list
utuh. `a + b` memberikan list baru berisi item keduanya dan tidak
mengubah keduanya.

## Menyalin: `.copy()`

Seperti yang ditunjukkan Bab 22a, `backup = bag` memberikan nama kedua
untuk list yang sama. `.copy()` memberikan list terpisah dengan item
yang sama:

```python
backup = bag.copy()
bag.remove("map")
print(bag)
print(backup)
```

Output:

```text
['torch', 'rope', 'coin']
['torch', 'rope', 'coin', 'map']
```

Salinannya adalah list baru, tetapi item di dalamnya adalah nilai yang
sama. List berisi dictionary yang disalin dengan `.copy()` tetap
berbagi setiap dictionary-nya: mengubah `backup[0]["score"]` juga
mengubah dictionary pertama di list aslinya.

::: try-this
Buka `exercises/24/04-extend-copy.py` dan jalankan. Ubah
`backup = bag.copy()` menjadi `backup = bag`, lalu jalankan lagi. Baris
output mana yang berubah, dan mengapa?
:::

## Pekerjaan Rumah

::: homework
### Soal 1 — Daftar belanja

Buka `exercises/24/homework/01-shopping-line.py`. Starter-nya berisi
list barang yang mau dibeli dan list barang yang sudah dibeli. Buat
list baru berisi barang yang belum dibeli, urutkan menurut abjad, lalu
cetak dalam satu baris dengan koma sebagai pemisah.

### Soal 2 — Dari besar ke kecil

Buka `exercises/24/homework/02-high-to-low.py`. Cetak angka-angkanya
terurut dari yang terbesar ke yang terkecil dalam satu baris, dipisah
spasi. Lalu cetak list aslinya di barisnya sendiri: list itu harus
masih dalam urutan awalnya.

### Soal 3 — Papan peringkat

Buka `exercises/24/homework/03-leaderboard.py`. Nama-nama pemain
diketik dengan huruf pertama campuran kapital dan kecil. Cetak
nama-nama itu menurut abjad sebagai daftar bernomor (`1. Ada`,
`2. ben`, ...), setiap nama dengan ejaannya sendiri dan huruf kapital
tidak diurutkan lebih dulu.

### Tantangan — Tiga teratas

Buka `exercises/24/homework/04-top-three.py`. List skornya berisi
beberapa angka negatif, yang merupakan kesalahan. Buat list baru tanpa
angka-angka itu, urutkan dari yang terbesar ke yang terkecil, lalu
cetak hanya tiga teratas dalam satu baris, dipisah spasi.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](24-working-with-lists-solutions.html).
