# 20. Pola loop — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/20/homework/solutions/`.

## Soal 1 — Faktorial

**Soal.** Hitung `5!`, yaitu angka 1 sampai 5 dikalikan semuanya.

**Cara memikirkannya.** Akumulasi, tetapi dengan `*` alih-alih `+`. Mulai hasil
kalinya dari `1`. Kalau mulai dari `0`, jawabannya `0`, karena apa pun dikali
nol hasilnya nol.

**Solusi.**

```python
product = 1
for i in range(1, 6):
    product = product * i
print(product)
```

Output:

```text
120
```

`1 × 2 × 3 × 4 × 5` adalah 120.

**Kesalahan umum.**

- Mulai dengan `product = 0`. Setiap perkalian lalu menghasilkan `0`.
- Menulis `range(1, 5)`. Itu berhenti di 4 dan mencetak `24`, yaitu `4!`.

## Soal 2 — Hitung kelipatan

**Soal.** Hitung angka dari 1 sampai 50 yang habis dibagi 7.

**Cara memikirkannya.** Pola penghitungan: penghitung mulai dari `0`, dan `if`
di dalam loop yang menambah satu ketika `i % 7 == 0` (sisa pembagian dengan 7
adalah nol).

**Solusi.**

```python
hits = 0
for i in range(1, 51):
    if i % 7 == 0:
        hits = hits + 1
print(hits)
```

Output:

```text
7
```

Ketujuh angka itu adalah 7, 14, 21, 28, 35, 42, dan 49.

**Kesalahan umum.**

- Menjorokkan `print(hits)` ke dalam loop. Penghitungnya lalu tercetak di setiap
  putaran, 50 baris alih-alih satu.

## Soal 3 — Kuadrat besar pertama

**Soal.** Temukan angka pertama yang kuadratnya di atas 200.

**Cara memikirkannya.** Pola pencarian: mulai `first` dari `None`, periksa
setiap angka, simpan kecocokan pertama, lalu `break`. Range-nya cukup besar
untuk mencapai jawabannya saja; 100 sudah lebih dari cukup.

**Solusi.**

```python
first = None
for i in range(1, 101):
    if i * i > 200:
        first = i
        break
print(first)
```

Output:

```text
15
```

`14 × 14` adalah 196, `15 × 15` adalah 225.

**Kesalahan umum.**

- Lupa `break`, sehingga loop terus berjalan dan `first` berakhir sebagai
  kecocokan terakhir, `100`, bukan yang pertama.

## Tantangan — Statistik range dalam satu loop

**Soal.** Total, jumlah bilangan genap, dan penanda habis-dibagi-9 dari satu
loop.

**Cara memikirkannya.** Tiga variabel, masing-masing disetel sebelum loop:
`total = 0` (akumulasi), `evens = 0` (penghitungan), `has_nine = False`
(penanda). Di dalam loop, masing-masing mendapat barisnya sendiri. Cetak
ketiganya setelah loop.

**Solusi.**

```python
total = 0
evens = 0
has_nine = False

for i in range(1, 21):
    total = total + i
    if i % 2 == 0:
        evens = evens + 1
    if i % 9 == 0:
        has_nine = True

print("total", total)
print("evens", evens)
print("divisible by 9", has_nine)
```

Output:

```text
total 210
evens 10
divisible by 9 True
```

9 dan 18 ada di range itu, jadi penandanya `True`.

**Kesalahan umum.**

- Menulis tiga loop terpisah di atas range yang sama. Satu loop mengerjakan
  ketiga tugas; itulah gunanya mengenali pola.
- Memakai `elif` untuk tes kedua. Maka angka genap tidak pernah sampai ke
  pemeriksaan habis-dibagi-9. Di sini 9 ganjil, jadi jawabannya kebetulan
  benar, tetapi ubah tesnya menjadi `i % 6 == 0` dan penandanya tetap `False`,
  karena 6, 12, dan 18 semuanya genap. Kedua tes adalah pertanyaan terpisah,
  jadi masing-masing butuh `if` sendiri.

## Selesai?

Itulah akhir Bagian 4. Kamu bisa bercabang dengan `if`, bernalar tentang
kebenaran dengan `and`/`or`/`not`, mengulang dengan setiap jenis loop,
menyarangkan loop untuk grid, dan memilih pola loop yang tepat. Bagian 4 punya
**dua** mini-proyek untuk menyatukannya:
[Permainan Tebak Angka](project-03-number-guess.html), lalu
[Batu-Gunting-Kertas](project-03a-rock-paper-scissors.html).
