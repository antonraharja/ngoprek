# 11. Variabel dan tipe

Sampai sekarang setiap nilai diketik langsung di dalam pemanggilan
`print`. Nilai yang dibutuhkan di tiga tempat harus diketik tiga kali,
dan untuk mengubahnya kamu harus mencari ketiganya. **Variabel**
mengatasi itu: variabel adalah nama yang mewakili sebuah nilai, jadi
kamu menulis nilainya sekali dan memakai namanya di tempat lain. Bab 4
melacak variabel di kertas; sekarang kamu membuatnya di kode.

## Membuat variabel

```python
name = "Keiko"
print(name)
```

Output:

```text
Keiko
```

Ada dua hal di baris pertama:

- `name` adalah nama variabelnya. Kamu yang memilih.
- `=` adalah operator **assignment** (pemberian nilai). Ia menyimpan
  nilai di sebelah kanan ke dalam nama di sebelah kiri. Ini **bukan**
  berarti "sama dengan" seperti di matematika. Baca
  `name = "Keiko"` sebagai "name mendapat nilai Keiko".

Saat sebuah nama pertama kali mendapat nilai, Python membuat
variabelnya. Setelah itu, `print(name)` mencetak nilai yang disimpan
nama itu. Tidak ada tanda kutip di sekitar `name` dalam `print(name)`:
tanda kutip berarti "teks persis ini", tanpa tanda kutip berarti
"nilai dari nama ini".

## Mengubah variabel

Variabel bisa mendapat nilai baru. Pakai `=` lagi:

```python
score = 0
print(score)
score = 50
print(score)
```

Output:

```text
0
50
```

Nilai baru menggantikan nilai lama. Python menjalankan baris dari atas
ke bawah, jadi `print` pertama berjalan saat `score` masih berisi `0`.

::: try-this
Buka `exercises/11/01-variables.py`. Ubah nilai awal `score` lalu
jalankan file-nya. Hanya angka pertama yang berubah, karena baris
`score = 50` mengganti nilainya sebelum `print` kedua.
:::

## Memakai variabel untuk mengubah dirinya sendiri

Game sering menambah nilai yang sudah ada: beberapa koin lagi, satu
poin lagi. Nama yang sama boleh ada di kedua sisi `=`:

```python
coins = 10
coins = coins + 5
print(coins)
```

Output:

```text
15
```

Python selalu menghitung sisi kanan lebih dulu. Pada
`coins = coins + 5`, Python membaca nilai `coins` saat ini (10),
menambah 5, lalu menyimpan hasilnya (15) kembali ke `coins`. Di
matematika `coins = coins + 5` mustahil; di Python artinya "coins
mendapat nilai lamanya ditambah 5".

Langkah yang sama sebagai trace table dari Bab 4:

| Baris               | coins |
|---------------------|-------|
| `coins = 10`        | 10    |
| `coins = coins + 5` | 15    |

::: try-this
Buka `exercises/11/04-add-to-score.py`. Program itu menambah 5 koin dua
kali. Tambahkan satu baris yang mengurangi 3 koin, lalu cetak
hasilnya.
:::

## Memakai nama sebelum punya nilai

Variabel baru ada setelah sebuah baris memberinya nilai. Memakai
namanya sebelum baris itu berjalan menghasilkan `NameError` dari
Bab 10:

```python
print(lives)
lives = 3
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/11/05-name-error.py", line 7, in <module>
    print(lives)
          ^^^^^
NameError: name 'lives' is not defined
```

Baris `File` menunjukkan path lengkap file. Di Windows path itu
diawali `C:\Workspace\Python\`. Python berjalan dari atas ke bawah:
saat sampai di `print(lives)`, baris `lives = 3` belum berjalan. Tukar
kedua baris itu dan programnya berjalan.

::: try-this
Jalankan `exercises/11/05-name-error.py` dan baca error-nya. Lalu tukar
dua baris terakhirnya supaya `lives = 3` ada di depan, dan jalankan
lagi.
:::

## Tipe

Setiap nilai punya **tipe**, yang menyatakan jenis nilainya. Empat tipe
yang kamu butuhkan sekarang:

- **str** (singkatan dari string): teks, ditulis di antara tanda
  kutip: `"hello"`, `'a'`, `""` (string kosong).
- **int** (singkatan dari integer): bilangan bulat tanpa titik desimal:
  `0`, `-7`, `42`.
- **float**: bilangan dengan titik desimal: `3.14`, `0.5`, `-1.0`.
- **bool**: nilai ya/tidak. Hanya ada dua nilai, `True` dan `False`,
  tanpa tanda kutip dan dengan huruf kapital. `true` dengan huruf kecil
  adalah `NameError`. Bab 16 memakainya untuk membuat keputusan.

Satu nilai lagi: `None` berarti "tidak ada nilai", dan tipenya
`NoneType`.

`type()` adalah fungsi bawaan yang memberi tahu tipe sebuah nilai:

```python
print(type("hello"))
print(type(7))
print(type(3.14))
print(type(True))
print(type(None))
```

Output:

```text
<class 'str'>
<class 'int'>
<class 'float'>
<class 'bool'>
<class 'NoneType'>
```

Baca `<class 'int'>` sebagai "tipenya int". Kata `class` adalah
sebutan Python untuk tipe; Bab 26 menunjukkan cara membuat kelas
sendiri.

`"7"` dan `7` terlihat mirip tapi tipenya berbeda: `"7"` adalah str
(teks yang kebetulan berupa digit), `7` adalah int. Itu sebabnya
`"7" + 1` menjadi `TypeError` di Bab 10.

::: try-this
Buka `exercises/11/02-types.py` lalu jalankan. Tambahkan satu baris
yang mencetak tipe `"7"` dan satu yang mencetak tipe `7.0`, dan tebak
jawabannya dulu.
:::

## Nama variabel

Kamu yang memilih nama variabel, tapi Python punya aturan:

- Boleh berisi huruf, digit, dan underscore `_`.
- Tidak boleh **diawali** digit. `level1` boleh; `1level` tidak.
- **Case sensitive** (huruf besar dan kecil dibedakan). `Score`,
  `score`, dan `SCORE` adalah tiga nama berbeda.
- Tidak boleh salah satu **keyword** Python, yaitu kata yang sudah
  punya arti di Python, seperti `if`, `for`, `while`, `class`, `def`,
  `import`, `True`, `False` dan `None`. Python punya sekitar 35
  keyword, dan sebagian besar akan kamu temui nanti.
  `class = "Mage"` adalah `SyntaxError`.

Di luar aturan itu, ada dua kebiasaan:

- **Pilih nama yang bermakna.** `player_name` lebih baik dari `n`.
  `hit_points` lebih baik dari `hp` kalau kodenya sudah panjang, meski
  `hp` masih oke di program pendek.
- **Huruf kecil dengan underscore** adalah gaya Python yang biasa:
  `max_score`, `enemy_count`. Gaya ini disebut snake_case.

## Mencetak variabel dengan f-string

Bab 9 mencetak label dan nilai dengan koma, dan itu juga bisa dipakai
untuk variabel:

```python
level = 7
print("Level:", level)
```

Output:

```text
Level: 7
```

**F-string** menaruh nilai di dalam teksnya sendiri. F-string diawali
huruf `f` tepat sebelum tanda kutip pembuka, dan setiap nama di dalam
kurung kurawal `{}` diganti dengan nilainya:

```python
name = "Keiko"
level = 7
print(f"Level: {level}")
print(f"{name} is level {level}.")
print(f"Next level: {level + 1}")
```

Output:

```text
Level: 7
Keiko is level 7.
Next level: 8
```

Kurung kurawal juga boleh berisi perhitungan: `{level + 1}` dihitung
dan hasilnya dimasukkan ke teks. F-string bisa dipakai untuk tipe apa
saja, jadi tidak perlu `str()`. Bentuk koma menambahkan spasi di
antara nilai untukmu; di f-string kamu menulis setiap spasi sendiri.

::: try-this
Buka `exercises/11/06-f-strings.py`. Tambahkan variabel `hp` dengan
nilai `95` dan satu baris yang mencetak `Keiko has 95 HP` dengan
f-string. Lalu, sekali saja, sengaja hapus `f`-nya dan lihat apa yang
tercetak.
:::

## Beberapa variabel dalam satu baris

Python bisa memberi nilai ke beberapa nama dalam satu baris. Nama di
kiri berpasangan dengan nilai di kanan sesuai urutannya:

```python
name, level = "Keiko", 7
print(name, level)
```

Output:

```text
Keiko 7
```

Jumlah nama di kiri harus sama dengan jumlah nilai di kanan.

::: try-this
Buka `exercises/11/03-multi-assignment.py`. Tambahkan nama ketiga `hp`
dan nilai ketiga `95` ke baris yang sama, lalu cetak ketiganya.
:::

## Pekerjaan Rumah

Starter pekerjaan rumah ada di `exercises/11/homework/`.

::: homework
### Soal 1 — Data karakter

Buka `exercises/11/homework/01-player-vitals.py`. Buat empat variabel
bernama `name`, `level`, `hit_points`, dan `alive`, dengan nilai
pilihanmu. Yang pertama harus string, dua berikutnya bilangan bulat,
dan yang keempat boolean. Cetak masing-masing di barisnya sendiri
dengan label, seperti `Name: Keiko`.

### Soal 2 — Pemeriksa tipe

Buka `exercises/11/homework/02-type-checker.py`. Pakai `type()` untuk
mencetak tipe masing-masing dari lima nilai ini, satu per baris:

- string `"world"`,
- integer `42`,
- float `3.14`,
- boolean `False`,
- `None`.

### Soal 3 — Ganti nama dan beri nilai baru

Buka `exercises/11/homework/03-rename-and-reassign.py`. File starter
punya tiga variabel `a`, `b`, dan `c`. Ganti namanya menjadi nama yang
bermakna sesuai nilainya dan cetak ketiganya dalam satu baris setelah
label `Before:`. Lalu beri ketiganya nilai baru dan cetak lagi dalam
satu baris setelah label `After:`.

### Tantangan — Misteri None

Buka `exercises/11/homework/04-none-mystery.py`. Beri sebuah variabel
nilai `None`, lalu cetak tipenya. Kemudian beri nilai string dan cetak
tipenya lagi. Tambahkan blok komentar singkat (beberapa baris diawali
`#`) yang menjelaskan, dengan kata-katamu sendiri, apa arti `None`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](11-variables-and-types-solutions.html).
