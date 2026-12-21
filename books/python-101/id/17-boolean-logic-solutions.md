# 17. Boolean logic secara mendalam — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/17/homework/solutions/`.

## Soal 1 — Warna default

**Soal.** Pakai `"blue"` ketika `fav` bernilai `None`.

**Cara memikirkannya.** `fav or "blue"` mengembalikan `fav` jika truthy, kalau
tidak `"blue"`. `None` itu falsy, jadi hasilnya `"blue"`.

**Solusi.**

```python
fav = None
color = fav or "blue"
print("Your color is " + color)
```

Output:

```text
Your color is blue
```

Dengan `fav = "red"`, program mencetak `Your color is red`.

**Kesalahan umum.**

- Menulis `color = "blue" or fav`. `"blue"` itu truthy, jadi `or` berhenti di
  situ dan hasilnya selalu `"blue"`. Nilai yang ingin disimpan ada di kiri,
  nilai default di kanan.
- Menulis blok lengkap `if fav is None:` / `else:`. Hasilnya benar, tetapi
  `fav or "blue"` melakukan hal yang sama dalam satu baris.

## Soal 2 — Tabel truthy

**Soal.** Tunjukkan apakah setiap nilai truthy dengan `bool(value)`.

**Cara memikirkannya.** `bool()` mengubah nilai apa pun menjadi `True` atau
`False` menurut aturan truthy dan falsy Python. `print` dengan koma
menempatkan nilai dan hasilnya dalam satu baris.

**Solusi.**

```python
print(0, bool(0))
print("", bool(""))
print(None, bool(None))
print(False, bool(False))
print("hi", bool("hi"))
print(1, bool(1))
```

Output:

```text
0 False
 False
None False
False False
hi True
1 True
```

Baris kedua diawali spasi: string kosong tercetak sebagai tidak ada apa-apa,
lalu muncul spasi yang diletakkan `print` di antara nilai.

**Kesalahan umum.**

- Menulis `print("0", bool("0"))`. `"0"` adalah string berisi satu karakter,
  yang truthy. Soalnya menanyakan angka `0`.

## Soal 3 — Pembagian terjaga

**Soal.** Cetak rata-rata hanya ketika `count` di atas nol dan rata-ratanya di
atas `20`.

**Cara memikirkannya.** Letakkan tes yang aman lebih dulu. `and` berhenti pada
sisi falsy pertama, jadi ketika `count > 0` bernilai False, pembagiannya tidak
pernah dihitung.

**Solusi.**

```python
total = 90
count = 0

if count > 0 and total / count > 20:
    print("Average: " + str(total / count))
else:
    print("no data")
```

Output:

```text
no data
```

Dengan `count = 3`, program mencetak `Average: 30.0`.

**Kesalahan umum.**

- Menulis tesnya terbalik: `if total / count > 20 and count > 0:`. Pembagian
  sekarang berjalan lebih dulu, dan dengan `count` bernilai `0` program
  berhenti dengan `ZeroDivisionError: division by zero`.

## Tantangan — Nilai pertama yang ada

**Soal.** Cetak yang pertama bernilai truthy dari `a`, `b`, `c`, atau `none`.

**Cara memikirkannya.** `or` berjalan dari kiri ke kanan dan mengembalikan sisi
truthy pertama yang ditemukannya. Kalau tidak ada yang truthy, ia mengembalikan
sisi terakhir, jadi letakkan `"none"` di ujung.

**Solusi.**

```python
a = None
b = ""
c = "third"

print(a or b or c or "none")
```

Output:

```text
third
```

`a` bernilai `None` dan `b` bernilai `""`, keduanya falsy, jadi rantainya
berhenti di `c`.

**Kesalahan umum.**

- Hanya menguji `None`, seperti `a if a is not None else b`. Itu akan memilih
  `b`, string kosong, dan mencetak baris kosong. `or` melewati setiap nilai
  falsy, baik `None` maupun `""`.
- Tangga `if`/`elif` yang panjang. Hasilnya benar, tetapi rantai `or`
  melakukannya dalam satu baris.

## Selesai?

Sekarang kamu tahu `None` dan `is None`, short-circuit, pola `x or default`,
dan conditional expression. Berikutnya **Loop**, cara membuat program
mengulang pekerjaan.
