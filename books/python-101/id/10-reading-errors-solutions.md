# 10. Membaca pesan error — Solusi PR

Coba setiap soal sendiri dulu. PR ini tentang usahanya, bukan jawabannya.
Kalau sebuah soal tidak berhasil, baca bagian **Cara berpikir** lalu coba
lagi *sebelum* melihat solusinya.

File solusi `.py` ada di `exercises/10/homework/solutions/`. Soal-soal ini
melatih *putaran*-nya: jalankan, baca error-nya, perbaiki satu hal, jalankan
lagi. Kode di bawah tidak menyertakan komentar header di awal file; nomor baris
di pesan error ikut menghitungnya.

## Soal 1 — Namai error-nya

**Soal.** Kenali tipe error-nya, lalu perbaiki baris itu supaya mencetak
`Hello, Keiko`.

**Cara berpikir.** Jalankan file-nya dan baca baris terakhir pesannya.
Kata sebelum `:` adalah tipe error-nya.

**Solusi.** Baris starter-nya adalah:

```python
print("Hello, " + player_name)
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/10/homework/01-name-the-error.py", line 9, in <module>
    print("Hello, " + player_name)
                      ^^^^^^^^^^^
NameError: name 'player_name' is not defined
```

Tipe error-nya `NameError`. `player_name` tidak salah eja; nama itu tidak
pernah dibuat, jadi Python tidak mengenalnya. (Bab 11 menunjukkan cara membuat
nama seperti ini.) Tidak ada `Did you mean`, karena Python tidak tahu nama
yang mirip.

Teks yang harus muncul adalah `Keiko`, jadi tulis sebagai string:

```python
print("Hello, " + "Keiko")

# error type: NameError
```

Output:

```text
Hello, Keiko
```

`print("Hello, Keiko")` juga sama baiknya.

**Kesalahan umum.**

- Menulis `print("Hello, " + Keiko)`. Tanpa tanda kutip, `Keiko` adalah nama,
  bukan teks, dan Python berhenti dengan
  `NameError: name 'Keiko' is not defined`.
- Lupa spasi setelah koma di `"Hello, "`. `+` tidak menambahkan apa-apa, jadi
  hasilnya akan `Hello,Keiko`.

## Soal 2 — Perbaiki tanda kutipnya

**Soal.** Perbaiki unterminated string literal.

**Cara berpikir.** Pesannya berkata `unterminated string literal`, dan
`^` menunjuk tanda kutip pembuka. String-nya punya awal tapi tidak punya
akhir. Cari di mana teksnya berakhir dan taruh tanda kutip penutup di sana.

**Solusi.**

```python
print("A wizard is never late.")
```

Output:

```text
A wizard is never late.
```

Satu-satunya perubahan adalah `"` penutup sebelum `)`.

**Kesalahan umum.**

- Menaruh tanda kutip setelah `)`: `print("A wizard is never late.)"`. Maka
  `)` menjadi bagian dari teks, `print(` tidak pernah ditutup, dan Python
  berhenti dengan `SyntaxError: '(' was never closed`. Tanda kutip penutup ada
  di akhir *teks*, sebelum tanda kurung penutup.

## Soal 3 — Perbaiki typo-nya

**Soal.** Spasi nyasar di awal sebuah baris menyebabkan `IndentationError`.

**Cara berpikir.** Pesannya menyebut barisnya, dan tipe error-nya
mengatakan masalahnya ada di indentasi: spasi di awal baris. Tidak ada baris
yang berada di bawah sesuatu, jadi setiap baris dimulai di tepi kiri.

**Solusi.** Saat starter-nya dijalankan hasilnya:

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/10/homework/03-fix-the-typo.py", line 12
    print("Key found")
IndentationError: unexpected indent
```

Baris 12 diawali dua spasi. Hapus keduanya:

```python
print("Level 1")
print("Key found")
print("Door open")
```

Output:

```text
Level 1
Key found
Door open
```

**Kesalahan umum.**

- Hanya menghapus satu dari dua spasi itu. Satu spasi tetap indentasi, dan
  Python melaporkan error yang sama lagi.
- Menambahkan spasi ke baris-baris lain supaya semuanya sama. Akibatnya baris
  pertama ikut menjorok, dan Python berhenti dengan
  `IndentationError: unexpected indent` di baris 11.

## Tantangan — Tiga sekaligus

**Soal.** Tiga kesalahan, masing-masing satu jenis, diperbaiki satu per satu.

**Cara berpikir.** Python memeriksa seluruh file untuk syntax error
sebelum menjalankan apa pun. Tanda kutip yang hilang dan titik dua yang hilang
adalah syntax error, jadi keduanya dilaporkan lebih dulu.
`prnt` yang salah eja adalah `NameError`, yang baru muncul saat baris itu
dijalankan, jadi ia muncul terakhir, walaupun letaknya di atas baris `if`.

**Solusi.** Percobaan 1:

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/10/homework/04-three-in-a-row.py", line 12
    print("Starting up)
          ^
SyntaxError: unterminated string literal (detected at line 12)
```

Tambahkan `"` penutup setelah `Starting up`. Percobaan 2:

Output:

```text
  File "/home/keiko/Workspace/Python/exercises/10/homework/04-three-in-a-row.py", line 14
    if True
           ^
SyntaxError: expected ':'
```

Tambahkan `:` setelah `if True`. Percobaan 3: file-nya sekarang bisa dibaca,
jadi mulai dijalankan. Baris pertama berjalan, lalu baris kedua gagal.

Output:

```text
Starting up
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/10/homework/04-three-in-a-row.py", line 13, in <module>
    prnt("Working")
    ^^^^
NameError: name 'prnt' is not defined. Did you mean: 'print'?
```

Ganti `prnt` menjadi `print`. Kode yang sudah diperbaiki:

```python
print("Starting up")
print("Working")
if True:
    print("done")
```

Output:

```text
Starting up
Working
done
```

**Kesalahan umum.**

- Memperbaiki ketiganya sekaligus lalu kehilangan jejak perubahan mana yang
  melakukan apa. Satu error, satu perbaikan, jalankan lagi, bahkan kalau kamu
  merasa sudah melihat semuanya.
- Menghapus empat spasi di depan `print` terakhir. Baris di bawah `if` harus
  menjorok; tanpa spasi itu Python berhenti dengan
  `IndentationError: expected an indented block after 'if' statement on line 14`.

## Selesai?

Itulah akhir Bagian 2. Kamu sudah bisa meng-install dan menjalankan Python,
mencetak persis apa yang kamu mau, memberi komentar pada kodemu, dan membaca
error dari Python. Mini-proyek Bagian 2,
[Banner Nama](project-01-name-banner.html), memakai kemampuan `print`-mu untuk
membuat gambar dari teks. Setelah itu Bagian 3 membahas variabel, string,
angka, dan input.
