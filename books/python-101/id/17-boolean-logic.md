# 17. Logika boolean secara mendalam

Bab 16 memakai `and`, `or`, dan `not` untuk menggabungkan kondisi. Bab ini
melihat lebih dekat: nilai `None`, bagaimana `and` dan `or` melewati
pekerjaan, cara singkat memberi nilai default, dan cara satu baris untuk
memilih antara dua nilai.

## Truthy dan falsy, lagi

Ingat dari Bab 16: di dalam kondisi, **`False`**, **`None`**, **`0`**,
**`0.0`**, dan **`""`** dihitung sebagai salah. Python menyebutnya **falsy**
dan semua yang lain **truthy**. (List kosong `[]`, dari Bab 22, juga
falsy.) Fungsi bawaan `bool()` menunjukkan sebuah
nilai termasuk yang mana:

```python
print(bool(0))
print(bool(""))
print(bool(None))
print(bool(1))
print(bool("hi"))
print(bool("0"))
```

Output:

```text
False
False
False
True
True
True
```

Yang terakhir bernilai `True`: `"0"` adalah string berisi satu karakter, bukan
angka nol.

## `None` dan `is None`

`None` adalah nilai Python untuk "tidak ada apa-apa": belum ada kunci yang
diambil, belum ada pemenang. `None` bukan `0` dan bukan `""`; ia nilai
tersendiri.

Untuk bertanya apakah sebuah variabel berisi `None`, tulis `is None`. Untuk
kebalikannya, tulis `is not None`:

```python
key = None
if key is None:
    print("You need a key.")

key = "silver key"
if key is not None:
    print("You have the " + key + ".")
```

Output:

```text
You need a key.
You have the silver key.
```

`if not key:` juga menangkap `None`, tetapi memperlakukan `0` dan `""` dengan
cara yang sama. Ketika `0` adalah nilai yang sah (nol nyawa, skor 0), uji
dengan `is None` supaya `0` tidak dianggap "tidak ada apa-apa".

::: try-this
Buka `exercises/17/02-is-none.py`. Baca file-nya dan tebak baris mana yang
tidak pernah tercetak. Lalu jalankan.
:::

## Short-circuit: sisi kedua dilewati

`and` dan `or` berhenti begitu jawabannya sudah pasti:

- `a and b`: jika `a` falsy, seluruhnya salah, jadi `b` tidak pernah dilihat.
- `a or b`: jika `a` truthy, seluruhnya benar, jadi `b` tidak pernah dilihat.

Ini membuat tes pertama bisa *menjaga* tes kedua:

```python
total = 90
count = 0
# the average is only worth working out when count is not zero,
# so the count check guards the division
if count > 0 and total / count > 20:
    print("high average")
else:
    print("no average to show")
```

Output:

```text
no average to show
```

Karena `count > 0` bernilai False, Python tidak pernah menghitung
`total / count`, jadi tidak ada pembagian dengan nol. Python langsung ke
`else`.

## Nilai default dengan `or`

`or` tidak hanya mengembalikan `True` atau `False`. Ia mengembalikan salah satu
dari kedua sisinya: sisi kiri jika truthy, kalau tidak sisi kanan. Ini menjadi
cara singkat untuk mengisi nilai default:

```python
name = input("Name: ").strip() or "stranger"
print("Hello, " + name)
```

Input:

```text
Keiko
```

Output:

```text
Name: Keiko
Hello, Keiko
```

Tekan Enter tanpa mengetik apa pun, maka `input()` mengembalikan `""`, yang
falsy, sehingga `name` menjadi `"stranger"`.

Output:

```text
Name: 
Hello, stranger
```

`or` memakai nilai default untuk nilai falsy *apa pun*. Kalau `0` atau `""`
adalah nilai yang ingin kamu simpan, uji dengan `is None`.

::: note
`and` juga mengembalikan salah satu sisinya: sisi kiri jika falsy, kalau tidak
sisi kanan. `5 and 10` bernilai `10`; `None and 10` bernilai `None`. Di dalam
`if` hasilnya sama persis dengan benar dan salah, jadi kamu jarang perlu
memikirkannya.
:::

::: try-this
Buka `exercises/17/01-default.py`. Jalankan dan tekan Enter tanpa mengetik.
Jalankan lagi dan ketik `paper`.
:::

## `not` membalik truthiness

`not` mengubah nilai apa pun menjadi boolean sungguhan: `True` jika nilainya
falsy, `False` jika truthy:

```python
print(not None)
print(not 0)
print(not 1)
```

Output:

```text
True
True
False
```

## Memilih satu dari dua nilai: `a if condition else b`

Kadang kamu ingin salah satu dari dua nilai, tergantung sebuah kondisi. Blok
`if`/`else` bisa dipakai:

```python
lives = 1
if lives == 1:
    word = "life"
else:
    word = "lives"
```

Python juga punya bentuk satu baris, yaitu **conditional expression**:

```python
lives = 1
word = "life" if lives == 1 else "lives"
print(f"You have {lives} {word} left.")
```

Output:

```text
You have 1 life left.
```

Bacalah begini: *`word` adalah `"life"` jika `lives == 1`, kalau tidak
`"lives"`*. Pakai hanya untuk pilihan singkat antara dua nilai. Untuk yang
lebih panjang, blok `if`/`else` biasa lebih mudah dibaca.

::: try-this
Buka `exercises/17/03-conditional-expression.py`. Program itu mencetak pesan
untuk 1 nyawa dan 3 nyawa. Tambahkan kasus ketiga dengan `lives = 0`. Kata
mana yang dipilih?
:::

## Pekerjaan Rumah

File pekerjaan rumah ada di `exercises/17/homework/`.

::: homework
### Soal 1 — Warna default

Buka `exercises/17/homework/01-default-color.py`. `fav` menyimpan warna
favorit pemain, atau `None` ketika belum ada warna yang dipilih. Dengan `or`,
setel `color` ke `fav`, atau ke `"blue"` ketika `fav` tidak punya nilai. Lalu
cetak `Your color is <color>`. Jalankan sekali dengan `fav = None` dan sekali
dengan warna sungguhan.

### Soal 2 — Tabel truthy

Buka `exercises/17/homework/02-truthy.py`. Untuk masing-masing nilai ini,
cetak nilainya dan `bool(value)` dalam satu baris: `0`, `""`, `None`,
`False`, `"hi"`, `1`.

### Soal 3 — Huruf pertama terjaga

Buka `exercises/17/homework/03-guarded.py`. `name` menyimpan nama pemain,
mungkin berupa string kosong `""`. Cetak `Capital first letter` hanya ketika
`name` tidak kosong dan karakter pertamanya huruf besar; jika tidak, cetak
`No capital first letter`. Method string `.isupper()` menjawab pertanyaan
kedua: `"K".isupper()` bernilai `True`, `"k".isupper()` bernilai `False`.
`name[0]` tidak boleh berjalan ketika `name` bernilai `""`, karena string
kosong tidak punya indeks 0 (Bab 14). Uji dengan `""`, `"keiko"`, dan
`"Keiko"`.

### Tantangan — Nilai pertama yang ada

Buka `exercises/17/homework/04-first-value.py`. Tiga variabel `a`, `b`, `c`
masing-masing menyimpan sebuah string (bisa juga string kosong `""`) atau
`None`. Dalam **satu baris**, cetak yang pertama bernilai truthy, atau `none`
jika tidak ada satu pun. Coba berbagai kombinasi.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](17-boolean-logic-solutions.html).
