# 09. Perintah cetak

Sejak Bab 7, `print` adalah jendelamu ke dalam program yang sedang berjalan.
`print` bisa melakukan lebih dari sekadar menampilkan satu string. Bab ini
mengumpulkan trik-trik yang akan kamu pakai mulai sekarang: beberapa nilai
sekaligus, memilih apa yang ada di antara nilai-nilai itu dan di akhirnya,
menempelkan teks, dan baris kosong.

## Beberapa nilai, dipisahkan spasi

Pisahkan nilai dengan koma untuk memberi `print` lebih dari satu nilai.
`print` mencetaknya dalam satu baris dengan **spasi** di antara masing-masing:

```python
print("Name", "Level", "HP")
print("Keiko", 7, 95)
```

Output:

```text
Name Level HP
Keiko 7 95
```

Dua hal yang perlu diperhatikan. String dan angka bisa dicampur dalam satu
`print`. Dan angka tidak perlu tanda kutip: `7` adalah angka, `"7"` adalah
string yang berisi karakter 7.

`print` juga bisa menghitung. Python menghitung hasilnya dulu, lalu mencetak
hasil itu:

```python
print(2 + 3)
print("Total:", 2 + 3)
```

Output:

```text
5
Total: 5
```

Bab 13 membahas aritmetika. Untuk sekarang, `+` di antara dua angka
menjumlahkannya.

## Memilih pemisah: `sep=`

Secara bawaan `print` menaruh satu spasi di antara nilai-nilainya. Kamu bisa
memilih yang lain dengan `sep=`. Ini adalah **pengaturan bernama**: kamu
menulis nama pengaturannya, `=`, lalu nilainya, setelah nilai-nilai yang mau
dicetak, dipisahkan dengan koma. `sep` adalah singkatan dari *separator*
(pemisah):

```python
print("Name", "Level", "HP", sep=", ")
print("Keiko", 7, 95, sep=", ")
print("a", "b", "c", sep=" | ")
```

Output:

```text
Name, Level, HP
Keiko, 7, 95
a | b | c
```

`sep=""` (string kosong, dua tanda kutip tanpa apa-apa di antaranya) tidak
menaruh apa pun di antara nilai-nilainya.

## Memilih akhiran: `end=`

Secara bawaan `print` pindah ke baris baru di akhir. `end=` adalah pengaturan
bernama lainnya: pengaturan ini memilih apa yang ditulis `print` setelah nilai
terakhir:

```python
print("Loading", end="")
print("... done")
```

Output:

```text
Loading... done
```

Kedua panggilan jatuh di baris yang sama, karena yang pertama diakhiri dengan
kosong, bukan baris baru.

::: try-this
Buka `exercises/09/02-sep-and-end.py` lalu jalankan. Setelah itu tambahkan
beberapa baris di akhir file. Pertama, cetak `a`, `b`, dan `c` dengan
`sep="-"`, supaya barisnya menjadi `a-b-c`. Lalu cetak `Loading` dan tiga
`.` satu per satu dengan empat panggilan `print`, memakai `end=""` di semua
kecuali yang terakhir, supaya semuanya menjadi satu baris: `Loading...`.
:::

## Menempelkan teks dengan `+`

Bab 7 menunjukkan bahwa `+` menempelkan dua string menjadi satu, tanpa apa pun
di antaranya, jadi setiap spasi kamu tulis sendiri. `+` hanya menempelkan string ke string. Untuk menempelkan angka ke teks, ubah
dulu angkanya menjadi teks dengan `str()`. `str(95)` menghasilkan string
`"95"`:

```python
print("HP:" + str(95))
```

Output:

```text
HP:95
```

Tanpa `str()`, Python berhenti dengan error, karena ia tidak menempelkan
string ke angka. Di sini baris itu dijalankan dari file bernama `hp.py`:

```python
print("HP:" + 95)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hp.py", line 1, in <module>
    print("HP:" + 95)
          ~~~~~~^~~~
TypeError: can only concatenate str (not "int") to str
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di antara
folder. *Concatenate* berarti "menempelkan", `str` adalah string dan `int` adalah
bilangan bulat. Bab 10 menjelaskan cara membaca pesan seperti ini.

::: try-this
Buka `exercises/09/01-comma-vs-glue.py` lalu jalankan. Setiap pasang baris
mencetak hal yang sama, sekali dengan koma dan sekali dengan `+` dan `str()`.
Sekarang hapus `str(` dan `)`-nya di sekitar `7`, supaya baris `print` kedua
menjadi `print("Level " + 7)`. Simpan lalu jalankan lagi: Python berhenti
dengan `TypeError` seperti di atas. Kembalikan `str()`-nya. Pelajarannya:
**koma menerima angka apa adanya, `+` perlu `str()` dulu**.
:::

## Koma atau `+`: mana yang dipakai?

Keduanya boleh. Panduan kasarnya:

- **Koma**: paling cepat, kalau spasi di antara potongan memang yang kamu mau.
  Angka tidak perlu `str()`.
- **`+` dengan `str()`**, atau koma dengan `sep=""`: kalau spasinya harus
  tepat, misalnya tanpa spasi sebelum titik atau di sekitar `/`.

```python
print("Keiko has", 95, "HP.")
print("Keiko has " + str(95) + " HP.")
```

Output:

```text
Keiko has 95 HP.
Keiko has 95 HP.
```

Di sini keduanya menghasilkan baris yang sama. Dengan koma, spasi sebelum
`HP.` datang dari koma; dengan `+`, spasi itu ada di dalam string `" HP."`.

## Baris kosong

`print()` tanpa apa pun di dalamnya mencetak baris kosong. Pakai untuk memberi
jarak pada output supaya lebih mudah dibaca:

```python
print("Chapter 1")
print()
print("Chapter 2")
```

Output:

```text
Chapter 1

Chapter 2
```

## Angka bukan teksnya

Dua baris ini mencetak hal yang sama:

```python
print(7)
print("7")
```

Output:

```text
7
7
```

Yang pertama mencetak angka tujuh. Yang kedua mencetak string yang berisi
karakter 7. Di layar keduanya terlihat sama, tapi bagi Python keduanya jenis
nilai yang berbeda, yang disebut **tipe**. Itulah sebabnya `"HP:" + 95` gagal
di atas, dan `"7" + 1` juga gagal. Bab 11 memperkenalkan tipe, dan hal ini
penting lagi di Bab 15, di mana semua yang diketik pengguna datang sebagai
teks.

## Pekerjaan Rumah

File PR ada di `exercises/09/homework/`.

::: homework
### Soal 1 — Baris stat

Buka `exercises/09/homework/01-stat-row.py`. Dengan **satu** `print` dan koma,
cetak ini dalam satu baris: string `Keiko`, angka `7`, dan angka `95`.
Jalankan dan lihat spasi di antaranya.

### Soal 2 — Baris yang rapi

Buka `exercises/09/homework/02-polished-line.py`. Dengan satu panggilan
`print`, cetak baris ini persis:

```text
Keiko has 95/100 HP at level 7.
```

Tulis `95`, `100` dan `7` sebagai angka, tanpa tanda kutip. Spasinya harus
persis sama: tidak ada spasi di kedua sisi `/`, dan tidak ada spasi sebelum
titik.

### Soal 3 — Beri jarak

Buka `exercises/09/homework/03-spaced-out.py`. Cetak tiga baris teks dengan
satu baris kosong di antara masing-masing, memakai `print()` untuk baris
kosongnya. Total lima panggilan.

### Tantangan — Struk belanja

Buka `exercises/09/homework/04-receipt.py`. Sebuah toko menjual apple seharga
3, bread seharga 2, dan milk seharga 4. Cetak struk ini:

```text
apple: 3
bread: 2
milk: 4

Total: 9
```

Tulis setiap harga sebagai angka. Jangan ketik `9`-nya: biarkan Python
menjumlahkan ketiga harga di dalam panggilan `print` terakhir.
:::

Buntu atau sudah selesai? Buka
[halaman solusi PR](09-print-toolkit-solutions.html).
