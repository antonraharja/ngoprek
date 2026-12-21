# 07. Hello, World — Solusi PR

Coba setiap soal sendiri dulu. PR ini tentang usahanya, bukan jawabannya.
Kalau sebuah soal tidak berhasil, baca bagian **Cara memikirkannya** lalu coba
lagi *sebelum* melihat solusinya.

File solusi `.py` ada di `exercises/07/homework/solutions/`. Penjelasan di
bawah menerangkan *mengapa* setiap solusi berbentuk seperti itu. File solusi
dimulai dengan beberapa baris komentar `#`; kode di bawah tidak menyertakannya.

## Soal 1 — Sapa dirimu sendiri

**Soal.** Cetak sapaan, nama depanmu, dan game favoritmu dalam tiga baris
terpisah.

**Cara memikirkannya.** `print` menulis satu baris setiap kali dipanggil. Tiga
baris berarti tiga panggilan `print`, dan urutan panggilannya adalah urutan
baris di layar.

**Solusi yang dikerjakan.**

```python
print("Hello there!")
print("Keiko")
print("Roblox")
```

Output:

```text
Hello there!
Keiko
Roblox
```

**Kesalahan umum.**

- Menaruh ketiganya dalam satu panggilan `print` yang dipisahkan koma. Itu
  berjalan, tapi semuanya jatuh di **satu** baris dengan spasi di antaranya,
  bukan di tiga baris.
- Lupa tanda kutip. `print(Hello there!)` berhenti dengan
  `SyntaxError: invalid syntax. Perhaps you forgot a comma?`. Tanpa tanda
  kutip, Python membaca `Hello` dan `there!` sebagai kode, bukan teks, dan dua
  potong kode yang berdampingan tidak masuk akal baginya. Tanda kutip
  memberi tahu Python "ini teks".

## Soal 2 — Cetak sebuah kutipan

**Soal.** Cetak sebuah kutipan di baris pertama dan pengarangnya di baris
kedua.

**Cara memikirkannya.** Dua panggilan `print`. Yang pertama mencetak
kutipannya, dengan tanda kutip ganda sebagai bagian dari teks. Yang kedua
mencetak pengarangnya dengan spasi dan `-` di depannya.

Kutipannya sendiri berisi tanda kutip ganda (`"`). Kalau seluruh string juga
dibungkus tanda kutip ganda, Python mengira string-nya berakhir di `"` yang
kedua. Bungkus string luarnya dengan tanda kutip **tunggal**:
`'"kutipan di sini"'`. Dengan begitu tanda kutip ganda di dalamnya menjadi
karakter biasa.

**Solusi yang dikerjakan.**

```python
print('"The best way to predict the future is to invent it."')
print("                                            - Alan Kay")
```

Output:

```text
"The best way to predict the future is to invent it."
                                            - Alan Kay
```

Spasi di awal string kedua mendorong nama pengarang mendekati ujung kanan
kutipan.

**Kesalahan umum.**

- Menulis `print(""The best way..."")`. Python membaca `""` sebagai string
  kosong, lalu bertemu `The` di luar string apa pun, dan berhenti dengan
  `SyntaxError: invalid syntax. Perhaps you forgot a comma?`.
- Memakai **smart quotes** (`“ ”`), bukan tanda kutip lurus (`"`). Pengolah
  kata dan sebagian situs web memasukkannya; VS Code tidak. Python tidak
  menerimanya: Bab 10 menunjukkan error yang muncul. Periksa teks yang kamu
  salin dari tempat lain.

## Soal 3 — Perbaiki error-nya

**Soal.** File starter punya lebih dari satu kesalahan. Buat supaya berjalan
dan mencetak `All good now.`

**Cara memikirkannya.** Jalankan file-nya. Baca error-nya. Perbaiki tepat apa
yang disebutnya. Jalankan lagi, baca error berikutnya, dan ulangi sampai file
berjalan. Jangan mencoba menemukan semua kesalahan dengan mata dulu. Setiap
pesan error adalah petunjuk gratis.

**Solusi yang dikerjakan.** Kode di file starter adalah:

```python
Print("Halfway there)
prnt('All good now.'
```

Percobaan pertama berhenti di baris 10, baris `Print` (baris komentar di
bagian atas file ikut dihitung).

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 10
    Print("Halfway there)
          ^
SyntaxError: unterminated string literal (detected at line 10)
```

Tambahkan `"` penutup setelah `there` lalu jalankan lagi. Error berikutnya
ada di baris 11.

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 11
    prnt('All good now.'
        ^
SyntaxError: '(' was never closed
```

Tambahkan `)` penutup di akhir baris 11. Sekarang Python bisa membaca seluruh
file, jadi ia mulai menjalankannya, dan berhenti di nama pertama yang tidak
dikenalnya.

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 10, in <module>
    Print("Halfway there")
    ^^^^^
NameError: name 'Print' is not defined. Did you mean: 'print'?
```

Ganti `Print` menjadi `print` lalu jalankan lagi. Baris pertama sekarang
berjalan dan mencetak `Halfway there`, lalu kesalahan terakhir muncul.

Output:

```text
Halfway there
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/07/homework/03-fix-the-error.py", line 11, in <module>
    prnt('All good now.')
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

Ganti `prnt` menjadi `print`. Versi yang berjalan:

```python
print("Halfway there")
print('All good now.')
```

Output:

```text
Halfway there
All good now.
```

Ada empat masalah: `"` yang hilang, `)` yang hilang, `Print` dengan huruf
besar, dan `prnt` yang salah eja. (Kamu juga boleh menghapus baris pertama.
Asalkan file-nya berjalan dan baris terakhir yang dicetak adalah
`All good now.`, itu dihitung benar.)

**Kesalahan umum.**

- Memperbaiki beberapa hal sekaligus lalu baru menjalankan. Kalau salah satu
  "perbaikan" keliru, kamu tidak tahu perubahan mana yang menyebabkan error
  baru. Perbaiki satu hal, jalankan, baca.
- Memperbaiki `prnt` dengan mengarang nama lain. Python hanya mengenal nama
  yang dikenalnya. Pesannya bahkan menyarankan nama yang benar:
  `Did you mean: 'print'?`.

## Tantangan — Cerita tiga baris

**Soal.** Tulis cerita mikro tiga baris (latar, masalah, penyelesaian), dengan
tokoh yang berbicara di setidaknya satu baris.

**Cara memikirkannya.** Buat rancangan ceritanya dengan kata-kata biasa dulu,
lalu ubah setiap kalimat menjadi panggilan `print`. Untuk baris yang berisi
ucapan, kata-kata yang diucapkan ada di dalam tanda kutip ganda, jadi bungkus
string itu dengan tanda kutip tunggal, seperti di Soal 2.

**Solusi yang dikerjakan.**

```python
print("A lone player walked into the cave and saw a chest.")
print("The chest was locked, and the key was nowhere in sight.")
print('She read the riddle on the wall and said "Open!"')
```

Output:

```text
A lone player walked into the cave and saw a chest.
The chest was locked, and the key was nowhere in sight.
She read the riddle on the wall and said "Open!"
```

**Kesalahan umum.**

- Membungkus baris ucapan dengan tanda kutip ganda juga:
  `print("She said "Open!"")`. Python mengakhiri string di `"` yang kedua dan
  berhenti dengan `SyntaxError`.
- Menulis apostrof di dalam string bertanda kutip tunggal, seperti
  `print('It's open')`. Tanda `'` di `It's` mengakhiri string-nya. Pakai tanda
  kutip ganda di luar kalau teksnya berisi apostrof.

## Selesai?

Kalau setiap soal berjalan lancar, kamu sudah menyelesaikan bab pertamamu.
Tiga bab berikutnya melengkapi dasar-dasar terminal: **komentar** untuk
meninggalkan catatan, **perintah cetak** untuk menampilkan sesuatu persis
seperti yang kamu mau, dan **membaca pesan error** untuk saat ada yang rusak.
