# 16. if / elif / else

Sejauh ini, setiap baris program dijalankan, dari atas ke bawah. Bab ini
menambahkan sebuah **kondisi**: sebuah pertanyaan yang dijawab `True` atau
`False`. Jawaban itu menentukan blok kode mana yang dijalankan.

## Membandingkan nilai

Kondisi dibangun dari operator perbandingan. Setiap operator membandingkan dua
nilai dan menghasilkan sebuah boolean, `True` atau `False`.

| Operator | Arti                                       |
|----------|--------------------------------------------|
| `==`     | sama dengan                                |
| `!=`     | tidak sama dengan                          |
| `<`      | kurang dari                                |
| `>`      | lebih dari                                 |
| `<=`     | kurang dari atau sama dengan               |
| `>=`     | lebih dari atau sama dengan                |

```python
print(7 == 7)
print(7 == 8)
print("a" == "A")
print(7 != 8)
print(3 < 5)
print(3 >= 3)
```

Output:

```text
True
False
False
True
True
True
```

`"a" == "A"` bernilai `False`: perbandingan string membedakan huruf besar dan
huruf kecil.

::: warn
Operator kesamaan adalah `==` (dua tanda sama dengan). Satu `=` adalah
**penugasan**: menyimpan sebuah nilai ke dalam variabel. Jadi `if x = 7:`
adalah kesalahan sintaksis; Python menolak menjalankannya.
:::

## Pernyataan `if`

`if` menjalankan sebuah blok kode hanya ketika kondisinya benar.

```python
age = 16
if age >= 13:
    print("Welcome.")
```

Baca dari kiri ke kanan: *jika umur minimal 13, cetak pesannya*. Barisnya
diakhiri titik dua, dan baris di bawahnya menjorok empat spasi. Bagian
berikutnya menjelaskan kenapa keduanya penting.

## Blok dan indentasi

Sebuah **blok** adalah sekelompok baris yang menjadi satu kesatuan, misalnya
baris-baris yang dijalankan oleh sebuah `if`. Python menandai blok dengan
indentasi, yaitu spasi di awal baris. Ada tiga aturan:

1. **Titik dua membuka sebuah blok.** Baris yang diakhiri `:` (di sini baris
   `if`) memiliki baris-baris menjorok di bawahnya.
2. **Setiap baris di dalam blok punya indentasi yang sama.** Standarnya empat
   spasi.
3. **Baris pertama yang kembali ke indentasi lama mengakhiri blok.** Baris itu
   dijalankan apa pun hasil kondisinya.

```python
age = 16
if age >= 13:
    print("Welcome.")
    print("Have fun.")
print("Goodbye.")
```

Output:

```text
Welcome.
Have fun.
Goodbye.
```

Dua baris yang menjorok adalah bloknya. `print("Goodbye.")` mulai lagi dari
tepi kiri, jadi bukan bagian dari `if`. Ubah `age = 16` menjadi `age = 9` dan
hanya `Goodbye.` yang tercetak.

Di VS Code, tekan **Enter** setelah baris yang diakhiri `:` dan baris
berikutnya langsung menjorok. **Tab** menambah empat spasi, **Shift + Tab**
menghapus empat spasi. Pilih beberapa baris terlebih dahulu, maka Tab atau
Shift + Tab menggeser semuanya sekaligus.

### IndentationError

Kalau indentasinya tidak mengikuti aturan, Python sama sekali tidak
menjalankan file-nya. `exercises/16/05-indentation-error.py` lupa
menjorokkan baris setelah `if`:

```python
age = 16
if age >= 13:
print("Welcome.")
```

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/16/05-indentation-error.py", line 9
    print("Welcome.")
    ^^^^^
IndentationError: expected an indented block after 'if' statement on line 8
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di antara
folder. Nomor barisnya ikut menghitung baris
komentar di awal file. Dua pesan lain yang mungkin muncul: `unexpected indent`
(sebuah baris menjorok padahal tidak ada blok yang dibuka) dan
`unindent does not match any outer indentation level` (sebuah baris mundur,
tapi tidak ke indentasi yang pernah dipakai). Cara memperbaikinya sama:
sejajarkan bloknya dengan empat spasi per tingkat.

::: try-this
Jalankan `exercises/16/05-indentation-error.py` dan baca error-nya. Lalu
perbaiki file-nya dan jalankan lagi.
:::

## `else` untuk kasus lainnya

`else` berjalan ketika kondisinya salah. Bersama `if`, tepat satu dari dua
blok yang berjalan:

```python
age = 16
if age >= 18:
    print("You can vote.")
else:
    print("Not old enough to vote yet.")
```

Output:

```text
Not old enough to vote yet.
```

## `elif` untuk rantai kondisi

Untuk lebih dari dua kasus, sambungkan dengan `elif` (singkatan dari "else
if"). Python mencoba setiap kondisi secara berurutan dan berhenti pada yang
pertama bernilai benar:

```python
score = 73
if score >= 90:
    print("Grade: A")
elif score >= 80:
    print("Grade: B")
elif score >= 70:
    print("Grade: C")
elif score >= 60:
    print("Grade: D")
else:
    print("Grade: F")
```

Output:

```text
Grade: C
```

Urutan itu penting: Python mengambil kecocokan *pertama*. Dengan
`score >= 60` di paling atas, setiap nilai lulus akan mendapat `D` dan tidak
ada yang melihat A, B, atau C.

::: try-this
Buka `exercises/16/01-grade.py`. Ubah nilai `score` dan jalankan. Coba nilai
tepat di batas (60, 70, 80, 90) untuk memastikan `>=` ikut menyertakannya.
:::

## Blok di dalam blok

Sebuah blok bisa berisi `if` lain, lengkap dengan `else`-nya sendiri. Blok
yang di dalam menjorok empat spasi lagi:

```python
age = 11
has_ticket = True

if has_ticket:
    print("Ticket checked.")
    if age >= 13:
        print("Enjoy the film.")
    else:
        print("This film is for 13 and up.")
else:
    print("Please buy a ticket first.")

print("Next in line, please.")
```

Output:

```text
Ticket checked.
This film is for 13 and up.
Next in line, please.
```

`if` yang di dalam hanya berjalan ketika `has_ticket` bernilai true. Setiap
`else` sejajar dengan `if` pasangannya. Ini disebut `if` **bersarang**
(*nested*).

::: try-this
Buka `exercises/16/04-nested-if.py`. Jalankan, lalu ubah `has_ticket` menjadi
`False` dan jalankan lagi. Baris mana yang masih tercetak, dan kenapa?
:::

## Menggabungkan kondisi dengan `and`, `or`, `not`

Terkadang satu perbandingan saja tidak cukup. Python punya tiga operator
logika yang menggabungkan boolean:

| Operator | Arti                                              |
|----------|---------------------------------------------------|
| `and`    | benar jika **kedua** sisi benar                   |
| `or`     | benar jika **salah satu** sisi benar              |
| `not`    | membalik benar menjadi salah dan salah menjadi benar |

```python
level = 12
has_key = True

if level >= 10 and has_key:
    print("You can enter the dungeon.")

if level < 10 or not has_key:
    print("You are blocked.")
```

Output:

```text
You can enter the dungeon.
```

Tuliskan sebagai kata. Python tidak memakai `&&`, `||`, atau `!`.

::: try-this
Buka `exercises/16/03-and-or-not.py`. Ubah `has_key` menjadi `False` dan
jalankan. Lalu ubah `level` menjadi `5`. Sebelum setiap kali menjalankan,
sebutkan pesan mana yang kamu harapkan.
:::

## Truthy dan falsy

Semua kondisi di atas menghasilkan boolean sungguhan, tetapi `if` menerima
nilai apa pun. Aturan Python:

- **`None`, `False`, `0`, `0.0`, dan `""`** (string kosong) adalah *falsy*:
  `if` melewati bloknya. `None` adalah nilai Python untuk "tidak ada apa-apa";
  Bab 17 membahasnya lebih jauh.
- **Semua yang lain** adalah *truthy*.

Jadi `if name:` bertanya "apakah pengguna mengetik sesuatu?":

```python
name = input("Name: ").strip()
if name:
    print("Hello, " + name)
else:
    print("No name was entered.")
```

Input:

```text
Keiko
```

Output:

```text
Name: Keiko
Hello, Keiko
```

Tekan Enter tanpa mengetik apa pun, maka `name` berisi `""` dan program
mencetak `No name was entered.`

::: try-this
Buka `exercises/16/02-truthy.py` dan jalankan. Bandingkan output-nya dengan
yang kamu harapkan.
:::

## Pekerjaan Rumah

::: homework
### Soal 1 — Genap atau ganjil

Buka `exercises/16/homework/01-even-or-odd.py`. Minta pengguna memasukkan
sebuah bilangan bulat (pakai `int()`, Bab 15). Cetak `even` atau `odd` berdasarkan apakah `n % 2` bernilai `0`.

### Soal 2 — Gerbang level

Buka `exercises/16/homework/02-level-gate.py`. Dua variabel ada di bagian
atas: `level` (sebuah angka) dan `has_key` (sebuah boolean). Cetak
`You can enter the dungeon.` hanya ketika pemain minimal level 10 **dan**
memiliki kunci. Jika tidak, cetak salah satu dari:

- `Level too low.` (jika hanya level yang menjadi masalah),
- `Missing the key.` (jika level sudah cukup tapi kunci tidak ada),
- `Level too low and missing the key.` (jika keduanya salah).

### Soal 3 — Nilai dengan plus dan minus

Buka `exercises/16/homework/03-grade-letter.py`. Minta pengguna memasukkan
nilai (0 sampai 100). Tentukan huruf A, B, C, D, atau F dengan batas yang
sama seperti contoh di bab ini, lalu tambahkan tanda dari digit terakhir
nilainya (`score % 10`):

- `+` jika digit terakhirnya 7, 8, atau 9, dan selalu untuk 100,
- `-` jika digit terakhirnya 0, 1, atau 2 (dan nilainya bukan 100),
- tanpa tanda untuk yang lain, dan F tidak pernah diberi tanda.

Cetak dalam bentuk `Grade: B+`, `Grade: C-`, `Grade: A`, dan seterusnya.
Contohnya, 87 menghasilkan `Grade: B+`, 70 menghasilkan `Grade: C-`, dan 55
menghasilkan `Grade: F`.

### Tantangan — Terbesar dari tiga

Buka `exercises/16/homework/04-largest-of-three.py`. Tiga variabel menyimpan
tiga angka. Cetak yang terbesar, menggunakan `if` dan operator perbandingan:
tanpa loop, tanpa list, tanpa `max()`. Tantangannya: tangani angka yang sama
dengan rapi (jika dua angka sama-sama terbesar, cetak angkanya sekali saja).
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](16-if-elif-else-solutions.html).
