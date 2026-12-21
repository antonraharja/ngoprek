# 09. Perintah cetak — Solusi PR

Coba setiap soal sendiri dulu. PR ini tentang usahanya, bukan jawabannya.
Kalau sebuah soal tidak berhasil, baca bagian **Cara berpikir** lalu coba
lagi *sebelum* melihat solusinya.

File solusi `.py` ada di `exercises/09/homework/solutions/`. Kode di bawah
tidak menyertakan komentar header di awal file.

## Soal 1 — Baris stat

**Soal.** Cetak tiga nilai dalam satu baris dengan satu `print` dan koma.

**Cara berpikir.** Satu `print`, tiga argumen, koma di antaranya.
`print` yang menambahkan spasinya.

**Solusi.**

```python
print("Keiko", 7, 95)
```

Output:

```text
Keiko 7 95
```

**Kesalahan umum.**

- Memberi tanda kutip pada angkanya. `7` dan `"7"` tercetak sama, tapi tipenya
  berbeda, dan soalnya meminta angka.
- Memakai tiga panggilan `print`. Itu menghasilkan tiga baris, bukan satu.

## Soal 2 — Baris yang rapi

**Soal.** Cetak `Keiko has 95/100 HP at level 7.` persis, dengan angka yang
ditulis sebagai angka.

**Cara berpikir.** Koma akan menaruh spasi di kedua sisi `/` dan sebelum
titik, padahal baris itu tidak boleh punya spasi di sana. Jadi tempelkan
potongan-potongannya dengan `+`, dan tulis setiap spasi yang memang harus ada
di dalam string. Setiap angka butuh `str()` sebelum bisa ditempel dengan `+`.

Pecah barisnya menjadi potongan dulu: `"Keiko has "`, `95`, `"/"`, `100`,
`" HP at level "`, `7`, `"."`.

**Solusi.**

```python
print("Keiko has " + str(95) + "/" + str(100) + " HP at level " + str(7) + ".")
```

Output:

```text
Keiko has 95/100 HP at level 7.
```

Koma dengan `sep=""` juga bisa, asalkan setiap spasi ada di dalam string:

```python
print("Keiko has ", 95, "/", 100, " HP at level ", 7, ".", sep="")
```

Output:

```text
Keiko has 95/100 HP at level 7.
```

**Kesalahan umum.**

- Lupa spasi di dalam string, sehingga hasilnya
  `Keiko has95/100HP at level7.`. `+` tidak menambahkan apa-apa, jadi spasi
  setelah `has` harus menjadi bagian dari `"Keiko has "`.
- Lupa `str()` di sekitar angka. Python berhenti dengan
  `TypeError: can only concatenate str (not "int") to str`.

## Soal 3 — Beri jarak

**Soal.** Tiga baris, satu baris kosong di antara masing-masing, lima
panggilan `print`.

**Cara berpikir.** Baris, kosong, baris, kosong, baris: itulah urutan
kelima panggilannya.

**Solusi.**

```python
print("Line one")
print()
print("Line two")
print()
print("Line three")
```

Output:

```text
Line one

Line two

Line three
```

**Kesalahan umum.**

- Menulis `print(" ")` (sebuah spasi), bukan `print()` (tanpa apa-apa).
  Keduanya terlihat kosong, tapi `print()` jelas berarti "baris kosong" dan
  tidak mencetak spasi tersembunyi.

## Tantangan — Struk belanja

**Soal.** Cetak tiga baris barang, satu baris kosong, lalu total yang
dihitung Python.

**Cara berpikir.** Setiap baris barang adalah label dan angka dengan satu
spasi di antaranya, dan itulah yang dihasilkan koma. Untuk totalnya, taruh
penjumlahan `3 + 2 + 4` di dalam `print`: Python menghitungnya dulu, lalu
mencetak hasilnya.

**Solusi.**

```python
print("apple:", 3)
print("bread:", 2)
print("milk:", 4)
print()
print("Total:", 3 + 2 + 4)
```

Output:

```text
apple: 3
bread: 2
milk: 4

Total: 9
```

**Kesalahan umum.**

- Mengetik totalnya sebagai `9`. Kalau sebuah harga berubah, total yang
  diketik jadi salah; total yang dijumlahkan Python dari harga-harganya cukup
  diperbaiki di harganya saja.
- Menulis `"Total: " + 3 + 2 + 4`. Python bekerja dari kiri ke kanan dan
  mencoba menempelkan string ke angka `3` lebih dulu, sehingga muncul
  `TypeError`. Dengan `+`, tulis `"Total: " + str(3 + 2 + 4)`.

## Selesai?

Sekarang kamu bisa menampilkan nilai persis seperti yang kamu mau. Bab terakhir
di bagian ini, **Membaca pesan error**, membahas teks yang dicetak Python saat
ada yang rusak.
