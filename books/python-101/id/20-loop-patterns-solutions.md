# 20. Pola loop — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/20/homework/solutions/`.

## Soal 1 — Faktorial

**Soal.** Hitung `5!`, yaitu angka 1 sampai 5 dikalikan semuanya.

**Cara berpikir.** Akumulasi, tetapi dengan `*` alih-alih `+`. Mulai hasil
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

**Cara berpikir.** Pola penghitungan: penghitung mulai dari `0`, dan `if`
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

## Soal 3 — Kelipatan persekutuan pertama

**Soal.** Temukan angka pertama yang habis dibagi 6 dan juga habis dibagi 8.

**Cara berpikir.** Pola pencarian: mulai `first` dari `None`, periksa
setiap angka, simpan yang pertama cocok lalu `break`. Tesnya punya dua bagian
yang digabung dengan `and` (Bab 16): `i % 6 == 0` dan `i % 8 == 0`. Range-nya
hanya perlu cukup besar untuk mencapai jawabannya; 100 sudah lebih dari cukup,
karena `6 × 8` adalah 48.

**Solusi.**

```python
first = None
for i in range(1, 101):
    if i % 6 == 0 and i % 8 == 0:
        first = i
        break
print(first)
```

Output:

```text
24
```

`24` adalah `6 × 4` dan `8 × 3`. Kelipatan 6 di bawahnya (6, 12, 18) tidak
habis dibagi 8, dan kelipatan 8 di bawahnya (8, 16) tidak habis dibagi 6.

**Kesalahan umum.**

- Lupa `break`, sehingga loop terus berjalan dan `first` berakhir sebagai
  kecocokan terakhir, `96`, bukan yang pertama.
- Memakai `or` alih-alih `and`. Maka `6` sudah lolos, karena habis dibagi 6.
- Menjawab `48` karena itu `6 × 8`. Angka itu memang cocok, tetapi bukan
  yang pertama.

## Tantangan — Statistik lima angka yang diketik

**Soal.** Total, jumlah angka negatif, dan penanda nol, semuanya dari satu
loop atas lima angka yang diketik.

**Cara berpikir.** Tiga variabel, masing-masing diatur sebelum loop:
`total = 0` (akumulasi), `negatives = 0` (penghitungan), `has_zero = False`
(penanda). Loop-nya berjalan lima kali dengan `_`, seperti contoh angka
terbesar, dan membaca satu angka per putaran. Di dalam loop setiap pola
mendapat barisnya sendiri. Cetak ketiganya setelah loop.

**Solusi.**

```python
total = 0
negatives = 0
has_zero = False

for _ in range(5):
    n = int(input("Number: "))
    total = total + n
    if n < 0:
        negatives = negatives + 1
    if n == 0:
        has_zero = True

print("total", total)
print("negative", negatives)
print("any zero", has_zero)
```

Input:

```text
4
-2
0
-7
10
```

Output:

```text
Number: 4
Number: -2
Number: 0
Number: -7
Number: 10
total 5
negative 2
any zero True
```

`-2` dan `-7` negatif, dan `0` diketik, jadi penandanya `True`.

**Kesalahan umum.**

- Membaca angka-angkanya di satu loop lalu mengolahnya di loop kedua. Loop
  pertama hanya menyimpan `n` yang terakhir, jadi loop kedua tidak punya apa
  pun untuk diolah. Setiap angka harus dipakai di putaran yang membacanya.
- Memakai `elif n == 0` setelah `if n < 0`. Di sini kebetulan berhasil, karena
  sebuah angka tidak mungkin keduanya, tetapi kedua tes itu pertanyaan yang
  terpisah; dengan tes seperti `n % 2 == 0` di tempat kedua, `elif` akan
  melewati setiap angka genap yang negatif.
- Menulis `has_zero = False` di dalam loop. Angka bukan nol berikutnya akan
  mengatur ulang penandanya.

## Selesai?

Itulah akhir Bagian 4. Kamu bisa bercabang dengan `if`, bernalar tentang
kebenaran dengan `and`/`or`/`not`, mengulang dengan setiap jenis loop,
menyarangkan loop untuk grid, dan memilih pola loop yang tepat. Bagian 4 punya
**dua** mini-proyek untuk menyatukannya:
[Permainan Tebak Angka](project-03-number-guess.html), lalu
[Batu-Gunting-Kertas](project-03a-rock-paper-scissors.html).
