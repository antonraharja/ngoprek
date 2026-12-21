# 14. Bekerja dengan teks — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/14/homework/solutions/`.

## Soal 1 — Inisial

**Soal.** Cetak inisial seperti `K.R.` dari nama depan dan nama
belakang.

**Cara berpikir.** Inisial adalah karakter pertama sebuah nama, dan
karakter pertama ada di indeks 0: `first[0]` dan `last[0]`. Output-nya
huruf, titik, huruf, titik, jadi f-string dengan dua slot dan dua titik
membuatnya dalam satu baris.

**Solusi yang dikerjakan.**

```python
first = "Keiko"
last = "Raharja"

print(f"{first[0]}.{last[0]}.")
```

Output:

```text
K.R.
```

**Kesalahan umum.**

- Memakai `first[1]`. Indeks 1 adalah karakter *kedua*, `e`. Karakter
  pertama punya indeks 0.
- Menulis `first[0:1]`. Slice itu juga bisa, tapi `first[0]` lebih
  langsung berarti "satu karakter".

## Soal 2 — Mengandung

**Soal.** Cetak `True` atau `False` untuk apakah sebuah kalimat
mengandung `python`, apa pun huruf besar-kecilnya.

**Cara berpikir.** `in` memberi `True` atau `False`, jadi jawabannya
bisa langsung masuk ke `print`. Tapi `in` itu case-sensitive, dan
kalimatnya menulis `Python`. Samakan hurufnya di kedua sisi: cari kata
berhuruf kecil di salinan kalimat yang berhuruf kecil.

**Solusi yang dikerjakan.**

```python
sentence = "I am learning Python this year"

print("python" in sentence.lower())
```

Output:

```text
True
```

**Kesalahan umum.**

- Menulis `"python" in sentence`. Hasilnya `False`, karena `Python`
  dengan P kapital adalah teks berbeda.
- Menulis `"Python" in sentence.lower()`. Salinannya semua huruf kecil,
  jadi kata dengan huruf kapital tidak akan pernah ditemukan.
- Mencetak `sentence.find("python")`. Itu mencetak sebuah posisi (`-1`
  di sini, karena P kapital), bukan `True` atau `False`.

## Soal 3 — Sensor

**Soal.** Ganti setiap `darn` dengan `****`.

**Cara berpikir.** `.replace(old, new)` menukar setiap kecocokan, jadi
satu pemanggilan sudah menangani kedua `darn`. Hasilnya string baru,
jadi simpan dengan nama baru lalu cetak nama itu.

**Solusi yang dikerjakan.**

```python
message = "this darn door is darn stuck"

censored = message.replace("darn", "****")
print(censored)
```

Output:

```text
this **** door is **** stuck
```

**Kesalahan umum.**

- Memanggil `message.replace("darn", "****")` di barisnya sendiri lalu
  mencetak `message`. Aslinya tidak berubah, jadi kata kasarnya masih
  ada. Pakai hasilnya.
- Menukar kedua argumen: `.replace("****", "darn")` mencari `****`,
  tidak menemukannya, dan tidak mengubah apa-apa.

## Tantangan — Huruf-huruf terakhir

**Soal.** Cetak huruf terakhir, tiga huruf terakhir dalam huruf
kapital, kata tanpa huruf terakhirnya, dan panjangnya.

**Cara berpikir.** Indeks negatif menghitung dari belakang, jadi
berlaku untuk kata sepanjang apa pun. Huruf terakhir adalah indeks
`-1`. Tiga huruf terakhir adalah slice dari `-3` sampai akhir, `[-3:]`;
`.upper()` ditaruh setelah slice-nya. "Tanpa huruf terakhir" adalah
slice dari awal yang berhenti *sebelum* indeks `-1`: `[:-1]`.
Panjangnya `len(word)`.

**Solusi yang dikerjakan.**

```python
word = "programming"

print(word[-1])
print(word[-3:].upper())
print(word[:-1])
print(len(word))
```

Output:

```text
g
ING
programmin
11
```

Ubah `word` menjadi `"dragon"` dan setiap baris tetap cocok: `n`,
`GON`, `drago`, `6`.

**Kesalahan umum.**

- Menulis `word[-3]`, bukan `word[-3:]`. Tanpa titik dua hasilnya satu
  karakter, `i`, bukan slice.
- Menulis `word[:10]` untuk "tanpa huruf terakhir". Itu hanya benar
  untuk `"programming"`; `[:-1]` benar untuk setiap kata.

## Selesai?

Sekarang kamu bisa membongkar string, mencarinya, dan mengubahnya. Bab
terakhir Bagian 3, **Mendapatkan input**, membaca apa yang diketik
pemain, yang datang sebagai string untuk dibersihkan dan diperiksa.
