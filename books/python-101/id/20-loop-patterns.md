# 20. Pola loop

Sebagian besar loop di buku ini berbentuk salah satu dari empat pola. Kenali namanya dan kamu
tidak perlu lagi menciptakan setiap loop dari nol; kamu tinggal memilih yang
cocok. Keempatnya adalah **akumulasi**, **penghitungan**, **pencarian**, dan
**penanda**, masing-masing mengerjakan satu tugas kecil. Contoh-contohnya
memakai loop di atas sebuah range angka, tetapi polanya berlaku untuk apa pun
yang bisa di-loop.

## 1. Akumulasi: membangun sebuah hasil

Simpan sebuah variabel dan ubah nilainya di setiap putaran loop. Total berjalan
adalah contoh klasiknya:

```python
total = 0
for i in range(1, 11):
    total = total + i
print(total)
```

Output:

```text
55
```

Bentuknya selalu: setel nilai awal *sebelum* loop, perbarui *di dalam*, pakai
*setelahnya*. Bentuk yang sama membangun string (mulai dengan `""`, tambahkan
satu potong setiap putaran) dan mengalikan (mulai dengan `1`).

### Menyimpan yang terbesar

Mencari nilai terbesar juga termasuk akumulasi: alih-alih menjumlahkan, simpan
angka terbesar yang sudah terlihat. Program ini membaca lima angka:

```python
biggest = None
for _ in range(5):
    n = int(input("Number: "))
    if biggest is None or n > biggest:
        biggest = n
print("Largest:", biggest)
```

Input:

```text
4
-2
17
9
12
```

Output:

```text
Number: 4
Number: -2
Number: 17
Number: 9
Number: 12
Largest: 17
```

`biggest` dimulai sebagai `None` (Bab 17), artinya "belum ada angka yang
terlihat", jadi angka pertama selalu menjadi `biggest`. Kalau dimulai dari `0`,
jawabannya salah ketika semua angka yang diketik negatif. Variabel loop-nya `_`
karena bloknya tidak memakainya (Bab 18).

Tes `biggest is None or n > biggest` bergantung pada `or` yang melewati sisi
keduanya (Bab 17). Pada putaran pertama `biggest is None` bernilai True, jadi
`n > biggest` tidak pernah dijalankan. Itu penting: Python tidak bisa
membandingkan angka dengan `None`, dan `n > None` menghentikan program dengan
`TypeError: '>' not supported between instances of 'int' and 'NoneType'`.

::: try-this
Buka `exercises/20/02-max.py`. Jalankan dengan lima angka negatif. Lalu ubah
agar yang disimpan adalah angka *terkecil*.
:::

## 2. Penghitungan: berapa yang cocok?

Penghitung adalah akumulator yang naik satu, tetapi hanya ketika sebuah tes
lolos. "Berapa banyak angka dari 1 sampai 30 yang habis dibagi 3?"

```python
hits = 0
for i in range(1, 31):
    if i % 3 == 0:
        hits = hits + 1
print(hits)
```

Output:

```text
10
```

`if` di dalam loop adalah tesnya; `hits = hits + 1` adalah hitungannya.

## 3. Pencarian: temukan kecocokan pertama dan berhenti

Ketika kamu hanya butuh nilai *pertama* yang cocok, `break` keluar begitu
menemukannya; tidak ada gunanya melanjutkan:

```python
first = None
for i in range(1, 101):
    if i * i > 50:
        first = i
        break
print(first)
```

Output:

```text
8
```

`7 × 7` adalah 49, `8 × 8` adalah 64, kuadrat pertama di atas 50. `first`
dimulai sebagai `None`. Kalau tidak ada yang cocok, nilainya tetap `None`,
jawaban "tidak ditemukan" yang bisa kamu uji dengan `if first is None:`.

## 4. Penanda: apakah *ada* putaran yang cocok?

Kadang kamu ingin jawaban ya atau tidak, bukan nilainya: "apakah ada angka dari
1 sampai 20 yang habis dibagi 7?" Simpan sebuah boolean yang dimulai `False`
dan berubah menjadi `True` begitu kamu melihat kecocokan:

```python
found = False
for i in range(1, 21):
    if i % 7 == 0:
        found = True
print(found)
```

Output:

```text
True
```

7 dan 14 ada di range itu. Begitu `found` bernilai `True`, jawabannya tidak
bisa berubah lagi, jadi `break` setelahnya menghemat putaran yang tersisa;
maka pola penanda ini menjadi pencarian. Penanda dan
pencarian bersaudara dekat.

::: try-this
Buka `exercises/20/01-patterns.py`. Program itu mengakumulasi jumlah 1 sampai
20. Tambahkan pola penghitungan di bawahnya untuk mencetak berapa banyak angka
di range itu yang habis dibagi 3.
:::

Untuk melewati sebagian nilai di dalam pola mana pun, `continue` (Bab 18)
lompat ke putaran berikutnya.

## Mencampur pola-pola

Program sungguhan menggabungkan pola-pola ini. Satu loop bisa
**mengakumulasi** total, **menghitung** berapa yang memenuhi aturan, dan
**menandai** apakah sesuatu yang istimewa muncul, sekaligus:

```python
total = 0
evens = 0
has_multiple_of_5 = False

for i in range(1, 11):
    total = total + i                        # accumulate
    if i % 2 == 0:
        evens = evens + 1                    # count
    if i % 5 == 0:
        has_multiple_of_5 = True             # flag

print("total", total)
print("evens", evens)
print("multiple of 5?", has_multiple_of_5)
```

Output:

```text
total 55
evens 5
multiple of 5? True
```

Satu loop, tiga pola, tiga jawaban.

## Pekerjaan Rumah

File pekerjaan rumah ada di `exercises/20/homework/`.

::: homework
### Soal 1 — Faktorial

Buka `exercises/20/homework/01-product.py`. **Faktorial** dari 5, ditulis
`5!`, adalah `1 × 2 × 3 × 4 × 5`. Dengan pola akumulasi, kalikan angka 1 sampai
5 dan cetak hasilnya. (Petunjuk: sebuah hasil kali dimulai dari `1`, bukan `0`,
karena apa pun dikali nol hasilnya nol.)

### Soal 2 — Hitung kelipatan

Buka `exercises/20/homework/02-count-multiples.py`. Dengan pola penghitungan,
cetak berapa banyak angka dari 1 sampai 50 yang habis dibagi 7.

### Soal 3 — Kelipatan persekutuan pertama

Buka `exercises/20/homework/03-first-big.py`. Gunakan pola pencarian untuk
menemukan dan mencetak angka pertama dari 1 ke atas yang habis dibagi 6 dan
juga habis dibagi 8, berhenti dengan `break`.

### Tantangan — Statistik lima angka yang diketik

Buka `exercises/20/homework/04-stats.py`. Baca lima bilangan bulat dengan
`int(input("Number: "))`. Dalam satu loop, hitung tiga hal: totalnya
(akumulasi), berapa yang negatif (penghitungan), dan apakah ada yang bernilai
`0` (penanda). Cetak ketiganya setelah loop:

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
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](20-loop-patterns-solutions.html).
