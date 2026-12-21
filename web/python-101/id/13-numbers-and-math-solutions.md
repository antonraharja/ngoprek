# 13. Angka dan matematika — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/13/homework/solutions/`.

## Soal 1 — Luas persegi panjang

**Soal.** Kalikan lebar dan tinggi; cetak hasilnya dengan label.

**Cara berpikir.** Luas adalah lebar kali tinggi, dan kali ditulis `*`
di Python. Simpan hasil kalinya di variabel ketiga supaya baris
`print` tetap pendek, lalu cetak dengan f-string.

**Solusi yang dikerjakan.**

```python
width = 6
height = 4

area = width * height
print(f"Area: {area}")
```

Output:

```text
Area: 24
```

**Kesalahan umum.**

- Menulis `width x height`. Itu `SyntaxError`; operator perkaliannya
  `*`.
- Mencetak `"Area: area"`. Di dalam tanda kutip biasa, `area` hanyalah
  teks. Pakai f-string dengan `{area}`.

## Soal 2 — Floor dan ceil

**Soal.** Cetak `3.7`, `math.floor(3.7)`, dan `math.ceil(3.7)` di tiga
baris, ditambah komentar yang menjelaskan bedanya.

**Cara berpikir.** Bayangkan garis bilangan: 3.7 ada di antara 3 dan
4. `math.floor` turun ke bilangan bulat yang sama dengan atau di
bawahnya, `math.ceil` naik ke bilangan bulat yang sama dengan atau di
atasnya. Keduanya menghasilkan int. Setiap hasil dicetak dengan
`print` sendiri.

**Solusi yang dikerjakan.**

```python
import math

x = 3.7

print(x)
print(math.floor(x))
print(math.ceil(x))

# floor rounds down to the whole number at or below x; ceil rounds up
# to the whole number at or above x.
```

Output:

```text
3.7
3
4
```

**Kesalahan umum.**

- Mengira `math.floor(x)` mengubah `x`. Tidak: seperti `.upper()`, ia
  memberi nilai baru dan membiarkan `x`.
- Menulis `floor(x)` tanpa `math.`. Python memunculkan
  `NameError: name 'floor' is not defined`.
- Mengira floor berarti "terdekat". `math.floor(3.7)` adalah `3`,
  walaupun 4 lebih dekat. Untuk bilangan bulat terdekat pakai
  `round()`.

## Soal 3 — Lempar dua dadu

**Soal.** Lempar dua dadu enam sisi secara terpisah. Cetak
masing-masing dan totalnya.

**Cara berpikir.** Satu pemanggilan `random.randint(1, 6)` adalah satu
dadu. Dua dadu berarti dua pemanggilan, masing-masing disimpan di
variabelnya sendiri. Totalnya adalah jumlah kedua variabel itu, bukan
lemparan ketiga.

**Solusi yang dikerjakan.**

```python
import random

die1 = random.randint(1, 6)
die2 = random.randint(1, 6)
total = die1 + die2

print(f"Die 1: {die1}")
print(f"Die 2: {die2}")
print(f"Total: {total}")
```

Angkanya berubah setiap kali dijalankan, misalnya:

```text
Die 1: 5
Die 2: 1
Total: 6
```

**Kesalahan umum.**

- Memanggil `random.randint(1, 6)` sekali dan memakai angkanya untuk
  kedua dadu. Kedua dadu jadi selalu menunjukkan nilai yang sama.
- Menulis `total = random.randint(2, 12)`. Itu memberi angka dari 2
  sampai 12, tapi bukan jumlah dua dadu yang dicetak.
- Lupa `import random` di bagian atas file. Python memunculkan
  `NameError: name 'random' is not defined`.

## Tantangan — Hipotenusa

**Soal.** Dari dua sisi pendek segitiga siku-siku, hitung sisi panjang
dengan `math.sqrt`, lalu cetak ketiga nilai, sisi panjangnya dengan
dua desimal.

**Cara berpikir.** Terjemahkan rumusnya ke Python sepotong demi
sepotong: "a kuadrat" adalah `a ** 2`, "tambah" adalah `+`, "akar
kuadrat dari" adalah `math.sqrt(...)`. Urutan operasi mengerjakan
pangkat sebelum penjumlahan, jadi `a ** 2 + b ** 2` tidak butuh tanda
kurung tambahan. `math.sqrt` menghasilkan float; `:.2f` menampilkannya
dengan dua desimal.

**Solusi yang dikerjakan.**

```python
import math

a = 3
b = 4

c = math.sqrt(a ** 2 + b ** 2)

print(f"a = {a}")
print(f"b = {b}")
print(f"c = {c:.2f}")
```

Output:

```text
a = 3
b = 4
c = 5.00
```

**Kesalahan umum.**

- Menulis `math.sqrt(a ** 2) + b ** 2`. Akarnya hanya diambil dari
  `a ** 2`, hasilnya `19.0`. Seluruh penjumlahan harus ada di dalam
  tanda kurung `math.sqrt`.
- Mencetak `{c}` dan melihat `5.0`. Nilainya benar; format spec `:.2f`
  yang mengatur berapa desimal yang muncul.
- Menulis `a ^ 2` untuk "a kuadrat". Di Python `^` adalah operator
  lain; operator pangkat adalah `**`.

## Selesai?

Dua bab lagi sebelum mini-proyek: **Bekerja dengan teks** membuatmu
bisa melihat isi string, dan **Mendapatkan input** mengubah keyboard
menjadi nilai. Lalu proyek lembar karakter menyatukan Bagian 3.
