# 18. Loop

**Loop** adalah sebuah blok kode yang berjalan berulang-ulang. Python punya
dua bentuk loop, `while` dan `for`, ditambah `break` untuk menghentikan loop
lebih awal dan `continue` untuk melewati satu putaran. Bab ini membahas
keempatnya, lalu memakainya untuk terus bertanya sampai pengguna mengetik
sesuatu yang valid.

## `while`: ulangi selama kondisinya benar

`while` memeriksa sebuah kondisi, menjalankan bloknya jika benar, lalu memeriksa
lagi, berulang sampai kondisinya salah.

```python
count = 10
while count > 0:
    print(count)
    count = count - 1
print("Blast off!")
```

Output:

```text
10
9
8
7
6
5
4
3
2
1
Blast off!
```

Urutan jalannya:

1. Periksa `count > 0`. `count` bernilai `10`, jadi True.
2. Cetak `10`, setel `count` menjadi `9`.
3. Kembali ke langkah 1. `count` bernilai `9`, masih True. Cetak, kurangi satu.
4. Ulangi sampai `count` bernilai `0`. Kondisinya sekarang False, loop
   berakhir, dan `print("Blast off!")` berjalan sekali.

::: try-this
Buka `exercises/18/02-while-countdown.py`. Buat hitung mundurnya mulai dari 5,
bukan 10, lalu buat program mencetak `Liftoff!` di akhir.
:::

## Menghentikan loop yang tidak pernah berakhir

Kalau tidak ada apa pun di dalam blok yang mengubah apa yang diuji kondisinya,
loop tidak pernah berakhir. Ini disebut **infinite loop**:

```python
count = 1
while count > 0:
    print(count)
    count = count + 1
```

`count` hanya naik, jadi `count > 0` tetap True. Angka-angkanya terus
bergulir tanpa akhir. Tekan **Ctrl + C** di terminal untuk menghentikan
program. Python mencetak di mana ia berada saat kamu menekan tombolnya:

Output:

```text
172037
172038
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/18/07-forever.py", line 9, in <module>
    print(count)
    ~~~~~^^^^^^^
KeyboardInterrupt
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di antara
folder. Angka terakhir dan baris yang ditunjukkan tergantung kapan kamu menekan
Ctrl + C. `KeyboardInterrupt` berarti "dihentikan dari keyboard"; itu bukan
bug di programmu.

::: try-this
Jalankan `exercises/18/07-forever.py`, biarkan berjalan sedetik, lalu tekan
Ctrl + C.
:::

## `for`: ulangi sejumlah kali yang sudah diketahui

Loop `for` adalah alat yang tepat ketika kamu tahu berapa kali harus mengulang.
Loop ini memakai `range()` untuk menghasilkan angka-angkanya:

```python
for lap in range(1, 4):
    print("Lap", lap)
print("Race over.")
```

Output:

```text
Lap 1
Lap 2
Lap 3
Race over.
```

`range(start, stop)` menghasilkan angka dari `start` sampai, tetapi **tidak
termasuk**, `stop`. Jadi `range(1, 4)` memberikan `1, 2, 3`. Untuk loop dari 1
sampai 10, tulis `range(1, 11)`.

### Variabel loop

`lap` adalah **variabel loop**. `for` mengisinya dengan angka berikutnya dari
range, menjalankan bloknya, dan mengulang sampai range-nya habis:

| Putaran | `lap` bernilai | Blok mencetak |
|---------|----------------|---------------|
| 1       | `1`            | `Lap 1`       |
| 2       | `2`            | `Lap 2`       |
| 3       | `3`            | `Lap 3`       |
| -       | range habis    | loop berakhir, `Race over.` tercetak |

Kamu tidak pernah menulis `lap = lap + 1`; `for` melakukan langkah itu untukmu.
Namanya bebas kamu pilih. `i` sering dipakai untuk penghitung biasa.

### `range(n)`: mulai dari nol

Dengan satu angka, `range(n)` mulai dari `0` dan berhenti sebelum `n`:

```python
for i in range(5):
    print(i)
```

Output:

```text
0
1
2
3
4
```

Itu lima angka, `0` sampai `4`. Pakai `range(n)` ketika kamu hanya perlu
"lakukan ini n kali".

### `_` untuk variabel loop yang tidak dipakai

Ketika bloknya tidak membutuhkan angkanya, beri nama variabel loop `_`
(garis bawah). Itu memberi tahu pembaca bahwa nilainya tidak dipakai:

```python
for _ in range(3):
    print("Hip hip hooray!")
```

Output:

```text
Hip hip hooray!
Hip hip hooray!
Hip hip hooray!
```

::: try-this
Buka `exercises/18/01-for-loop.py` dan jalankan. Buat balapannya 5 putaran.
Lalu ubah `range(5)` menjadi `range(2, 5)` dan tebak apa yang tercetak sebelum
kamu menjalankannya.
:::

### Langkah

Angka ketiga di `range()` adalah **langkah** (*step*): seberapa besar angkanya
berubah setiap putaran. Bawaannya `1`. Langkah yang lebih besar melompati
angka; langkah negatif menghitung mundur:

```python
for i in range(0, 101, 10):
    print(i, end=" ")
print()

for i in range(10, 0, -1):
    print(i, end=" ")
print()
```

Output:

```text
0 10 20 30 40 50 60 70 80 90 100 
10 9 8 7 6 5 4 3 2 1 
```

`print(i, end=" ")` (Bab 9) mencetak spasi setelah setiap angka, bukan pindah
baris. `print()` biasa mengakhiri barisnya. `range(10, 0, -1)` berhenti sebelum
`0`, jadi angka terakhirnya `1`.

Langkahnya harus bertanda benar: positif untuk naik, negatif untuk turun.
`range(10, 0)` memakai langkah bawaan `1`, yang menghitung naik, jadi
range-nya kosong dan bloknya tidak pernah berjalan.

::: try-this
Buka `exercises/18/04-step.py`. Ubah loop pertama agar menghitung per 5, dan
loop kedua agar menghitung mundur dari 20 per 2.
:::

### Total berjalan

Untuk menjumlahkan angka, simpan sebuah variabel di luar loop dan tambahkan
ke variabel itu di setiap putaran:

```python
total = 0
for level in range(1, 5):
    total = total + level * 10
print("Points after 4 levels:", total)
```

Output:

```text
Points after 4 levels: 100
```

`total` mulai dari `0` sebelum loop; setiap putaran menambahkan poin level
itu, `10`, `20`, `30`, dan `40`, jadi totalnya tumbuh menjadi `100`. Ini
disebut **total berjalan** (*running total*). Bab 20 memberinya nama bersama
tugas-tugas lain yang sering dikerjakan loop.

## `while True:` dengan `break`

`break` langsung mengakhiri loop dan lompat ke baris pertama setelahnya. Loop
`while True:` tidak pernah berhenti sendiri, jadi `break` adalah satu-satunya
jalan keluar:

```python
n = 1
while True:
    if n * n > 100:
        break
    n = n + 1
print("First number whose square is over 100 is", n)
```

Output:

```text
First number whose square is over 100 is 11
```

Pakai `while True:` ketika tempat berhentinya ada di tengah blok, bukan di
atas.

::: try-this
Buka `exercises/18/05-break.py`. Ubah `100` menjadi `1000` dan jalankan.
Apakah jawabannya sesuai dugaanmu?
:::

## `continue`: lewati sisa satu putaran

`break` mengakhiri seluruh loop. `continue` hanya mengakhiri putaran saat ini:
Python melewati sisa blok dan lanjut ke putaran berikutnya.

```python
for i in range(1, 11):
    if i % 2 == 0:
        continue
    print(i)
```

Output:

```text
1
3
5
7
9
```

Untuk `i` genap, `continue` melewati `print`. Loop-nya sendiri tetap berlanjut
sampai `10`.

::: try-this
Buka `exercises/18/06-continue.py`. Ubah agar yang dilewati adalah kelipatan 3,
bukan bilangan genap.
:::

## Bertanya sampai input-nya valid

Bab 13 menunjukkan bahwa `int()` menghentikan program dengan `ValueError`
ketika pengguna mengetik sesuatu yang bukan angka. Sebuah loop mengatasinya:
terus bertanya sampai jawabannya bisa dipakai, lalu `break`.

Tesnya memakai method string `.isdecimal()`. Method ini mengembalikan
`True` ketika string-nya tidak kosong dan setiap karakternya adalah digit
desimal, seperti `0` sampai `9`, yaitu persis yang diterima `int()`.
`"42".isdecimal()` bernilai `True`; `"abc"`, `""`, `"4.5"`, dan `"-3"`
semuanya memberikan `False`.

```python
while True:
    text = input("Pick a level (1-3): ").strip()
    if text.isdecimal():
        level = int(text)
        if level >= 1 and level <= 3:
            break
    print("Please type 1, 2 or 3.")

print("Starting level", level)
```

Input:

```text
abc
7
2
```

Output:

```text
Pick a level (1-3): abc
Please type 1, 2 or 3.
Pick a level (1-3): 7
Please type 1, 2 or 3.
Pick a level (1-3): 2
Starting level 2
```

`int(text)` hanya berjalan setelah `.isdecimal()` menjawab ya, jadi tidak bisa
gagal. `break` hanya tercapai untuk angka 1 sampai 3; setiap jawaban lain
jatuh ke `print` dan loop bertanya lagi.

::: try-this
Buka `exercises/18/03-ask-until-valid.py` dan jalankan. Ketik sebuah kata,
angka negatif, dan angka desimal sebelum level yang valid. Lalu ubah agar
menerima level 1 sampai 5.
:::

## Pekerjaan Rumah

::: homework
### Soal 1 — Hitung sampai 20

Buka `exercises/18/homework/01-count-to-20.py`. Gunakan loop `while` untuk
mencetak 1 sampai 20, masing-masing di barisnya sendiri.

### Soal 2 — Tabel perkalian 7

Buka `exercises/18/homework/02-mult-table-7.py`. Gunakan loop `for` dengan
`range()` untuk mencetak tabel perkalian 7, dari `7 * 1` sampai `7 * 12`,
dalam bentuk ini:

```text
7 * 1 = 7
7 * 2 = 14
...
7 * 12 = 84
```

### Soal 3 — Berhenti di ambang batas

Buka `exercises/18/homework/03-stop-at-threshold.py`. Loop mulai dari 1,
tambahkan setiap angka ke total berjalan. Berhenti begitu totalnya melebihi
100, lalu cetak nilai penghitung dan total pada saat itu.

### Tantangan — Jumlah 1..N

Buka `exercises/18/homework/04-sum-1-to-n.py`. Minta sebuah bilangan bulat
positif `n`. Hitung `1 + 2 + 3 + ... + n` dengan loop `for` dan total
berjalan. Lalu cetak hasil rumus `n * (n + 1) // 2` di baris berikutnya; keduanya
harus sama. Dengan `n` = 10:

Input:

```text
10
```

Output:

```text
Enter a positive whole number n: 10
Sum from 1 to 10 is 55
Formula gives 55
```
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](18-loops-solutions.html).
