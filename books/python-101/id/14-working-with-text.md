# 14. Bekerja dengan teks

Bab 12 membahas menggabungkan, mengukur panjang, mengubah huruf
besar-kecil, mengulang, dan format. Bab ini melihat *ke dalam* string:
mengambil satu karakter atau sepotong teks, memeriksa apakah sebuah
teks ada di dalamnya, dan mengganti sebagiannya.

## Posisi di dalam string

Setiap karakter di dalam string punya nomor, yaitu **indeks**-nya.
Hitungannya mulai dari 0: indeks menyatakan berapa karakter yang ada
sebelum karakter itu. Karakter pertama tidak punya karakter sebelumnya,
jadi indeksnya 0. Python juga menghitung dari belakang dengan angka
negatif, di mana -1 adalah karakter terakhir.

Enam karakter `"dragon"` dan indeksnya:

```text
  d    r    a    g    o    n
  0    1    2    3    4    5
 -6   -5   -4   -3   -2   -1
```

String dengan 6 karakter punya indeks 0 sampai 5. Tidak ada indeks 6.

## Indexing: satu karakter

String diikuti indeks di dalam kurung siku memberi satu karakter:

```python
word = "dragon"
print(word[0])
print(word[-1])
```

Output:

```text
d
n
```

`word[0]` adalah karakter pertama dan `word[-1]` yang terakhir,
berapa pun panjang katanya.

Indeks yang melewati ujung string menghentikan program dengan
`IndexError`:

```python
word = "dragon"
print(word[6])
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/14/02-index-error.py", line 9, in <module>
    print(word[6])
          ~~~~^^^
IndexError: string index out of range
```

"Out of range" berarti indeks itu bukan salah satu posisi yang dimiliki
string-nya. Lihat diagramnya: indeks terakhir `"dragon"` adalah 5.

::: try-this
Jalankan `exercises/14/02-index-error.py`. Ubah indeksnya sampai
program mencetak `o` tanpa error. Lalu cari indeks negatif yang
mencetak `o` yang sama.
:::

## Slicing: sepotong string

**Slice** mengambil beberapa karakter sekaligus. `word[start:stop]`
mulai dari indeks `start` dan berhenti *sebelum* indeks `stop`:

```python
word = "dragon"
print(word[0:3])
print(word[3:])
print(word[-3:])
```

Output:

```text
dra
gon
gon
```

Baca masing-masing sambil melihat diagram:

- `word[0:3]` mengambil indeks 0, 1 dan 2: `dra`. Indeks 3 adalah
  tempat berhenti, jadi `g` tidak ikut. Panjang slice-nya
  `stop - start`.
- Tanpa `stop` berarti "sampai akhir": `word[3:]` adalah `gon`.
- Tanpa `start` berarti "dari awal": `word[:3]` adalah `dra`.
- Indeks negatif juga bisa: `word[-3:]` mulai tiga dari belakang.

Seperti semua alat string, indexing dan slicing memberi string baru
dan tidak mengubah `word`.

::: try-this
Buka `exercises/14/01-slice.py`. Tambahkan satu baris yang mencetak
`rag` dari `"dragon"` dengan satu slice, dan satu lagi yang mencetak
`drag`.
:::

## Mencari dengan `in` dan `.find()`

Operator `in` memeriksa apakah sebuah string muncul di dalam string
lain. Hasilnya `True` atau `False`:

```python
message = "A rusty Sword lies here"
print("Sword" in message)
print("sword" in message)
print("sword" in message.lower())
```

Output:

```text
True
False
True
```

`in` itu **case-sensitive**: `"sword"` dan `"Sword"` adalah teks
berbeda, jadi baris kedua `False`. Untuk mencari tanpa peduli huruf
besar-kecil, cari di salinan berhuruf kecil, seperti baris ketiga:
`message.lower()` adalah `"a rusty sword lies here"`, dan `"sword"`
ada di situ.

Kalau kamu perlu tahu *di mana* teksnya, pakai `.find()`. Ia memberi
indeks tempat kecocokan pertama dimulai, atau `-1` kalau tidak ada:

```python
message = "A rusty Sword lies here"
print(message.find("rusty"))
print(message.find("shield"))
```

Output:

```text
2
-1
```

`rusty` mulai di indeks 2 (`A` adalah 0, spasi adalah 1). Pakai `in`
untuk bertanya "ada atau tidak?" dan `.find()` untuk bertanya "di
mana?".

## Mengganti dengan `.replace()`

`.replace(old, new)` memberi string baru dengan **setiap** `old`
ditukar menjadi `new`:

```python
message = "meet me at noon"
dashed = message.replace(" ", "-")
print(dashed)
print(message)
```

Output:

```text
meet-me-at-noon
meet me at noon
```

`message` tidak berubah. Simpan hasilnya di variabel supaya tidak
hilang.

## Method string lain yang berguna

| Method | Hasilnya |
|--------|----------|
| `s.strip()` | `s` tanpa spasi di awal dan akhir |
| `s.startswith(t)` | `True` kalau `s` diawali `t` |
| `s.endswith(t)` | `True` kalau `s` diakhiri `t` |
| `s.split()` | kata-kata di dalam `s`, sebagai list |

```python
padded = "  Keiko  "
print(f"[{padded}]")
print(f"[{padded.strip()}]")

command = "go north"
print(command.startswith("go"))
print(command.split())

filename = "hero.png"
print(filename.endswith(".png"))
```

Output:

```text
[  Keiko  ]
[Keiko]
True
['go', 'north']
True
```

Kurung siku di dalam f-string itu teks biasa; gunanya menunjukkan di
mana spasinya. `.strip()` paling penting untuk input yang diketik:
pemain yang mengetik spasi sebelum namanya akan dibersihkan. Bab 15
memakainya.

`.split()` memberi sebuah **list**: satu nilai yang menyimpan beberapa
nilai secara berurutan, dicetak di antara kurung siku. Bab 22 membahas
list; untuk sekarang, `.split()` adalah cara melihat kata-kata dalam
sebuah perintah.

::: try-this
Buka `exercises/14/03-search.py` lalu jalankan. Ubah `message` supaya
baris `"Sword" in message` mencetak `False`, lalu tambahkan satu baris
yang memeriksa apakah `filename` diakhiri `.wav`.
:::

## Pekerjaan Rumah

Starter pekerjaan rumah ada di `exercises/14/homework/`.

::: homework
### Soal 1 — Inisial

Buka `exercises/14/homework/01-initials.py`. Dua variabel berisi nama
depan dan nama belakang. Dengan indexing, cetak inisialnya dengan titik
setelah setiap huruf, seperti `K.R.` untuk "Keiko Raharja".

### Soal 2 — Diawali dengan

Buka `exercises/14/homework/02-contains.py`. Sebuah variabel berisi
kalimat. Cetak `True` kalau kalimat itu diawali `the` dengan campuran
huruf besar-kecil apa pun (`The`, `THE`), dan `False` kalau tidak.

### Soal 3 — Sensor

Buka `exercises/14/homework/03-censor.py`. Sebuah variabel berisi
pesan dengan kata kasar di dalamnya. Pakai `.replace()` untuk menukar
setiap `darn` menjadi `****`, simpan hasilnya, lalu cetak.

### Tantangan — Huruf-huruf terakhir

Buka `exercises/14/homework/04-last-letter.py`. Sebuah variabel berisi
sebuah kata. Cetak huruf terakhirnya, tiga huruf terakhirnya dalam huruf
kapital, kata itu tanpa huruf terakhirnya, dan panjangnya, masing-masing
di barisnya sendiri. Pakai indeks negatif, supaya program bekerja untuk
kata apa pun tanpa menghitung manual. Angka negatif juga bisa dipakai
sebagai `stop` di slice.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](14-working-with-text-solutions.html).
