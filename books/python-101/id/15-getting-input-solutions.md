# 15. Mendapatkan input — Solusi pekerjaan rumah

File solusi `.py` ada di `exercises/15/homework/solutions/`.

## Soal 1 — Sapa dengan nama

**Soal.** Minta nama dengan `input()`, buang spasi di sekitarnya,
sapa dengan tanda seru.

**Cara berpikir.** Dua baris: baca namanya, lalu cetak sapaannya.
Prompt-nya masuk ke dalam `input()`, dan `.strip()` bisa langsung
ditaruh setelah `input()` karena `input()` memberi string. Tanda seru
adalah teks biasa di dalam f-string, setelah nama.

**Solusi.**

```python
name = input("First name: ").strip()
print(f"Hello, {name}!")
```

Baris yang diketik adalah dua spasi, `Keiko`, satu spasi.

Input:

```text
  Keiko 
```

Output:

```text
First name:   Keiko 
Hello, Keiko!
```

**Kesalahan umum.**

- Lupa spasi di akhir prompt. `"First name:"` membuat jawaban menempel
  pada titik dua.
- Menulis `name.strip()` di barisnya sendiri. Itu memberi salinan yang
  sudah dibersihkan lalu membuangnya; `name` tetap berisi spasi. Pakai
  `name = name.strip()` atau strip di baris `input()`.

## Soal 2 — Jumlah dua angka

**Soal.** Baca dua bilangan bulat; cetak `a + b = c`.

**Cara berpikir.** Dua prompt, dua pembacaan, masing-masing dibungkus
`int()` supaya nilainya berupa angka. Jumlahkan ke variabel ketiga.
Baris output mencampur teks biasa (` + ` dan ` = `) dengan tiga nilai,
jadi f-string dengan tiga slot membuatnya.

**Solusi.**

```python
a = int(input("First number:  "))
b = int(input("Second number: "))

c = a + b
print(f"{a} + {b} = {c}")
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
3 + 4 = 7
```

**Kesalahan umum.**

- Tidak memakai `int()`. Nilainya tetap string, dan `+`
  menggabungkannya: `"3" + "4"` adalah `"34"`, jadi output-nya
  `3 + 4 = 34`.
- Membungkus prompt dengan `int()`, bukan membungkus `input()`:
  `input(int("First number:  "))`. `int()` menerima teks prompt dan
  memunculkan `ValueError` sebelum apa pun diketik.

## Soal 3 — Level yang tersisa

**Soal.** Baca level saat ini dan cetak berapa level lagi sampai 50.

**Cara berpikir.** Baca, ubah, kurangi, cetak. Level yang tersisa
adalah level tertinggi dikurangi level saat ini: `50 - level`. Simpan
di variabel dengan nama yang jelas, lalu pakai di f-string.

**Solusi.**

```python
level = int(input("Your current level: "))

levels_left = 50 - level
print(f"{levels_left} levels to go until level 50.")
```

Input:

```text
7
```

Output:

```text
Your current level: 7
43 levels to go until level 50.
```

**Kesalahan umum.**

- Menulis `level - 50`. Untuk level 7 hasilnya `-43`. Pengurangan
  bergantung pada urutan: level tertinggi di depan, `50 - level`.
- Lupa `int()`. `50 - "7"` adalah `TypeError`: Python tidak bisa
  mengurangi angka dengan string.

## Tantangan — Rata-rata skor

**Soal.** Baca skor tiga ronde; cetak total dan rata-ratanya dengan
satu desimal.

**Cara berpikir.** Tiga prompt, tiga pembacaan dengan `int()`. Total
adalah ketiga skor dijumlahkan. Rata-rata adalah total dibagi 3, dan
`/` selalu memberi float. Hitung totalnya dulu lalu bagi, supaya tidak
ada keraguan soal urutan operasi. `:.1f` menampilkan satu desimal.

**Solusi.**

```python
round1 = int(input("Round 1 score: "))
round2 = int(input("Round 2 score: "))
round3 = int(input("Round 3 score: "))

total = round1 + round2 + round3
average = total / 3

print(f"Total: {total}")
print(f"Average: {average:.1f}")
```

Input:

```text
120
95
110
```

Output:

```text
Round 1 score: 120
Round 2 score: 95
Round 3 score: 110
Total: 325
Average: 108.3
```

**Kesalahan umum.**

- Menulis `round1 + round2 + round3 / 3` dalam satu baris. Pembagian
  dikerjakan sebelum penjumlahan, jadi hanya `round3` yang dibagi:
  hasilnya untuk skor di atas `251.7`. Pakai tanda kurung,
  `(round1 + round2 + round3) / 3`, atau variabel `total`.
- Memakai `//`, bukan `/`. Floor division membuang desimalnya, jadi
  rata-ratanya tampil `108.0`.
- Menamai variabel `round`. Itu menutupi fungsi bawaan `round()` dari
  Bab 13 untuk sisa program. `round1` aman.

## Selesai?

Semua bab Bagian 3 sudah selesai. Mini-proyeknya,
[Lembar Karakter](project-02-character-sheet.html), memakai Bab 11
sampai 15.
