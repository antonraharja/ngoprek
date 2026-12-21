# 07. Hello, World

Program pertama yang biasa ditulis dalam bahasa apa pun adalah program yang
mencetak `Hello, world!` lalu berhenti. Kamu sudah menulis dan menjalankannya
sebagai `hello.py` di Bab 6. Sekarang jalankan salinan dari buku ini dan lihat
setiap bagiannya. Bab ini juga sengaja merusaknya untuk melihat error, lalu
memperbaikinya.

## Buka file-nya

Buka VS Code dengan folder kerjamu (Bab 6 sudah menyiapkannya). Panel
**Explorer** di sebelah kiri menampilkan folder-folder di dalamnya. Klik
`exercises`, lalu `07`, lalu file `01-hello.py`. File itu terbuka di editor di
tengah jendela.

Isinya seperti ini:

```python
# Chapter 7 example: the first program.
# Prints one line of text.
#
# Run with: python exercises/07/01-hello.py

print("Hello, world!")
```

Baris yang dimulai dengan `#` adalah **komentar**: catatan untuk orang yang
membaca file. Python melewatinya. Bab 8 membahas komentar. Baris yang bekerja
adalah baris terakhir.

## Jalankan

Buka terminal di VS Code (**Terminal → New Terminal**) dan ketik:

```bash
python exercises/07/01-hello.py
```

Output:

```text
Hello, world!
```

Itu saja programnya. Sisa bab ini menjelaskan setiap bagian dari baris itu.

## Apa yang dilakukan `print`

`print` adalah sebuah **fungsi**: sepotong kode yang punya nama dan melakukan
pekerjaan tertentu saat kamu memintanya. Pekerjaan `print` adalah menulis apa
pun yang kamu berikan ke terminal, diikuti baris baru.

Tanda kurung `(` dan `)` setelah nama adalah cara kamu meminta fungsi itu
berjalan. Apa pun di antara keduanya adalah yang kamu berikan:

```text
print("Hello, world!")
      ^^^^^^^^^^^^^^^
      inilah yang diberikan ke print
```

Dalam Python, hal-hal yang kamu berikan ke sebuah fungsi disebut
**argumen**. Program di atas memberi `print` satu argumen: `"Hello, world!"`.

::: try-this
Ganti teks di dalam tanda kutip dengan namamu sendiri. Simpan file dengan
**Ctrl + S** lalu jalankan lagi. Terminal sekarang mencetak namamu. Kalau
masih mencetak teks lama, file-nya belum disimpan: titik (●) di sebelah nama
file di bagian atas editor berarti ada perubahan yang belum disimpan.
:::

## String

Teks `"Hello, world!"` adalah sebuah **string**: sepotong teks, terdiri dari
karakter-karakter yang berurutan. Dalam Python, string ditulis di antara
**tanda kutip ganda** `"` atau **tanda kutip tunggal** `'`. Keduanya bisa:

```python
print("Hello, world!")
print('Hello, world!')
```

Output:

```text
Hello, world!
Hello, world!
```

Tanda kutip bukan bagian dari string. Tanda kutip menandai *di mana string
dimulai* dan *di mana string berakhir*. Saat string dicetak, hanya yang ada di
antara tanda kutip yang muncul.

Dua jenis tanda kutip itu berguna kalau teksnya sendiri berisi tanda kutip.
Bungkus string-nya dengan jenis yang lain:

```python
print('The guard shouted "Halt!"')
print("It's a trap!")
```

Output:

```text
The guard shouted "Halt!"
It's a trap!
```

## Beberapa baris

Setiap `print` menulis satu baris. Tiga panggilan `print` menulis tiga baris,
dengan urutan seperti di file:

```python
print("Ready")
print("Set")
print("Go!")
```

Output:

```text
Ready
Set
Go!
```

## Mencetak lebih dari satu hal

`print` bisa menerima lebih dari satu argumen. Pisahkan dengan koma. `print`
menulisnya dalam satu baris dengan spasi di antara setiap argumen.

`+` berbeda: `+` menempelkan dua string menjadi satu, persis apa adanya, tanpa
tambahan apa pun. `exercises/07/02-multiple-arguments.py` menunjukkan
keduanya:

```python
print("Game", "over")
print("Game" + "over")
print("Game " + "over")
```

Jalankan:

```bash
python exercises/07/02-multiple-arguments.py
```

Output:

```text
Game over
Gameover
Game over
```

Baris pertama mendapat spasinya dari koma. Baris kedua tidak punya spasi,
karena `+` tidak menambahkan apa-apa. Baris ketiga punya spasi lagi, karena
spasinya ada di dalam string pertama, setelah `Game`.

::: try-this
Tambahkan satu baris di akhir `exercises/07/02-multiple-arguments.py` yang
membuat `print` menampilkan **tiga** hal dalam satu baris, dipisahkan koma: teks
`I have`, angka `3`, dan teks `lives`. Jalankan. Angkanya tercetak walaupun
tidak diberi tanda kutip. Angka bukan string, jadi tidak perlu tanda kutip.
:::

## Membuat dan membaca error

Sekarang sengaja rusak programnya. Di `01-hello.py`, hapus tanda kutip
penutup, yaitu yang tepat sebelum `)`. Kalau teksnya masih `Hello, world!`,
baris terakhirnya sekarang menjadi:

```python
print("Hello, world!)
```

Simpan lalu jalankan:

```bash
python exercises/07/01-hello.py
```

Python menolak menjalankan file itu dan mencetak error. Beginilah tampilannya
di Ubuntu.

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/07/01-hello.py", line 6
    print("Hello, world!)
          ^
SyntaxError: unterminated string literal (detected at line 6)
```

Di Windows nama file-nya `C:\Workspace\Python\exercises\07\01-hello.py`;
selebihnya sama. Baca error dengan urutan ini:

1. **Nomor baris** (`line 6`). Inilah *di mana* masalahnya. Baris komentar di
   bagian atas juga dihitung, jadi baris `print` adalah baris 6. Lihat ke sana
   dulu. Baris berikutnya menampilkan baris kode itu, dan `^` menunjuk tempat
   Python mulai bingung.
2. **Tipe error** (`SyntaxError`). Ini jenis masalahnya. Syntax error berarti
   Python tidak bisa membaca kode itu sebagai Python.
3. **Pesannya** (`unterminated string literal`). Ini *apa* yang salah.
   "Unterminated string literal" berarti Python melihat tanda kutip pembuka
   dan memulai string, tapi barisnya sudah habis sebelum ada tanda kutip
   penutup.

Error bukan hukuman. Error memberitahumu baris mana yang harus dilihat dan
memberi petunjuk apa yang salah. Bab 10 membahas cara membacanya.

::: try-this
Kembalikan tanda kutip yang hilang dan jalankan programnya untuk memastikan
sudah berjalan lagi. Lalu buat kesalahan lain: ganti `print` menjadi `prnt`,
simpan, dan jalankan. Baca baris terakhir error yang baru. Apa yang disarankan
pesannya? *(Tidak perlu menulis jawabannya. Perhatikan saja.)*
:::

## Spasi dan huruf besar

Spasi di antara bagian-bagian sebuah baris umumnya tidak berpengaruh:
`print( "Hello" )` sama saja dengan `print("Hello")`. Spasi di awal baris
(disebut **indentasi**) berpengaruh. Bab 16 menjelaskan alasannya. Untuk
sekarang, mulai setiap baris di tepi kiri, kecuali buku ini menampilkannya
menjorok.

Huruf besar juga berpengaruh. `print` adalah kata yang berbeda dari
`Print` dan `PRINT`, dan hanya `print` (semuanya huruf kecil) yang ada.

## Pekerjaan Rumah

File PR ada di `exercises/07/homework/`. Buka setiap starter di VS Code, baca
komentar di bagian atas, lalu selesaikan file itu supaya berjalan dan mencetak
apa yang diminta soal.

::: homework
### Soal 1 — Sapa dirimu sendiri

Buka `exercises/07/homework/01-greet-yourself.py`. File ini hanya berisi
komentar. Tulis tiga panggilan `print` di bawahnya supaya saat dijalankan
file itu menampilkan, dalam tiga baris terpisah:

- sapaan (pilih kata-katamu sendiri),
- nama depanmu,
- nama game favoritmu.

### Soal 2 — Cetak sebuah kutipan

Buka `exercises/07/homework/02-print-quote.py`. Cetak sebuah kutipan terkenal,
lengkap dengan tanda kutipnya, di baris pertama dan nama pengarangnya di baris
kedua, seperti ini:

```text
"The best way to predict the future is to invent it."
                                            - Alan Kay
```

Spasi sebelum `- Alan Kay` mendorong nama itu ke kanan. Berapa banyak spasinya
terserah kamu, asalkan kutipannya ada di satu baris dan pengarangnya di baris
berikutnya.

### Soal 3 — Perbaiki error-nya

Buka `exercises/07/homework/03-fix-the-error.py`. File ini tidak bisa
dijalankan. Baca error yang dicetak Python, perbaiki file-nya, dan jalankan
sampai baris terakhir yang dicetaknya adalah:

```text
All good now.
```

Ada lebih dari satu kesalahan di file itu. Temukan semuanya.

### Tantangan — Cerita tiga baris

Buka `exercises/07/homework/04-three-line-story.py`. Tulis cerita mikro tiga
baris di mana:

- baris pertama menetapkan latar,
- baris kedua memperkenalkan masalah,
- baris ketiga menyelesaikan masalah.

Cetak setiap baris dengan panggilan `print`-nya sendiri. Di setidaknya satu
baris ada tokoh yang berbicara, dengan kata-katanya di dalam tanda kutip
ganda, seperti `The guard shouted "Halt!"`.
:::

Buntu atau sudah selesai? Buka
[halaman solusi PR](07-hello-world-solutions.html) untuk penjelasan lengkap.
