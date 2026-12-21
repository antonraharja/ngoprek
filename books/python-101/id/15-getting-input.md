# 15. Mendapatkan input

Sejauh ini setiap nilai ditulis di dalam kode, jadi program melakukan
hal yang sama setiap kali dijalankan. Bab ini memperkenalkan `input()`,
yang menghentikan program sejenak, menunggu pemain mengetik satu baris,
dan memberikan apa yang diketik kepada program.

## `input()` — membaca satu baris

`input()` menunggu sampai pemain mengetik sesuatu dan menekan
**Enter**. Ia mengembalikan teks yang diketik sebagai **string**, tanpa
Enter-nya. Simpan di variabel supaya bisa dipakai:

```python
print("What is your name?")
name = input()
print(f"Hello, {name}")
```

Saat program ini dijalankan, pertanyaannya muncul dan kursor berkedip di
baris berikutnya. Tidak terjadi apa-apa lagi sampai kamu mengetik dan
menekan Enter.

Input:

```text
Keiko
```

Output:

```text
What is your name?
Keiko
Hello, Keiko
```

Blok `Input:` menunjukkan apa yang kamu ketik; blok `Output:`
menunjukkan seluruh layar sesudahnya, termasuk ketikanmu, karena
terminal menampilkan tombol yang kamu tekan.

::: try-this
Jalankan `exercises/15/01-read-name.py` dua kali dengan nama berbeda.
Perhatikan sapaannya berubah, padahal kodenya sama.
:::

## Bertanya di baris yang sama

`input()` bisa mencetak pertanyaannya sendiri. Teks di dalam tanda
kurungnya adalah **prompt**: `input()` mencetaknya, lalu menunggu
dengan kursor tepat setelahnya, di baris yang sama:

```python
name = input("What is your name? ")
print(f"Hello, {name}")
```

Input:

```text
Keiko
```

Output:

```text
What is your name? Keiko
Hello, Keiko
```

Bandingkan kedua program. Dengan `print()` lalu `input()`, jawaban ada
di barisnya sendiri. Dengan `input("...")`, jawaban mengikuti
pertanyaannya. Akhiri prompt dengan spasi, kalau tidak jawabannya
menempel pada tanda tanya: `What is your name?Keiko`.

::: try-this
Jalankan `exercises/15/02-prompt-same-line.py`. Lalu hapus spasi di
akhir prompt-nya dan jalankan lagi untuk melihat bedanya.
:::

## Membersihkan jawaban dengan `.strip()`

Pemain mungkin mengetik spasi sebelum atau sesudah jawaban tanpa
sadar. Spasi itu ikut masuk ke string. `.strip()` (Bab 14)
membuangnya:

```python
name = input("Name: ")
print(f"[{name}]")

name = name.strip()
print(f"[{name}]")
```

Baris yang diketik adalah tiga spasi, `Keiko`, dua spasi.

Input:

```text
   Keiko  
```

Output:

```text
Name:    Keiko  
[   Keiko  ]
[Keiko]
```

Kurung siku menunjukkan di mana string-nya mulai dan berakhir. Kedua
langkah muat dalam satu baris: `name = input("Name: ").strip()`.
Method-nya berjalan pada string yang dikembalikan `input()`.

::: try-this
Jalankan `exercises/15/05-strip.py` dan ketik namamu dengan spasi
sebelum dan sesudahnya. Lalu ubah f-string kedua supaya juga
menampilkan nama dalam huruf kapital.
:::

## Membaca angka

`input()` selalu memberi **string**, bahkan kalau pemain mengetik
digit. Untuk menghitung, ubah menjadi angka dengan `int()` atau
`float()` (Bab 13):

```python
text = input("Enter a number: ")
n = int(text)
print(f"Twice that is {n * 2}")
```

Input:

```text
7
```

Output:

```text
Enter a number: 7
Twice that is 14
```

Kedua langkah bisa ditulis dalam satu baris:
`n = int(input("Enter a number: "))`. Python menjalankan pemanggilan
di dalam lebih dulu: `input()` memberi string `"7"`, dan `int()`
mengubahnya menjadi `7`.

Kalau pemain mengetik sesuatu yang bukan bilangan bulat, `int()`
menghentikan program dengan `ValueError`:

Input:

```text
seven
```

Output:

```text
Enter a number: seven
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/15/03-read-number.py", line 9, in <module>
    n = int(text)
ValueError: invalid literal for int() with base 10: 'seven'
```

Baris terakhir menunjukkan teks persis yang diketik, `'seven'`. Untuk
sekarang, ketik angka saat program memintanya. Bab 18 menunjukkan cara
bertanya lagi sampai jawabannya berupa angka.

::: try-this
Jalankan `exercises/15/03-read-number.py` tiga kali: ketik `7`, lalu
`seven`, lalu `7.5`. Baca mana yang crash dan kenapa.
:::

## Membaca beberapa nilai

Panggil `input()` sekali untuk setiap nilai:

```python
a = int(input("First number:  "))
b = int(input("Second number: "))
print(f"Sum: {a + b}")
```

Input:

```text
3
4
```

Output:

```text
First number:  3
Second number: 4
Sum: 7
```

Setiap pemanggilan menunggu sendiri-sendiri. Program tidak lanjut ke
baris berikutnya sampai Enter ditekan. Spasi tambahan setelah
`First number:` membuat kedua jawaban sejajar.

::: try-this
Buka `exercises/15/04-read-two.py`. Tambahkan satu baris yang juga
mencetak selisih `a - b`, lalu jalankan dengan angka yang lebih besar
di urutan kedua.
:::

## Menghentikan program yang sedang menunggu

Program yang menunggu di `input()` akan menunggu selamanya. Untuk
menghentikannya, klik di terminal lalu tekan **Ctrl + C**. Python
berhenti dengan `KeyboardInterrupt`:

Output:

```text
What is your name? ^CTraceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/15/02-prompt-same-line.py", line 7, in <module>
    name = input("What is your name? ")
KeyboardInterrupt
```

`KeyboardInterrupt` berarti "dihentikan dari keyboard". Itu bukan bug
di kodemu. Di Ubuntu terminal menampilkan `^C` di tempat kamu menekan
tombolnya. Ctrl + C bekerja untuk program apa pun yang sedang berjalan,
dan itu membantu kalau sebuah program berjalan lebih lama dari yang kamu
mau.

## Pekerjaan Rumah

Starter pekerjaan rumah ada di `exercises/15/homework/`.

::: homework
### Soal 1 — Sapa dengan nama

Buka `exercises/15/homework/01-greet-by-name.py`. Minta nama depan
dengan `input()`, buang spasi di sekitarnya, lalu cetak
`Hello, <name>!`. Tanda seru termasuk bagian output-nya.

### Soal 2 — Jumlah dua angka

Buka `exercises/15/homework/02-sum-of-two.py`. Minta dua bilangan bulat
(satu prompt untuk masing-masing), ubah masing-masing dengan `int()`,
lalu cetak jumlahnya seperti ini:

```text
3 + 4 = 7
```

dengan angka yang diketik.

### Soal 3 — Level yang tersisa

Buka `exercises/15/homework/03-levels-to-go.py`. Level tertinggi di
game adalah 50. Minta level pemain saat ini dan cetak:

```text
43 levels to go until level 50.
```

dengan angka yang benar untuk level yang diketik.

### Tantangan — Rata-rata skor

Buka `exercises/15/homework/04-average-score.py`. Minta skor tiga
ronde (bilangan bulat, satu prompt untuk masing-masing). Cetak total
dan rata-rata skornya, rata-ratanya dengan satu desimal:

```text
Total: 325
Average: 108.3
```

Perhatikan urutan operasi dari Bab 13.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](15-getting-input-solutions.html).
