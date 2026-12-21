# 12. String — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/12/homework/solutions/`.

## Soal 1 — Keras dan pelan

**Soal.** Cetak sebuah nama tiga kali: apa adanya, huruf kapital,
huruf kecil.

**Cara berpikir.** Kamu butuh dua method string, `.upper()` dan
`.lower()`. Keduanya tidak mengubah variabel, jadi ketiga print bisa
memakai `name` yang sama.

**Solusi.**

```python
name = "Keiko"

print(name)
print(name.upper())
print(name.lower())
```

Output:

```text
Keiko
KEIKO
keiko
```

**Kesalahan umum.**

- Menulis `name = name.upper()` di antara print. Itu mengganti nilai di
  `name`, jadi ejaan aslinya hilang untuk baris berikutnya. Ubah teksnya
  hanya di dalam setiap `print`.
- Lupa tanda kurung: `print(name.upper)`. Tanpa `()` method-nya tidak
  dijalankan, dan Python mencetak keterangan tentang method itu, bukan
  `KEIKO`.

## Soal 2 — Baris statistik

**Soal.** Pakai f-string untuk mencetak `Keiko  Lv 7   HP 95`.

**Cara berpikir.** Tiga nilai, tiga slot `{}` dalam satu f-string:
nama, level, HP. Semua yang lain di baris itu (label `Lv` dan `HP`
serta spasinya) adalah teks biasa yang diketik di dalam f-string.
Hitung spasi di target: dua setelah nama, tiga setelah level.

**Solusi.**

```python
name = "Keiko"
level = 7
hp = 95

print(f"{name}  Lv {level}   HP {hp}")
```

Output:

```text
Keiko  Lv 7   HP 95
```

**Kesalahan umum.**

- Lupa `f` sebelum tanda kutip pembuka. Tanpa itu, `{name}` tercetak
  sebagai teks `{name}`.
- Memakai `+` untuk menggabungkan string dan integer. Python
  memunculkan `TypeError`; f-string mengubah angkanya untukmu.

## Soal 3 — Puisi tiga baris dalam satu print

**Soal.** Satu pemanggilan `print`, tiga baris output, dipisah dengan
`\n`.

**Cara berpikir.** Di dalam string biasa, `\n` mewakili karakter
baris baru, jadi string dengan dua `\n` punya tiga baris. `print`
menulis apa pun isi string-nya. Komentarnya harus menjelaskan dari
mana pindah baris itu berasal.

**Solusi.**

```python
print("Code is poetry,\nbugs are typos,\nfix them and ship.")
# One print call produces three lines because the string itself holds
# two new-line characters. Python turns each \n into a new-line
# character when it reads the string in the code, before print runs.
```

Output:

```text
Code is poetry,
bugs are typos,
fix them and ship.
```

Komentar di kode itu berbahasa Inggris, sama dengan file `.py`-nya.
Artinya: satu print menghasilkan tiga baris karena string-nya sendiri
berisi dua karakter baris baru. Python mengubah setiap `\n` menjadi
karakter baris baru saat membaca string di dalam kode, sebelum `print`
berjalan.

**Kesalahan umum.**

- Menulis `\\n`, bukan `\n`. `\\` adalah satu backslash, jadi `\\n`
  mencetak backslash dan `n` di baris yang sama.
- Memakai garis miring biasa: `/n`. Hanya backslash `\` yang memulai
  escape sequence; `/n` tercetak sebagai `/n`.

## Tantangan — Blok judul

**Soal.** Cetak judul dengan garis tepi strip di atas dan di bawah.
Panjang garis dihitung dari judul, bukan diketik.

**Cara berpikir.** Lihat baris tengah: `-- `, judul, ` --`. Itu 3
karakter, judul, 3 karakter, jadi panjang barisnya `len(title) + 6`.
Hitung angka itu lebih dulu dan simpan di `width`. Garis tepi harus
sepanjang itu juga, jadi buat dengan `"-" * width`. Buat baris tengah
sekali dengan f-string dan cetak dua kali.

**Solusi.**

```python
title = "INVENTORY"

width = len(title) + 6
border = "-" * width
middle = f"-- {title} --"

print(border)
print(middle)
print("Inside text goes here")
print(middle)
print(border)
```

Output:

```text
---------------
-- INVENTORY --
Inside text goes here
-- INVENTORY --
---------------
```

Ubah `title` menjadi `"SHOP"` dan garisnya memendek menjadi 10 strip.
Itu sebabnya kamu memakai `len(title)`, bukan menghitung strip secara
manual.

**Kesalahan umum.**

- Mengetik strip-nya satu per satu. Hasilnya terlihat benar untuk satu
  judul, tapi tantangannya adalah membuatnya mengikuti judul apa pun.
- Mengerjakan semuanya dalam satu langkah: `"-" * len(title) + 6`.
  Python mengerjakan `*` sebelum `+` (Bab 13 membahas urutan ini),
  jadi ia membuat strip-nya lalu mencoba menambahkan angka `6` ke
  string. Itu `TypeError`. Menghitung `width` di barisnya sendiri lebih
  dulu menghindarinya.

## Selesai?

Berikutnya [Bab 13 — Angka dan matematika](13-numbers-and-math.html), lalu **Bekerja dengan teks**, lalu
**Mendapatkan input**, lalu mini-proyek Bagian 3.
