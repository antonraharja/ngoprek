# 10. Membaca pesan error

Saat sebuah program salah, Python tidak diam saja: ia mencetak **pesan error**
lalu berhenti. Pemula sering menganggap teks itu sebagai gangguan yang
menakutkan dan mulai mengubah apa saja secara acak. Itu bukan gangguan. Python
sedang memberitahumu baris mana yang harus dilihat dan memberi petunjuk apa
yang salah. Bab ini mengajarkan cara membacanya.

Contoh-contoh di bawah dijalankan di Ubuntu, dari file bernama `hello.py` di
folder kerja. Di Windows, nama file di pesannya adalah
`C:\Workspace\Python\hello.py`, bukan
`/home/keiko/Workspace/Python/hello.py`; selebihnya sama.

## Dua bentuk error

Sebelum menjalankan sebuah file, Python membaca seluruh file untuk memeriksa
bahwa penulisannya benar. Lalu ia menjalankan baris-barisnya satu per satu,
dari atas. Kesalahan bisa muncul di salah satu langkah itu, dan setiap langkah
punya bentuk pesan error sendiri.

**Bentuk 1: Python tidak bisa membaca file-nya.** Ini adalah **syntax error**:
kodenya melanggar aturan penulisan Python, seperti tanda kutip atau kurung yang
hilang. Tidak ada satu pun baris di file itu yang berjalan, bahkan baris di
atas kesalahannya.

```python
print("hi)
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 1
    print("hi)
          ^
SyntaxError: unterminated string literal (detected at line 1)
```

**Bentuk 2: Python berhenti di tengah jalan.** File-nya terbaca tanpa masalah,
baris-baris sebelum kesalahan sudah berjalan, lalu satu baris gagal. Pesan ini
dimulai dengan kata `Traceback`:

```python
print("Before")
prnt("After")
```

Output:

```text
Before
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hello.py", line 2, in <module>
    prnt("After")
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

`Before` tercetak, karena baris 1 berjalan sebelum baris 2 gagal.

Kedua bentuk punya bagian-bagian yang sama. Baca dengan urutan ini:

1. **Nama file dan nomor baris** (`line 2`). Lihat ke sana dulu. Selalu.
2. **Baris kode** yang ditampilkan di bawahnya. Python mengutip baris itu
   supaya kamu bisa melihatnya. Tanda `^` di bawahnya menunjuk tempat
   masalahnya.
3. **Tipe error**, kata sebelum `:` di baris terakhir, seperti `SyntaxError`
   atau `NameError`. Ini jenis masalahnya.
4. **Pesannya** setelah tipe error: penjelasan singkat tentang apa yang salah.

Tulisan `Traceback (most recent call last):` dan `in <module>` belum penting.
Fokus pada nomor baris dan baris terakhir.

## Empat error yang akan cepat kamu temui

Keempat error ini penyebab sebagian besar kesalahan awal. Belajarlah
mengenalinya.

### SyntaxError: unterminated string literal

Kamu lupa tanda kutip penutup.

```python
print("hi)
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 1
    print("hi)
          ^
SyntaxError: unterminated string literal (detected at line 1)
```

*String literal* adalah string yang ditulis di kode. *Unterminated* berarti
tidak punya akhir: Python menemukan tanda kutip pembuka dan sampai di akhir
baris tanpa menemukan penutupnya. Perbaikan: tambahkan `"` yang hilang.

### NameError: name is not defined

Kamu memakai nama yang tidak dikenal Python.

```python
prnt("hi")
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hello.py", line 1, in <module>
    prnt("hi")
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

Python berkata: *kamu memakai nama `prnt`, tapi tidak ada apa pun dengan nama
itu.* Ada dua penyebab yang biasa:

- Namanya **salah eja**, seperti `prnt` atau `Print`, bukan `print`. Kalau
  Python tahu nama yang mirip, pesannya diakhiri dengan `Did you mean: ...?`.
- Namanya **tidak pernah dibuat**. Bab 11 menunjukkan cara memberi nama pada
  sebuah nilai. Memakai nama sebelum nama itu diberi nilai juga menghasilkan
  `NameError`.

### IndentationError: unexpected indent

Sebuah baris dimulai dengan spasi padahal seharusnya tidak.

```python
print("hello")
    print("world")
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 2
    print("world")
IndentationError: unexpected indent
```

Python memakai spasi di awal baris (**indentasi**) untuk memahami
pengelompokan kode. Bab 16 menjelaskannya. Indentasi di tempat yang tidak
diharapkan adalah error. Perbaikan: hapus spasi di awal baris itu.

### SyntaxError: expected ':'

Beberapa baris, seperti baris `if`, harus diakhiri titik dua `:`. Di contoh
ini, `x = 5` menyimpan angka 5 dengan nama `x` (Bab 11), dan `if x > 3`
menjalankan baris menjorok di bawahnya hanya kalau `x` lebih besar dari 3
(Bab 16):

```python
x = 5
if x > 3
    print("big")
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 2
    if x > 3
            ^
SyntaxError: expected ':'
```

Yang ini langsung: Python mengharapkan `:` di akhir baris `if` dan tidak
menemukannya. Perbaikan: tambahkan `:` di akhir baris 2.

## Error lain yang akan kamu lihat

Error-error ini berasal dari cara mengetik perintah, menyimpan file, atau
menyalin kode.

### can't open file

```bash
python helo.py
```

Output:

```text
python: can't open file '/home/keiko/Workspace/Python/helo.py': [Errno 2] No such file or directory
```

Python mencari file itu dan tidak menemukannya. Di Windows, awal baris dan
nama folder-nya terlihat berbeda, tapi akhirnya,
`[Errno 2] No such file or directory`, sama. Periksa tiga hal:

- Nama file-nya: apakah ejaannya persis seperti di panel Explorer, termasuk
  `.py`?
- Folder-nya: terminal harus berada di folder kerjamu, dan path-nya harus
  menyertakan folder-folder, seperti `python exercises/07/01-hello.py`.
- File-nya sudah disimpan: file baru yang belum pernah disimpan belum ada di
  disk. Tekan **Ctrl + S**.

### Python was not found

Di Windows, mengetik `python` bisa mencetak pesan yang berisi
`Python was not found` atau `'python' is not recognized`. Di Ubuntu, bisa
tercetak `Command 'python' not found`. Dalam kedua kasus terminal sama sekali
tidak menemukan Python, jadi masalahnya ada di persiapan, bukan di kodemu.
Kembali ke Bab 6 dan ikuti kotak peringatannya untuk sistemmu.

### invalid character

```python
print(“Hello”)
```

Output:

```text
  File "/home/keiko/Workspace/Python/hello.py", line 1
    print(“Hello”)
          ^
SyntaxError: invalid character '“' (U+201C)
```

Tanda kutipnya terlihat melengkung: `“` dan `”`. Ini **smart quotes**, yang
dipasang pengolah kata, aplikasi chat, dan sebagian situs web sebagai ganti
tanda kutip lurus. Python hanya menerima `"` dan `'` lurus yang diketik VS
Code. Perbaikan: hapus tanda kutip melengkungnya dan ketik yang lurus. Ini
paling sering terjadi saat kamu menyalin kode dari tempat selain buku ini atau
VS Code.

### TypeError: can only concatenate str

```python
print("7" + 1)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/hello.py", line 1, in <module>
    print("7" + 1)
          ~~~~^~~
TypeError: can only concatenate str (not "int") to str
```

Bab 9 sudah menunjukkan yang ini: `+` hanya menempelkan string ke string lain,
dan `1` adalah angka. *Concatenate* berarti "menempelkan", `str` berarti
string dan `int` berarti bilangan bulat. Tanda `~~~~^~~` menunjuk `+` dan dua
nilai di kedua sisinya. Perbaikan: jadikan kedua sisinya teks, misalnya
`"7" + str(1)`, atau keduanya angka, `7 + 1`.

## Putaran edit, jalankan, perbaiki

Cara yang benar menghadapi error bukan menemukan semuanya dengan mata, tapi
menjalankan putaran yang rapat:

1. Jalankan file-nya.
2. Baca error-nya: nomor baris, lalu tipe error, lalu pesannya.
3. Perbaiki satu hal itu, lalu simpan.
4. Jalankan lagi.

Ulangi sampai berjalan bersih. Jangan perbaiki tiga hal sekaligus: kalau satu
"perbaikan" keliru, kamu tidak tahu perubahan mana yang membantu. Satu error,
satu perbaikan, jalankan lagi.

Python melaporkan satu error setiap kali dijalankan. Syntax error dilaporkan
lebih dulu, karena Python memeriksa seluruh file sebelum menjalankan apa pun.
Jadi syntax error di bagian bawah file bisa dilaporkan sebelum `NameError` di
bagian atas. Tanda kutip yang tidak ditutup bahkan ditemukan sebelum syntax
error lain, jadi ia bisa dilaporkan lebih dulu walaupun letaknya lebih bawah.

::: warn
Satu kesalahan kadang menghasilkan pesan yang membingungkan, atau pesan yang
menunjuk baris *setelah* masalah sebenarnya. Kalau baris yang disebut terlihat
benar, periksa baris tepat di atasnya.
:::

::: try-this
Buka `exercises/10/01-three-bugs.py`. File ini tidak bisa dijalankan. Pakai
putarannya: jalankan, baca error-nya, perbaiki hanya itu, simpan, jalankan
lagi. Terus sampai file itu mencetak `All fixed!`. Hitung berapa kali kamu
menjalankannya.
:::

## Error bukan kegagalan

Setiap programmer membaca pesan error setiap hari. Error bukan tanda bahwa
kamu payah dalam hal ini. Error adalah bagian biasa dari menulis kode. Orang
yang membaca error dengan tenang hanya sudah membaca beberapa ribu di
antaranya. Kamu sedang menuju ke sana.

## Pekerjaan Rumah

File PR ada di `exercises/10/homework/`.

::: homework
### Soal 1 — Namai error-nya

Buka `exercises/10/homework/01-name-the-error.py`. File ini berisi satu baris
yang rusak. Jalankan, baca pesannya, dan di komentar di bagian bawah tulis tipe
error-nya. Lalu perbaiki baris itu supaya mencetak `Hello, Keiko`.

### Soal 2 — Perbaiki tanda kutipnya

Buka `exercises/10/homework/02-fix-the-quote.py`. File ini punya unterminated
string literal. Perbaiki supaya program mencetak kutipannya dalam satu baris.

### Soal 3 — Perbaiki typo-nya

Buka `exercises/10/homework/03-fix-the-typo.py`. Satu baris diawali spasi yang
seharusnya tidak ada, sehingga muncul `IndentationError`. Perbaiki supaya
program mencetak:

```text
Level 1
Key found
Door open
```

### Tantangan — Tiga sekaligus

Buka `exercises/10/homework/04-three-in-a-row.py`. File ini punya tiga
kesalahan terpisah: string yang tidak ditutup, `print` yang salah eja, dan
titik dua yang hilang setelah `if`. Perbaiki satu per satu, jalankan setelah
setiap perbaikan, sampai file itu mencetak:

```text
Starting up
Working
done
```

Sebelum mulai, tebak urutan Python melaporkan ketiga kesalahan itu. Lalu
periksa tebakanmu.
:::

Buntu atau sudah selesai? Buka
[halaman solusi PR](10-reading-errors-solutions.html).
