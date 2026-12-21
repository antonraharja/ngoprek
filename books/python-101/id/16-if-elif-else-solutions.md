# 16. if / elif / else — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/16/homework/solutions/`.

## Soal 1 — Genap atau ganjil

**Soal.** Baca sebuah angka; cetak `even` atau `odd`.

**Cara memikirkannya.** `n % 2` bernilai `0` untuk genap dan `1` untuk ganjil
(bilangan negatif mengikuti aturan yang sama: `-3 % 2` bernilai `1`). Cukup
satu `if/else`.

**Solusi.**

```python
n = int(input("Enter a whole number: "))

if n % 2 == 0:
    print("even")
else:
    print("odd")
```

Input:

```text
7
```

Output:

```text
Enter a whole number: 7
odd
```

**Kesalahan umum.**

- Menulis `if n % 2 = 0:`. Satu `=` adalah penugasan; pemeriksaan membutuhkan
  `==`. Python berhenti dengan
  `SyntaxError: cannot assign to expression here. Maybe you meant '==' instead of '='?`
- Lupa `int()`. `input()` mengembalikan string, dan `"7" % 2` menghentikan
  program dengan
  `TypeError: not all arguments converted during string formatting`.
- Lupa titik dua di akhir baris `if` atau `else`.

## Soal 2 — Gerbang level

**Soal.** Pesan yang berbeda tergantung persyaratan mana yang tidak dipenuhi
pemain.

**Cara memikirkannya.** Dua boolean memberikan empat kombinasi, tetapi hanya
tiga yang buruk. Tuliskan masing-masing dengan `elif`:

- keduanya ok: masuk
- level rendah, kunci ok: "Level too low."
- level ok, kunci tidak ada: "Missing the key."
- keduanya salah: "Level too low and missing the key."

Urutan cabang itu penting: tangani kegagalan yang *paling spesifik* lebih dulu.

**Solusi.**

```python
level = 12
has_key = True

if level >= 10 and has_key:
    print("You can enter the dungeon.")
elif level < 10 and not has_key:
    print("Level too low and missing the key.")
elif level < 10:
    print("Level too low.")
else:
    print("Missing the key.")
```

Output:

```text
You can enter the dungeon.
```

Kegagalan gabungan diperiksa *sebelum* kegagalan tunggal. Kalau
`elif level < 10` diletakkan lebih dulu, kasus gabungan juga akan tertangkap di
situ, sehingga pesannya tidak pernah muncul. Ubah `level` dan `has_key` untuk
menguji keempat kombinasi.

**Kesalahan umum.**

- Memakai `&&` atau `||`. Python memakai `and` dan `or`.
- Lupa bahwa `not has_key` berarti *kuncinya tidak ada*. Ucapkan keras-keras:
  "not has key".

## Soal 3 — Huruf nilai

**Soal.** Nilai huruf A/B/C/D/F berdasarkan batas nilai.

**Cara memikirkannya.** Setiap cabang memeriksa batas tertinggi yang belum
tertangkap. Dengan `elif`, begitu satu cabang cocok, sisanya dilewati.

**Solusi.**

```python
score = int(input("Score (0-100): "))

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

Input:

```text
90
```

Output:

```text
Score (0-100): 90
Grade: A
```

**Kesalahan umum.**

- Menyusun kondisi dari rendah ke tinggi. Kalau `score >= 60` diletakkan
  pertama, setiap nilai lulus, termasuk 95, tertangkap dan semuanya mendapat D.
- Memakai `>` alih-alih `>=`. Nilai tepat 90 seharusnya A, bukan B.

## Tantangan — Terbesar dari tiga

**Soal.** Tiga angka, tanpa `max()`, tanpa loop. Cetak yang terbesar.

**Cara memikirkannya.** Bandingkan pasangan demi pasangan. `a >= b` dan
`a >= c` berarti `a` adalah yang terbesar, atau sama besar dengan yang
terbesar. Kalau itu gagal, yang terbesar adalah `b` atau `c`, dan satu
perbandingan lagi menentukannya. Karena cabangnya berupa satu rantai
`if`/`elif`/`else`, tepat satu `print` yang berjalan, bahkan ketika ada angka
yang sama.

**Solusi.**

```python
a = 7
b = 12
c = 12

if a >= b and a >= c:
    print(a)
elif b >= c:
    print(b)
else:
    print(c)
```

Output:

```text
12
```

Telusuri dengan `a = 7`, `b = 12`, `c = 12`:

- `a >= b`? `7 >= 12` bernilai False. Cabang pertama dilewati.
- `b >= c`? `12 >= 12` bernilai True. Mencetak `12`.

Untuk `a = 12`, `b = 12`, `c = 5`:

- `a >= b`? `12 >= 12` bernilai True.
- `a >= c`? `12 >= 5` bernilai True.
- Keduanya benar, jadi cetak `a`, yaitu `12`. Selesai.

**Kesalahan umum.**

- Menulis tiga pernyataan `if` terpisah alih-alih satu rantai
  `if`/`elif`/`else`:

  ```python
  if a >= b and a >= c:
      print(a)
  if b >= a and b >= c:
      print(b)
  if c >= a and c >= b:
      print(c)
  ```

  Setiap `if` diperiksa sendiri-sendiri, jadi ketika `b` dan `c` sama-sama
  `12`, program mencetak `12` dua kali.
- Hanya membandingkan dua angka, misalnya `if a >= b: print(a)`. Hasilnya
  salah setiap kali `c` yang terbesar.

## Selesai?

Bab berikutnya, **Boolean logic secara mendalam**, menggali apa yang
sebenarnya dilakukan `and`, `or`, dan `not`. Setelah itu datang **loop**, cara
untuk membuat program mengulang pekerjaan.
