# 04. Menelusuri program secara manual

Ada dua cara untuk mengetahui apa yang dilakukan suatu program. Jalankan dan amati, atau
*jadilah komputer*: baca baris demi baris, berurutan, dan kerjakan setiap
baris di atas kertas. Keterampilan kedua itulah yang disebut **menelusuri (tracing)**,
hal paling berguna di bagian buku ini. Programmer yang bisa menelusuri kode bisa membacanya,
memprediksinya, dan menemukan bug — tanpa pernah menekan run.

## Menjadi komputer, perlahan-lahan

Di Bab 1 kamu belajar bahwa komputer melakukan persis apa yang diperintahkan,
berurutan, dari atas ke bawah. Menelusuri adalah pekerjaan yang sama, dikerjakan dengan tangan. Baris demi
baris. Jangan melompat ke depan. Jangan berasumsi. Ketika sebuah baris mengubah sebuah nilai, coret
nilai lama dan tulis yang baru.

Program menyimpan nilai di bawah sebuah nama. Nama yang menyimpan nilai,
misalnya `score` yang menyimpan 72, adalah sebuah **variabel**: nilainya
bisa berubah-ubah selama program berjalan. Yang membuat penelusuran dapat
diandalkan adalah **tabel penelusuran (trace table)**: kisi dengan satu kolom per
variabel dan satu baris untuk setiap perubahan. Kamu mengisinya saat
membaca.

## Contoh penelusuran

Berikut adalah program pendek. Jangan jalankan. Baca baris demi baris sambil mengisi
tabel.

```python
a = 5
b = 3
total = a + b
a = a + 1
print(total)
print(a)
```

Sebuah baris assignment seperti `x = ...` membuat nama dan memasukkan nilai ke dalamnya,
atau memperbarui nilai yang sudah ada. Tabelnya, baris demi baris:

| Baris             | a | b | total |
|-------------------|---|---|-------|
| `a = 5`           | 5 |   |       |
| `b = 3`           | 5 | 3 |       |
| `total = a + b`   | 5 | 3 | 8     |
| `a = a + 1`       | 6 | 3 | 8     |

`print(...)` menampilkan nilai di dalam kurung ke layar, satu baris
untuk setiap `print`. Pada `print(total)`, tabel mengatakan `total`
adalah 8. Pada `print(a)`, ia mengatakan `a` adalah 6. Jadi program
mencetak ini.

Output:

```text
8
6
```

Jebakannya: `total` dihitung **sekali**, pada baris ketiga, ketika `a`
masih 5. Mengubah `a` setelahnya **tidak** mengulang `total`. Tabel
membuat itu jelas — `total` tidak pernah berubah setelah baris yang menyetelnya.
Penelusuran mengungkap ini; menebak menyembunyikannya.

## Menelusuri loop

Loop menjalankan baris yang sama beberapa kali, jadi tabel mendapat beberapa baris
untuk satu variabel. Telusuri ini:

```python
n = 4
result = 1
for i in range(1, n + 1):
    result = result * i
print(result)
```

`for i in range(1, n + 1):` mengulang baris yang menjorok di bawahnya
satu kali untuk setiap angka dalam range, dengan menaruh angka itu di
`i` lebih dulu. `range(a, b)` menghitung dari `a` sampai, tapi **tidak
termasuk**, `b`. Ia berhenti *sebelum* `b`. Di sini `n` adalah 4, jadi
`range(1, n + 1)` adalah `range(1, 5)`: angka 1, 2, 3, 4, dan bukan 5.
Itulah sebabnya kodenya menulis `n + 1`: agar `n` sendiri ikut terhitung.

Jadi loop berjalan dengan `i` sebagai 1, lalu 2, 3, 4. Setiap kali, tubuh
mengalikan `result` dengan `i` saat ini (`*` berarti kali):

| Putaran (`i`) | result sebelum | result sesudah |
|---------------|----------------|----------------|
| 1             | 1              | 1              |
| 2             | 1              | 2              |
| 3             | 2              | 6              |
| 4             | 6              | 24             |

Setelah loop, `result` adalah 24, jadi program mencetak `24`. (Kamu baru saja
menelusuri 1×2×3×4. Jawaban itu punya nama — "4 faktorial" — tapi kamu tidak
perlu tahu itu untuk menelusurinya.)

## Menelusuri keputusan

Untuk sebuah `if`, kamu tidak mengisi tabel — kamu mengikuti satu jalur yang
pertanyaannya benar. `if` mengajukan pertanyaan; baris yang menjorok
di bawahnya hanya berjalan kalau jawabannya ya. Teks di dalam tanda
kutip, seperti `"A"`, dicetak apa adanya. Ada tiga kata baru lagi di sini:

- `>=` berarti *lebih besar dari atau sama dengan*, atau *setidaknya*.
  `score >= 90` bertanya "apakah `score` setidaknya 90?".
- `elif` adalah singkatan dari *else if*. Pertanyaannya hanya diajukan
  ketika setiap pertanyaan di atasnya dijawab tidak.
- `else` mengambil sisanya: ia berjalan ketika setiap pertanyaan di
  atasnya dijawab tidak.

Telusuri ini dengan `score` 72:

```python
score = 72
if score >= 90:
    print("A")
elif score >= 70:
    print("B")
else:
    print("C")
```

Bacakan dengan suara keras: *apakah 72 setidaknya 90? Tidak, lewati. Apakah 72 setidaknya 70? Ya —
cetak `B`, lewati sisanya.* Keluarannya adalah `B`. Hanya cabang pertama yang benar
yang berjalan; sisanya tidak pernah dilihat.

::: try-this
Di atas kertas, ubah baris pertama dari contoh loop menjadi `n = 5`.
Tambahkan satu baris lagi ke tabel penelusuran dan hitung nilai yang dicetak sekarang.
(Kamu seharusnya mendapatkan angka lima kali lebih besar dari sebelumnya.)
:::

## Mengapa perlu menelusuri?

- **Penelusuran menemukan bug sebelum program dijalankan.** Sebagian besar bug adalah baris yang melakukan
  sesuatu yang sedikit berbeda dari yang kamu bayangkan. Menelusuri memaksamu
  membaca apa yang sebenarnya dikatakan setiap baris.
- **Penelusuran membantumu membaca kode orang lain.** Sebentar lagi kamu akan membaca contoh Python
  dari internet. Dengan menelusurinya kamu benar-benar memahaminya, bukan sekadar berharap.
- **Penelusuran membuatmu melambat di bagian yang penting.** Tabel penelusuran membosankan untuk
  diisi, dan itulah intinya — rasa bosan itu tanda otakmu menolak melewati
  baris yang sulit.

## Pekerjaan Rumah

Kertas lagi. Tidak ada komputer. Untuk setiap soal, buat tabel penelusuran (atau
ikuti cabangnya) dan tuliskan keluaran akhir. Tulis jawabanmu dulu.
Periksa nanti, saat kamu sudah bisa menjalankan kode (mulai Bab 7).

::: homework
### Soal 1 — Jumlah hitungan mundur

Telusuri program ini dan tuliskan nilai yang dicetak.

```python
s = 0
for i in range(5, 0, -1):
    s = s + i
print(s)
```

(Petunjuk: angka ketiga dalam `range(5, 0, -1)` adalah langkahnya, jadi
loop menghitung *mundur* — `i` adalah 5, lalu 4, 3, 2, 1. Ia berhenti
sebelum 0.)

### Soal 2 — Membangun string

Telusuri ini dan tuliskan persis apa yang dicetak.

```python
word = "ha"
out = ""
for i in range(3):
    out = out + word
print(out)
```

`+` menggabungkan dua potong teks. `out` dimulai kosong: `""` adalah
teks tanpa isi. `range(3)`, dengan satu angka, mulai dari 0 dan berhenti
sebelum 3, jadi `i` adalah 0, lalu 1, lalu 2: tiga putaran.

### Soal 3 — Pertukaran

Telusuri ini dengan tabel tiga kolom untuk `a`, `b`, dan `temp`. Tuliskan
baris keluaran akhir. `print(a, b)` mencetak kedua nilai dalam satu
baris, dengan spasi di antaranya.

```python
a = 2
b = 7
temp = a
a = b
b = temp
print(a, b)
```

Jelaskan dalam satu kalimat pekerjaan apa yang dilakukan variabel `temp`.

### Tantangan — Temukan kejutannya

Telusuri ini dan tuliskan nilai yang dicetak. Kerjakan perlahan dan
percayai tabelnya: ada dua nama yang berubah lebih dari sekali.

```python
price = 100
discount = 20
price = price - discount
discount = discount + 10
price = price - discount
print(price)
```

Kemudian tuliskan satu kalimat yang menyebutkan nilai `discount` mana
yang dipakai pengurangan kedua, dan mengapa.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](04-tracing-by-hand-solutions.html).
