# 17. Logika boolean secara mendalam — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/17/homework/solutions/`.

## Soal 1 — Warna default

**Soal.** Pakai `"blue"` ketika `fav` bernilai `None`.

**Cara berpikir.** `fav or "blue"` mengembalikan `fav` jika truthy, kalau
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

**Cara berpikir.** `bool()` mengubah nilai apa pun menjadi `True` atau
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

## Soal 3 — Huruf pertama terjaga

**Soal.** Cetak `Capital first letter` hanya ketika `name` tidak kosong dan
diawali huruf besar.

**Cara berpikir.** Letakkan tes yang aman lebih dulu. `and` berhenti pada
sisi falsy pertama, jadi ketika `name != ""` bernilai False, `name[0]` tidak
pernah dilihat dan tidak ada `IndexError`. Hanya nama yang tidak kosong yang
sampai ke `name[0].isupper()`.

**Solusi.**

```python
name = ""

if name != "" and name[0].isupper():
    print("Capital first letter")
else:
    print("No capital first letter")
```

Output:

```text
No capital first letter
```

Dengan `name = "keiko"`, program mencetak `No capital first letter`, dan
dengan `name = "Keiko"` program mencetak `Capital first letter`.

**Kesalahan umum.**

- Menulis tesnya terbalik: `if name[0].isupper() and name != "":`. Indeksnya
  sekarang berjalan lebih dulu, dan dengan `name` bernilai `""` program
  berhenti dengan `IndexError: string index out of range`.
- Menulis `name.isupper()` alih-alih `name[0].isupper()`. Itu menanyakan
  apakah *semua* hurufnya besar, jadi `"Keiko"` menghasilkan `False`.

## Tantangan — Nilai pertama yang ada

**Soal.** Cetak yang pertama bernilai truthy dari `a`, `b`, `c`, atau `none`.

**Cara berpikir.** `or` berjalan dari kiri ke kanan dan mengembalikan sisi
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
