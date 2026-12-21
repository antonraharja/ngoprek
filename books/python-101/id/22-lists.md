# 22. List

Sampai sekarang setiap variabel menyimpan satu nilai. Sebuah game perlu
menyimpan banyak nilai bersama-sama: barang di dalam tas, musuh di
layar, skor tertinggi. Sebuah **list** menyimpan nilai sebanyak apa pun
dalam satu variabel, secara berurutan.

## Membuat list

Tulis nilai-nilainya di dalam kurung siku, dipisahkan koma:

```python
fruits = ["apple", "banana", "cherry"]
print(fruits)
print(len(fruits))
```

Output:

```text
['apple', 'banana', 'cherry']
3
```

Setiap nilai di dalam list disebut **item**. `len` memberikan jumlah
item, sama seperti `len` memberikan jumlah karakter sebuah string
(Bab 12). Sebuah list bisa berisi angka, string, `True` dan `False`,
atau campuran.

`[]` adalah **list kosong**, list yang belum punya item. `len([])`
bernilai `0`. Game sering dimulai dengan list kosong lalu mengisinya
selama program berjalan:

```python
inventory = []
```

## Posisi

Setiap item punya posisi, yaitu **index**-nya, dihitung dari `0`, sama
seperti karakter sebuah string di Bab 14:

```python
fruits = ["apple", "banana", "cherry"]
print(fruits[0])
print(fruits[1])
print(fruits[2])
print(fruits[-1])
```

Output:

```text
apple
banana
cherry
cherry
```

| Posisi | `0` | `1` | `2` |
|---|---|---|---|
| Item | `"apple"` | `"banana"` | `"cherry"` |
| Dari belakang | `-3` | `-2` | `-1` |

List dengan tiga item punya posisi `0`, `1` dan `2`. Posisi terakhir
selalu `len(fruits) - 1`, dan `fruits[-1]` adalah cara singkat menulis
item terakhir.

Membaca posisi yang tidak ada akan menghentikan program.
`exercises/22/04-index-error.py` membaca `fruits[3]`:

```python
fruits = ["apple", "banana", "cherry"]
print(fruits[3])
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/22/04-index-error.py", line 9, in <module>
    print(fruits[3])
          ~~~~~~^^^
IndexError: list index out of range
```

Di Windows, path-nya diawali `C:\Workspace\Python\`, dengan `\` di
antara folder. `index out of range` berarti posisinya melewati akhir
list (atau sebelum awal, untuk posisi negatif).

::: try-this
Jalankan `exercises/22/04-index-error.py` dan baca error-nya. Ganti `3`
dengan posisi item terakhir lalu jalankan lagi. Kemudian coba `-4`.
:::

## Mengganti item

Assign ke sebuah posisi untuk mengganti item di posisi itu:

```python
fruits = ["apple", "banana", "cherry"]
fruits[1] = "blueberry"
print(fruits)
```

Output:

```text
['apple', 'blueberry', 'cherry']
```

Panjang list tetap; hanya item di posisi `1` yang berubah. Inilah
bedanya dengan string atau tuple (Bab 21a): list bisa diubah setelah
dibuat.

## Loop pada list

Loop `for` menjalankan isinya sekali untuk setiap item, secara
berurutan. Variabel loop-nya berisi item saat ini:

```python
fruits = ["apple", "blueberry", "cherry"]
for fruit in fruits:
    print(fruit)
```

Output:

```text
apple
blueberry
cherry
```

Kalau kamu juga butuh posisinya, pakai `enumerate`. Di setiap putaran
ia memberikan sepasang nilai, posisi dan item, yang di-unpack oleh
loop ke dua variabel (unpacking ada di Bab 21a). Argumen kedua
menentukan angka pertama; `1` memberi penomoran untuk manusia:

```python
for number, fruit in enumerate(fruits, 1):
    print(f"{number}. {fruit}")
```

Output:

```text
1. apple
2. blueberry
3. cherry
```

Tanpa `1`, hitungan dimulai dari `0`.

::: try-this
Buka `exercises/22/01-list-loop.py` dan jalankan. Tambahkan buah keempat
di baris pertama lalu jalankan lagi. Panjang list dan kedua loop ikut
berubah tanpa perlu mengubah apa pun yang lain.
:::

## Menambah item

`.append(value)` menambahkan item di akhir:

```python
fruits = ["apple", "banana"]
fruits.append("cherry")
print(fruits)
```

Output:

```text
['apple', 'banana', 'cherry']
```

`.insert(position, value)` menaruh item di sebuah posisi dan menggeser
item-item mulai dari posisi itu satu tempat ke kanan:

```python
fruits.insert(0, "apricot")
print(fruits)
```

Output:

```text
['apricot', 'apple', 'banana', 'cherry']
```

`append` dan `insert` adalah **method**: fungsi yang menjadi milik
sebuah nilai dan dipanggil dengan titik setelah nilai itu, seperti
`.upper()` pada string di Bab 12. Method list mengubah list itu
sendiri.

## Menghapus item

Ada empat cara menghapus item. Pilih berdasarkan apa yang kamu tahu:
posisinya, atau nilainya.

| Kode | Menghapus | Mengembalikan |
|---|---|---|
| `fruits.pop()` | item terakhir | item yang dihapus |
| `fruits.pop(i)` | item di posisi `i` | item yang dihapus |
| `fruits.remove(value)` | item pertama yang sama dengan `value` | tidak ada |
| `del fruits[i]` | item di posisi `i` | tidak ada |

```python
fruits = ["apricot", "apple", "banana", "cherry", "date"]

last = fruits.pop()
print("Popped:", last)
print(fruits)

fruits.pop(0)
fruits.remove("banana")
print(fruits)

del fruits[0]
print(fruits)
```

Output:

```text
Popped: date
['apricot', 'apple', 'banana', 'cherry']
['apple', 'cherry']
['cherry']
```

Setelah sebuah item dihapus, item-item sesudahnya bergeser satu tempat
ke kiri, jadi posisinya berubah. `.remove` dengan nilai yang tidak ada
di list menghentikan program dengan
`ValueError: list.remove(x): x not in list`, dan `pop` atau `del`
dengan posisi yang tidak ada memberikan `IndexError`.

## Mengecek dengan `in`

`value in fruits` bernilai `True` kalau list punya item yang sama
dengan `value`. `not in` adalah kebalikannya. Ini `in` yang sama
seperti untuk string di Bab 14, dan juga case-sensitive:

```python
fruits = ["apple", "cherry"]
print("cherry" in fruits)
print("Cherry" in fruits)
print("banana" not in fruits)
```

Output:

```text
True
False
True
```

Cek dengan `in` sebelum `.remove`, maka `ValueError` tidak mungkin
terjadi:

```python
if "banana" in fruits:
    fruits.remove("banana")
```

::: try-this
Buka `exercises/22/02-insert-remove.py` dan jalankan. Sebelum setiap
`print`, tebak seperti apa isi list-nya. Lalu tambahkan baris yang
menghapus `"grape"` dan baca error-nya. Bungkus baris itu dengan
pengecekan `if ... in` supaya program berjalan sampai akhir.
:::

Bab 22a melanjutkan dengan total, slice, menggabungkan list menjadi
teks, dan apa yang terjadi ketika dua nama menunjuk ke list yang sama.

## Pekerjaan Rumah

::: homework
### Soal 1 — Game favorit

Buka `exercises/22/homework/01-favorite-games.py`. Buat list berisi
lima nama game. Dengan loop `for` pada `enumerate(games, 1)`, cetak
masing-masing sebagai `1. Minecraft`, `2. Roblox`, dan seterusnya.

### Soal 2 — Sisipkan dan hapus

Buka `exercises/22/homework/03-insert-remove.py`. Starter-nya berisi
list pendek. Cetak list-nya di awal dan setelah setiap langkah:

1. Append satu item baru.
2. Sisipkan item lain di posisi 0.
3. Hapus item terakhir dengan `.pop()`.
4. Hapus item di posisi 1.
5. Hapus `"cherry"` berdasarkan nilainya.

### Tantangan — Daftar tamu

Buka `exercises/22/homework/05-guest-list.py`. Starter-nya berisi list
nama yang minta datang ke sebuah pesta, dengan beberapa nama berulang,
dan list nama yang tidak diundang. Mulai dengan list kosong `guests`.
Lakukan loop pada daftar permintaan dan append setiap nama ke `guests`
hanya jika nama itu belum ada di `guests` dan tidak ada di list yang
tidak diundang. Cetak `guests`. Lalu satu tamu batal datang: hapus
`"Budi"` dengan `.remove`, lalu cetak list-nya dan panjangnya.
:::

Bingung atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](22-lists-solutions.html).
