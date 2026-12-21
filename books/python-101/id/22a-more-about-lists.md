# 22a. Lebih lanjut tentang list

Halaman ini melanjutkan Bab 22. Isinya: total, slice, menggabungkan
list menjadi satu string, dan apa yang terjadi ketika dua nama menunjuk
ke list yang sama.

## Total: `len`, `min`, `max`, `sum`

Bab 13 memakai `min(a, b)` dan `max(a, b)` untuk dua angka. Keduanya
juga bisa menerima satu list utuh, dan `sum` menjumlahkan semua angka
di dalam list:

```python
scores = [12, 7, 24, 9, 30]

print("Scores: ", len(scores))
print("Lowest: ", min(scores))
print("Highest:", max(scores))
print("Total:  ", sum(scores))
print("Average:", sum(scores) / len(scores))
```

Output:

```text
Scores:  5
Lowest:  7
Highest: 30
Total:   82
Average: 16.4
```

`sum` hanya bekerja untuk angka. `min` dan `max` juga bekerja pada list
berisi string, dan membandingkannya menurut urutan abjad. Pada list
kosong, `min` dan `max` berhenti dengan `ValueError`, dan `sum([])`
bernilai `0`.

Fungsi-fungsi ini mengerjakan dalam satu panggilan apa yang dikerjakan
pola loop di Bab 20 secara manual. Menulis loop sendiri tetap perlu
dikuasai: dengan cara itulah kamu mencari hal yang tidak ditangani
fungsi-fungsi ini, misalnya nama terpanjang.

::: try-this
Buka `exercises/22/05-min-max-sum.py` dan jalankan. Tambahkan dua skor
lagi ke list-nya lalu jalankan lagi. Kemudian tambahkan baris yang
mencetak selisih skor tertinggi dengan skor terendah.
:::

## Slice

Slice mengambil sepotong list, dengan cara yang sama seperti slice
pada string di Bab 14. `letters[start:stop]` dimulai di index `start`
dan berhenti sebelum index `stop`:

```python
letters = ["a", "b", "c", "d", "e"]

print(letters[1:3])
print(letters[:2])
print(letters[2:])
print(letters[-2:])
```

Output:

```text
['b', 'c']
['a', 'b']
['c', 'd', 'e']
['d', 'e']
```

Slice adalah list baru. List yang di-slice tidak berubah.

Dua slice yang sering dipakai:

- `letters[:]` tidak menulis start maupun stop, jadi hasilnya seluruh
  list: list baru dengan item yang sama. Ini salah satu cara menyalin
  list (lihat di bawah).
- `letters[::-1]` adalah seluruh list dari belakang ke depan. Slice
  bisa menerima angka ketiga, yaitu **step**, seperti `range` di
  Bab 18. Step `-1` berjalan dari akhir ke awal.

```python
print(letters[::-1])
```

Output:

```text
['e', 'd', 'c', 'b', 'a']
```

## Menggabungkan list menjadi satu string

`.join` adalah method string yang menyatukan item-item sebuah list
menjadi satu string. Kamu memanggilnya pada teks yang diletakkan *di
antara* item-item itu:

```python
letters = ["a", "b", "c", "d", "e"]

print(", ".join(letters))
print(" - ".join(letters))
print("".join(letters))
```

Output:

```text
a, b, c, d, e
a - b - c - d - e
abcde
```

Setiap item harus berupa string. `", ".join([7, 12])` berhenti dengan
`TypeError: sequence item 0: expected str instance, int found`.
Bab 24 menunjukkan cara singkat mengubah list angka menjadi list
string terlebih dahulu.

`.join` adalah kebalikan `.split` dari Bab 14: `split` memotong string
menjadi list, `join` menyatukan list menjadi string.

::: try-this
Buka `exercises/22/06-slice-join.py` dan jalankan. Tambahkan slice yang
menghasilkan `['b', 'c', 'd']`, dan ubah baris terakhir supaya
huruf-hurufnya digabung dengan `+` di antaranya.
:::

## Dua nama, satu list

Meng-assign sebuah list ke variabel lain tidak menyalinnya. Kedua nama
itu lalu menunjuk ke list yang **sama**:

```python
a = [1, 2, 3]
b = a
b[0] = 99
print(a)
```

Output:

```text
[99, 2, 3]
```

Perubahan lewat `b` terlihat di `a`, karena list-nya hanya ada satu.
Dua nama untuk satu nilai disebut **alias**. Pada angka dan string kamu
tidak pernah menyadarinya, karena keduanya tidak bisa diubah di
tempat; list bisa.

Untuk mendapatkan list kedua yang terpisah, salin dengan `.copy()`
atau dengan slice `a[:]`:

```python
c = a.copy()
c[0] = 0
print(a)
print(c)
```

Output:

```text
[99, 2, 3]
[0, 2, 3]
```

Hal yang sama terjadi ketika kamu memberikan list ke sebuah fungsi.
Parameternya adalah nama lain untuk list milik si pemanggil, jadi
fungsi yang mengubah list itu juga mengubah list si pemanggil:

```python
def add_bonus(scores):
    scores.append(100)

my_scores = [10, 20]
add_bonus(my_scores)
print(my_scores)
```

Output:

```text
[10, 20, 100]
```

Sering kali ini memang yang kamu mau: fungsi `pick_up(inventory, item)`
yang menambahkan item ke inventory pemain. Kalau sebuah fungsi tidak
boleh mengubah list-nya, buat list baru di dalam fungsi lalu kembalikan
list itu, atau kerjakan pada salinannya.

::: try-this
Buka `exercises/22/03-reference.py` dan jalankan. Ganti `b = a` menjadi
`b = a[:]` lalu jalankan lagi: apa yang sekarang dicetak oleh `print`
pertama? Lalu tulis fungsi `clear_last(lst)` yang memanggil
`lst.pop()`, panggil fungsi itu pada `my_scores`, lalu cetak
`my_scores`.
:::

## Pekerjaan Rumah

::: homework
### Soal 1 — Jumlahkan list

Buka `exercises/22/homework/02-sum-list.py`. Jumlahkan angka-angka di
`scores` dengan loop `for` dan total berjalan, lalu cetak
`Total: <sum>`. Kemudian cetak `sum(scores)`, `min(scores)` dan
`max(scores)` untuk mengecek loop-mu.

### Soal 2 — Slice

Buka `exercises/22/homework/06-slices.py`. Dengan slice dari list
`levels`, cetak tiga level pertama, dua level terakhir, semua level
kecuali yang pertama dan terakhir, dan semua level dalam urutan
terbalik. Lalu cetak semua level dalam satu baris, digabung dengan
`" > "`.

### Tantangan — Membalik list

Buka `exercises/22/homework/04-reverse.py`. Definisikan fungsi
`reverse(lst)` yang mengembalikan list *baru* dengan item dalam urutan
terbalik, dibangun dengan loop (bukan dengan `[::-1]`). List aslinya
tidak boleh berubah. Cetak list asli, list yang sudah dibalik, lalu
list asli sekali lagi. Akhiri dengan mencetak list aslimu yang
di-slice dengan `[::-1]` untuk mengecek jawabanmu.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](22a-more-about-lists-solutions.html).
Setelah itu, lanjutkan ke [Bab 23 — Dictionary](23-dictionaries.html).
