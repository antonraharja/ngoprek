# 18. Loop — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/18/homework/solutions/`.

## Soal 1 — Hitung sampai 20

**Soal.** Cetak 1 sampai 20 dengan loop `while`.

**Cara memikirkannya.** Loop `while` membutuhkan nilai awal, kondisi berhenti,
dan pembaruan. Mulai dari 1, lanjutkan selama angkanya paling besar 20,
tambahkan 1 setiap putaran.

**Solusi.**

```python
i = 1
while i <= 20:
    print(i)
    i = i + 1
```

Output di bawah ini tidak menampilkan baris 4 sampai 18.

Output:

```text
1
2
3
...
19
20
```

**Kesalahan umum.**

- Lupa `i = i + 1`. Kondisinya tetap True selamanya, jadi loop tidak pernah
  berakhir. Tekan Ctrl + C untuk menghentikannya.
- Memakai `i < 20`, lalu 20 terlewat. `<=` menyertakan titik akhirnya.

## Soal 2 — Tabel perkalian 7

**Soal.** Cetak `7 * i = hasil` untuk `i` dari 1 sampai 12.

**Cara memikirkannya.** Loop `for` dengan `range(1, 13)`. Setiap putaran
mencetak satu baris yang dibangun dari `i` dan `7 * i`.

**Solusi.**

```python
for i in range(1, 13):
    print(f"7 * {i} = {7 * i}")
```

Output:

```text
7 * 1 = 7
7 * 2 = 14
7 * 3 = 21
7 * 4 = 28
7 * 5 = 35
7 * 6 = 42
7 * 7 = 49
7 * 8 = 56
7 * 9 = 63
7 * 10 = 70
7 * 11 = 77
7 * 12 = 84
```

**Kesalahan umum.**

- Menulis `range(1, 12)`. Itu berhenti di 11 dan baris terakhir terlewat.
  `range(start, stop)` tidak menyertakan `stop`, jadi pakai `range(1, 13)`
  untuk mencapai 12.
- Tertukar antara `7 * i` (hasilnya) dan `i` (penghitungnya).

## Soal 3 — Berhenti di ambang batas

**Soal.** Tambahkan 1, 2, 3, ... ke sebuah total. Berhenti begitu totalnya
melebihi 100. Cetak penghitung dan totalnya.

**Cara memikirkannya.** Dua variabel: penghitung yang bertambah 1 setiap
putaran, dan total yang bertambah sebesar penghitung. Tes berhentinya,
`total > 100`, ada di tengah blok, tepat setelah total berubah. Jadi bentuknya
`if ... break` di dalam `while True:`.

**Solusi.**

```python
i = 1
total = 0

while True:
    total = total + i
    if total > 100:
        break
    i = i + 1

print("Stopped at i =", i, "with total =", total)
```

Output:

```text
Stopped at i = 14 with total = 105
```

`1 + 2 + ... + 13` bernilai 91, masih belum lebih dari 100. Menambahkan 14
memberikan 105, total pertama yang lebih dari 100.

**Kesalahan umum.**

- Menulis `i = i + 1` *sebelum* menambah `total`. Yang ditambahkan jadi `i`
  *berikutnya*, bukan yang sekarang, sehingga angka 1 terlewat.
- Meletakkan `break` setelah `i = i + 1`. Maka `i` yang tercetak adalah 15,
  satu lebih dari angka yang membuat totalnya melewati 100.

## Tantangan — Jumlah 1..N

**Soal.** Baca `n`, jumlahkan 1..n dengan loop `for`, bandingkan dengan rumus
`n * (n + 1) // 2`.

**Cara memikirkannya.** Loop `for` di atas `range(1, n + 1)` menambahkan
setiap angka ke sebuah total. Rumus untuk jumlah `n` bilangan bulat pertama
adalah `n * (n + 1) // 2`. Cetak keduanya dan periksa apakah sama.

**Solusi.**

```python
n = int(input("Enter a positive whole number n: "))

total = 0
for i in range(1, n + 1):
    total = total + i

print(f"Sum from 1 to {n} is {total}")
print("Formula gives", n * (n + 1) // 2)
```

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

`n * (n + 1)` selalu genap, jadi floor division `//` (Bab 13) memberikan
bilangan bulat tanpa ada yang terbuang. Dengan `/`, baris kedua akan
menampilkan `55.0`.

**Kesalahan umum.**

- Menulis `range(1, n)`. Itu berhenti di `n - 1` dan jawabannya salah. Pakai
  `range(1, n + 1)` untuk menyertakan `n`.
- Lupa menyetel `total` ke `0` sebelum loop.
- Menulis rumusnya sebagai `n * n + 1 // 2`. Urutan operasi berpengaruh: tanda
  kurung di sekitar `(n + 1)` diperlukan.

## Selesai?

Sekarang kamu bisa mengulang pekerjaan dengan `while` dan `for`, berhenti
dengan `break`, melewati putaran dengan `continue`, dan terus bertanya sampai
input-nya valid. Berikutnya, **Nested loop** menaruh loop di dalam loop untuk
membuat grid, dan **Pola loop** menamai pekerjaan yang paling sering dilakukan
loop. Lalu dua mini-proyek Bagian 4,
[Permainan Tebak Angka](project-03-number-guess.html) dan
[Batu-Gunting-Kertas](project-03a-rock-paper-scissors.html), menggabungkan
keputusan dan pengulangan.
