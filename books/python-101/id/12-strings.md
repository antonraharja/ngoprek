# 12. String

String adalah nilai yang paling sering kamu cetak. Bab ini membahas
alat string yang dipakai setiap hari: menggabungkan, mengukur panjang,
mengubah huruf besar-kecil, mengulang, memasukkan angka ke dalam teks
dengan format tertentu, dan karakter khusus.

Beberapa alat ini adalah **method**. Method adalah fungsi milik sebuah
nilai, dipanggil dengan titik setelah nilainya: `name.upper()`
menjalankan method `upper` dari string di dalam `name`.

## Menggabungkan string dengan `+`

`+` di antara dua string menggabungkannya (disebut
**concatenation**). Hasilnya satu string baru, dengan string kedua
ditempel di ujung string pertama:

```python
first = "Hello, "
second = "world!"
print(first + second)
```

Output:

```text
Hello, world!
```

`first` dan `second` tidak berubah; `+` membuat string baru.

`+` tidak mengubah angka menjadi teks. Menggabungkan string dengan
angka adalah error:

```python
level = 7
print("Level " + level)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/12/05-join-error.py", line 8, in <module>
    print("Level " + level)
          ~~~~~~~~~^~~~~~~
TypeError: can only concatenate str (not "int") to str
```

Baris terakhir menjelaskannya: `+` hanya bisa menggabungkan str dengan
str lain, sedangkan `level` adalah int. Ada dua cara memperbaikinya.
Ubah angkanya menjadi teks dengan `str()` (Bab 9), atau pakai f-string
(Bab 11), yang melakukan pengubahan itu untukmu:

```python
level = 7
print("Level " + str(level) + " complete")
print(f"Level {level} complete")
```

Output:

```text
Level 7 complete
Level 7 complete
```

::: try-this
Jalankan `exercises/12/05-join-error.py` dan baca error-nya. Perbaiki
baris terakhirnya sekali dengan `str()`, jalankan, lalu ubah menjadi
f-string.
:::

## Panjang string dengan `len`

Fungsi `len()` memberi jumlah karakter dalam sebuah string. Spasi dan
tanda baca juga dihitung:

```python
print(len("hello"))
print(len(""))
greeting = "Welcome"
print(len(greeting))
```

Output:

```text
5
0
7
```

Pakai `len()` setiap kali ukuran teks penting: memeriksa nama tidak
terlalu panjang, atau menggambar garis tepi selebar sebuah judul.

::: try-this
Buka `exercises/12/01-length.py`. Tambahkan satu baris yang mencetak
panjang namamu sendiri.
:::

## Mengubah huruf besar-kecil

`.upper()` dan `.lower()` adalah method string. Keduanya memberi
string **baru** dan tidak mengubah aslinya:

```python
name = "Keiko"
print(name.upper())
print(name.lower())
print(name)
```

Output:

```text
KEIKO
keiko
Keiko
```

Baris terakhir menunjukkan bahwa `name` masih berisi `"Keiko"`.

## Mengulang string

String dikali bilangan bulat mengulang string itu sebanyak itu:

```python
print("-" * 20)
print("ab" * 3)
print("=" * 4 + " TITLE " + "=" * 4)
```

Output:

```text
--------------------
ababab
==== TITLE ====
```

Ini alat yang tepat untuk garis tepi dan garis pemisah.

::: try-this
Buka `exercises/12/03-case-and-rep.py`. Ubah baris judulnya supaya
kata di antara tanda `=` adalah namamu dalam huruf kapital, dibuat
dengan `.upper()`.
:::

## Format dengan f-string

F-string juga bisa mengatur *bagaimana* sebuah nilai ditampilkan. Taruh
titik dua setelah nilai di dalam kurung kurawal, lalu sebuah
**format spec**:

| Format spec | Fungsinya | Contoh | Hasil |
|-------------|-----------|--------|-------|
| `{x:.2f}` | angka dengan tepat dua desimal | `{3.14159:.2f}` | `3.14` |
| `{x:d}` | bilangan bulat; hanya untuk int, float menjadi `ValueError` | `{7:d}` | `7` |
| `{x:10}` | lebar minimal 10 karakter; teks ke kiri, angka ke kanan | `{"Keiko":10}` | `Keiko     ` |
| `{x:<10}` | lebar 10, nilai di kiri | `{7:<10}` | `7         ` |
| `{x:>10}` | lebar 10, nilai di kanan | `{"Keiko":>10}` | `     Keiko` |

Lebar menambahkan spasi supaya nilainya minimal selebar itu. `<` dan
`>` menunjuk arah nilai didorong. Di contoh ini, tanda `|` adalah teks
biasa yang menunjukkan di mana setiap nilai mulai dan berakhir:

```python
name = "Keiko"
level = 7
price = 3.14159
print(f"Price: {price:.2f}")
print(f"|{name:10}|{level:5}|")
print(f"|{name:>10}|{level:<5}|")
```

Output:

```text
Price: 3.14
|Keiko     |    7|
|     Keiko|7    |
```

Dengan lebar, nilai berjajar dalam kolom, dan begitulah tabel serta
lembar karakter tetap rapi.

::: try-this
Buka `exercises/12/02-format.py`. Ubah f-string pertama supaya
output-nya `Keiko has 95 HP at level 7`. Lalu ubah lebar di dua baris
terakhir dan lihat tanda `|` bergeser.
:::

## Escape sequence

Beberapa karakter tidak bisa diketik langsung ke dalam string: baris
baru akan mengakhiri baris kode, dan `"` akan mengakhiri string-nya.
**Escape sequence** adalah backslash `\` diikuti huruf atau simbol,
dan Python mengganti pasangan itu dengan karakter khusus:

| Sequence | Menjadi |
|----------|---------|
| `\n` | baris baru |
| `\t` | tab: lompat ke batas kolom berikutnya |
| `\"` | tanda kutip ganda |
| `\'` | tanda kutip tunggal |
| `\\` | satu backslash |

```python
print("Line 1\nLine 2\nLine 3")
print("Name\tLevel\tHP")
print("Keiko\t7\t95")
print("She said \"hi\" and waved.")
```

Output:

```text
Line 1
Line 2
Line 3
Name    Level   HP
Keiko   7       95
She said "hi" and waved.
```

Terminal memasang batas kolom setiap 8 karakter, jadi setiap `\t`
melompat ke kolom 8, 16, 24 dan seterusnya. Dengan begitu nilai-nilai
pendek berjajar dalam kolom.

## String multi-baris

Untuk teks dengan banyak baris, tulis **string dengan tiga tanda
kutip**: `"""` untuk membuka dan `"""` untuk menutup. Semua yang ada di
antaranya adalah string-nya, termasuk pindah baris dan tanda kutip:

```python
poem = """
Roses are red,
Violets are blue,
"Pick a number,"
said the program to you.
"""

print(poem)
print("End of poem")
```

Output:

```text

Roses are red,
Violets are blue,
"Pick a number,"
said the program to you.

End of poem
```

Ada satu baris kosong sebelum puisi dan satu sesudahnya. String-nya
diawali pindah baris tepat setelah `"""` pembuka dan diakhiri pindah
baris sebelum `"""` penutup, dan `print` menambahkan pindah barisnya
sendiri. Supaya tidak ada baris kosong, mulai teksnya tepat setelah
tanda kutip pembuka dan taruh tanda kutip penutup di ujung baris
terakhir: `"""Roses are red,` ... `said the program to you."""`.

::: try-this
Buka `exercises/12/04-escapes.py` lalu jalankan. Kemudian naikkan baris
pertama puisinya ke sebelah `"""` pembuka dan jalankan lagi. Satu baris
kosong hilang.
:::

## Pekerjaan Rumah

::: homework
### Soal 1 — Keras dan pelan

Buka `exercises/12/homework/01-loud-and-quiet.py`. Sebuah variabel
starter berisi nama. Cetak nama itu tiga kali: apa adanya, dalam huruf
kapital, lalu dalam huruf kecil.

### Soal 2 — Baris statistik

Buka `exercises/12/homework/02-stat-line.py`. Tiga variabel diisi di
bagian atas: nama berupa string, level berupa integer, hp berupa
integer. Dengan satu f-string, cetak satu baris dengan bentuk persis
seperti ini:

```text
Keiko  Lv 7   HP 95
```

Label (`Lv`, `HP`) dan spasi di antara bagian-bagiannya boleh diketik
di dalam f-string.

### Soal 3 — Puisi tiga baris dalam satu print

Buka `exercises/12/homework/03-three-line-poem.py`. Cetak puisi tiga
baris dengan **tepat satu** pemanggilan `print`. Pindah barisnya harus
berasal dari `\n` di dalam string. Tambahkan komentar `#` setelah
pemanggilan print yang menjelaskan kenapa satu `print` bisa
menghasilkan tiga baris.

### Tantangan — Blok judul

Buka `exercises/12/homework/04-title-block.py`. Sebuah variabel berisi
judul (string apa saja). Cetak blok seperti ini, di mana baris
tanda strip atas dan bawah sepanjang baris judul, yang punya dua strip
dan satu spasi di setiap sisi judul:

```text
---------------
-- INVENTORY --
Inside text goes here
-- INVENTORY --
---------------
```

Pakai `"-" * n` dan `len()` untuk mengatur panjang garis tanpa
menghitung manual. Mengubah judul harus mengubah panjang garis dengan
sendirinya.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](12-strings-solutions.html).
