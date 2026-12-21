# 13. Angka dan matematika

Game berjalan dengan angka: hit point, skor, posisi, dadu. Bab ini
membahas dua tipe angka, aritmetika dan urutan Python mengerjakannya,
mengubah angka dengan `+=` dan `-=`, pembulatan, module `math` dan
`random`, serta mengubah teks menjadi angka.

## Integer dan float

Python punya dua tipe angka yang umum:

- **int**: bilangan bulat tanpa bagian desimal: `0`, `7`, `-42`.
  Pakai untuk hal yang dihitung: nyawa, koin, level.
- **float**: bilangan dengan titik desimal: `3.14`, `0.5`, `-1.0`.
  Pakai untuk hal yang diukur: kecepatan, waktu, jarak.

`7` adalah int dan `7.0` adalah float. Saat int dan float bertemu
dalam perhitungan, hasilnya float:

```python
print(type(7))
print(type(7.0))
print(7 + 0.5)
```

Output:

```text
<class 'int'>
<class 'float'>
7.5
```

## Aritmetika

| Operator | Nama | Contoh | Hasil |
|----------|------|--------|-------|
| `+` | penjumlahan | `3 + 2` | `5` |
| `-` | pengurangan | `7 - 4` | `3` |
| `*` | perkalian | `6 * 7` | `42` |
| `/` | pembagian | `7 / 2` | `3.5` |
| `//` | floor division (pembagian dibulatkan ke bawah) | `7 // 2` | `3` |
| `%` | sisa bagi (modulo) | `7 % 3` | `1` |
| `**` | pangkat | `2 ** 8` | `256` |

Tiga di antaranya perlu dilihat lebih dekat.

**Pembagian `/`** selalu menghasilkan float, bahkan kalau hasilnya
bulat: `6 / 3` adalah `2.0`, bukan `2`.

**Floor division `//`** membagi lalu membulatkan *ke bawah* menjadi
bilangan bulat. `7 // 2` adalah `3`. "Ke bawah" berarti ke arah angka
yang lebih kecil, jadi `-7 // 2` adalah `-4`, bukan `-3`. Kalau ada
float di dalamnya, hasilnya juga float: `7.0 // 2` adalah `3.0`.

**Sisa bagi `%`** adalah yang tersisa setelah floor division.
`7 % 3` adalah `1` karena 3 masuk ke 7 dua kali, dengan sisa 1. Ini
cara biasa untuk menguji apakah sebuah angka genap: `n % 2` bernilai
`0` untuk angka genap dan `1` untuk angka ganjil.

::: try-this
Buka `exercises/13/01-arithmetic.py`. Tulis dulu apa yang kamu kira
dicetak setiap baris, lalu jalankan dan bandingkan.
:::

## Urutan operasi

Kalau satu baris punya beberapa operator, Python tidak sekadar bekerja
dari kiri ke kanan. Python mengikuti urutan yang sama dengan pelajaran
matematika:

1. Tanda kurung `( )` dulu.
2. Lalu `**`.
3. Lalu `*`, `/`, `//` dan `%`.
4. Lalu `+` dan `-`.

Operator di tingkat yang sama dikerjakan dari kiri ke kanan.

```python
print(2 + 3 * 4)
print((2 + 3) * 4)
print(10 - 4 - 3)
print(2 * 3 ** 2)
```

Output:

```text
14
20
3
18
```

`2 + 3 * 4` mengalikan dulu (12), lalu menjumlahkan (14). Tanda kurung
di `(2 + 3) * 4` membuat penjumlahan dikerjakan lebih dulu.
`10 - 4 - 3` berjalan dari kiri ke kanan: 6, lalu 3. Di `2 * 3 ** 2`
pangkat dikerjakan dulu: 9, lalu 18.

Kalau ragu, tambahkan tanda kurung. `base + (bonus * 2)` memberi hasil
yang sama dengan `base + bonus * 2` dan lebih mudah dibaca.

::: try-this
Buka `exercises/13/05-order-of-operations.py`. Sebelum menjalankannya,
hitung dua baris terakhir di kertas. Lalu tambahkan tanda kurung ke
`2 + 3 * 4` supaya mencetak `20`.
:::

## Mengubah angka dengan `+=` dan `-=`

Bab 11 menambah nilai variabel dengan `coins = coins + 5`. Pola itu
begitu sering dipakai sehingga Python punya bentuk singkatnya:

| Bentuk singkat | Artinya |
|----------------|---------|
| `hp += 10` | `hp = hp + 10` |
| `hp -= 25` | `hp = hp - 25` |
| `hp *= 2` | `hp = hp * 2` |

```python
hp = 100
hp -= 25
print(hp)
hp += 10
print(hp)
```

Output:

```text
75
85
```

## Membulatkan dengan `round()`

`round(x)` membulatkan ke bilangan bulat terdekat. `round(x, 2)`
menyisakan dua desimal:

```python
print(round(3.7))
print(round(3.14159, 2))
print(round(2.5))
print(round(3.5))
```

Output:

```text
4
3.14
2
4
```

Angka yang tepat di tengah, seperti `2.5`, dibulatkan ke bilangan
bulat *genap* terdekat, jadi `round(2.5)` adalah `2` dan `round(3.5)`
adalah `4`.

::: note
Float disimpan dalam bentuk biner, dan banyak desimal, seperti `0.1`,
tidak bisa disimpan dengan tepat. `print(0.1 + 0.2)` mencetak
`0.30000000000000004`. Ini normal di semua bahasa pemrograman. Saat
menampilkan float ke pemain, pakai `round()` atau format spec seperti
`{x:.2f}` (Bab 12).
:::

::: try-this
Buka `exercises/13/06-update-and-round.py` lalu jalankan. Tambahkan
satu baris yang mengurangi 1.5 dari `speed` bernilai `4.0` dengan
`-=` dan mencetak hasilnya.
:::

## Module `math`

**Module** adalah file berisi fungsi tambahan yang ikut terpasang
bersama Python. Module `math` berisi alat bantu matematika. Program
memuatnya dengan `import math` di bagian atas file, lalu menulis
`math.` sebelum setiap nama:

| Nama | Fungsinya |
|------|-----------|
| `math.floor(x)` | Membulatkan ke bawah: bilangan bulat yang sama dengan atau di bawah `x`. `math.floor(3.7)` adalah `3`, `math.floor(-3.7)` adalah `-4`. |
| `math.ceil(x)` | Membulatkan ke atas: bilangan bulat yang sama dengan atau di atas `x`. `math.ceil(3.2)` adalah `4`. |
| `math.sqrt(x)` | Akar kuadrat. `math.sqrt(16)` adalah `4.0`. |
| `math.pi` | Bilangan pi, `3.14159...` (sebuah nilai, bukan fungsi). |

Tiga fungsi terkait sudah ada di Python dan tidak perlu import:

| Nama | Fungsinya |
|------|-----------|
| `abs(x)` | Nilai tanpa tanda minus. `abs(-5)` adalah `5`. |
| `min(a, b)` | Yang lebih kecil dari keduanya. `min(7, 3)` adalah `3`. |
| `max(a, b)` | Yang lebih besar dari keduanya. `max(7, 3)` adalah `7`. |

```python
import math

print(math.floor(3.7))
print(math.ceil(3.2))
print(math.sqrt(16))
print(math.pi)
print(min(7, 3))
```

Output:

```text
3
4
4.0
3.141592653589793
3
```

Mengetik `floor(3.7)` tanpa `math.` menghasilkan `NameError`: nama itu
ada di dalam module.

::: try-this
Buka `exercises/13/02-math-library.py`. Tambahkan satu baris yang
mencetak `math.ceil(-3.2)`. Tebak dulu: apakah "ke atas" dari -3.2
itu -3 atau -4?
:::

## Angka acak

Module `random` membuat angka acak. Muat dengan `import random`:

- `random.randint(a, b)` memberi bilangan bulat dari `a` sampai `b`,
  kedua ujungnya termasuk. `random.randint(1, 6)` adalah dadu enam
  sisi.
- `random.random()` memberi float dari `0.0` sampai, tapi tidak
  termasuk, `1.0`.

```python
import random

print(random.randint(1, 6))
print(random.random())
```

Output-nya berbeda setiap kali dijalankan, misalnya:

```text
4
0.779339964705454
```

::: try-this
Buka `exercises/13/03-random.py` dan jalankan tiga kali. Lalu ubah
supaya melempar dadu dua puluh sisi.
:::

## Mengubah teks menjadi angka

Teks yang terlihat seperti angka tetap saja string. `int()` mengubahnya
menjadi bilangan bulat dan `float()` menjadi bilangan desimal. `int()`
juga mengubah float menjadi int dengan membuang desimalnya:

```python
text = "42"
n = int(text)
print(n + 1)
print(float("3.14") * 2)
print(int(3.7))
print(int(float("3.5")))
```

Output:

```text
43
6.28
3
3
```

`int(3.7)` adalah `3`: `int()` memotong desimalnya, tidak membulatkan.
Pakai `round()` untuk membulatkan.

Kalau teksnya bukan bilangan bulat, `int()` menghentikan program
dengan `ValueError`, bahkan untuk `"3.5"`:

```python
print(int("3.5"))
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/13/04-text-to-number.py", line 16, in <module>
    print(int("3.5"))
          ~~~^^^^^^^
ValueError: invalid literal for int() with base 10: '3.5'
```

"Invalid literal for int()" berarti "teks ini bukan bilangan bulat".
Untuk `"3.5"` pakai `float()`, atau `int(float("3.5"))` untuk
mendapat `3`.

::: try-this
Jalankan `exercises/13/04-text-to-number.py`. Baris terakhirnya sengaja
dibuat crash. Ubah `"3.5"` menjadi `"35"` dan jalankan lagi.
:::

Bab 15 membutuhkan pengubahan ini: apa pun yang diketik pengguna
datang sebagai string, termasuk digit.

## Pekerjaan Rumah

Starter pekerjaan rumah ada di `exercises/13/homework/`.

::: homework
### Soal 1 — Luas persegi panjang

Buka `exercises/13/homework/01-rectangle-area.py`. Dua variabel berisi
`width` (lebar) dan `height` (tinggi) sebuah persegi panjang. Hitung
luasnya dan cetak dengan label, misalnya `Area: 24`.

### Soal 2 — Floor dan ceil

Buka `exercises/13/homework/02-floor-and-ceil.py`. Sebuah variabel
berisi float `3.7`. Cetak nilainya apa adanya, setelah `math.floor`,
dan setelah `math.ceil`. Tambahkan satu baris komentar yang menjelaskan
beda floor dan ceil.

### Soal 3 — Lempar dua dadu

Buka `exercises/13/homework/03-roll-two-dice.py`. Lempar dua dadu enam
sisi dan cetak hasilnya seperti ini:

```text
Die 1: 4
Die 2: 6
Total: 10
```

Pakai `random.randint` untuk lemparannya. Lempar setiap dadu terpisah
supaya kedua nilainya tidak saling bergantung.

### Tantangan — Hipotenusa

Buka `exercises/13/homework/04-hypotenuse.py`. Dua variabel berisi dua
sisi pendek sebuah segitiga siku-siku (`a` dan `b`). Hitung dan cetak
sisi panjang `c` (hipotenusa) dengan teorema Pythagoras:

```text
c = akar kuadrat dari (a kuadrat + b kuadrat)
```

Cetak ketiga nilai dengan label. Tampilkan `c` dengan dua desimal
memakai f-string dan format spec `:.2f` dari Bab 12.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](13-numbers-and-math-solutions.html).
