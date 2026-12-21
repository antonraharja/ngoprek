# Mini-proyek Bagian 3: Lembar Karakter

Proyek ini memakai Bagian 3: variabel, f-string dan format spec,
aritmetika, dan input keyboard.

Program ini mengajukan beberapa pertanyaan kepada pemain tentang
karakter game-nya, lalu mencetak lembar karakter berisi setiap jawaban
ditambah satu nilai yang dihitung sendiri oleh program.

## Apa yang perlu dibuat

Sebuah program yang, ketika dijalankan:

1. Meminta lima informasi tentang sebuah karakter:
    - **Name** (teks)
    - **Class** (teks, misalnya Warrior, Mage, Rogue)
    - **Level** (bilangan bulat)
    - **HP** (bilangan bulat, hit point)
    - **MP** (bilangan bulat, magic point)
2. Menghitung nilai bernama **Power** dengan rumus ini:

    ```python
    power = hp + mp * 2 + level * 10
    ```

3. Mencetak lembar karakter di dalam kotak.

Program yang sudah jadi berjalan seperti ini.

Input:

```text
Keiko
Mage
7
95
60
```

Output:

```text
Name:  Keiko
Class: Mage
Level: 7
HP:    95
MP:    60
+--------------------------------------+
| CHARACTER SHEET                      |
+--------------------------------------+
| Name : Keiko                         |
| Class: Mage                          |
| Level: 7                             |
| HP   : 95                            |
| MP   : 60                            |
| Power: 285                           |
+--------------------------------------+
```

Kotaknya tidak harus sama persis. Yang penting setiap nilai muncul
dengan label dan baris Power menunjukkan nilai hasil hitungan. Kotak
tanpa `|` di sisi kanan sudah cukup untuk versi pertama.

## File

Versi starter dan versi jadi ada di
`projects/02-character-sheet/`:

- `starter.py`: langkah-langkahnya sebagai komentar, dengan pertanyaan
  pertama sudah ditulis. Lengkapi supaya lembarnya tercetak di akhir.
- `finished.py`: versi yang sudah jalan. Lihat setelah mencoba versimu
  sendiri.

Jalankan dengan:

```bash
python projects/02-character-sheet/starter.py
```

## Petunjuk

- Setiap pertanyaan adalah `input("Label: ")`. Bungkus nilai yang akan
  dihitung dengan `int()`, misalnya `hp = int(input("HP:    "))`.
  Tambahkan `.strip()` pada jawaban teks (Bab 15).
- Prompt di contoh punya spasi tambahan (`"HP:    "`) supaya setiap
  jawaban mulai di kolom yang sama. Spasi tambahan itu hanya untuk
  tampilan.
- Urutan operasi (Bab 13) mengerjakan perkalian di rumus Power lebih
  dulu. Untuk HP 95, MP 60 dan level 7 hasilnya `95 + 120 + 70`, yaitu
  `285`. Periksa programmu dengan angka itu.
- `class` adalah keyword (Bab 11), jadi tidak bisa dipakai sebagai
  nama variabel. Pakai `char_class`.
- Garis tepinya `"+" + "-" * 38 + "+"`: 40 karakter.
- Untuk `|` di sisi kanan, beri setiap nilai lebar tetap dengan format
  spec (Bab 12). `"| Name : "` panjangnya 9 karakter dan `" |"` 2, jadi
  nilainya mendapat 40 - 9 - 2 = 29: `f"| Name : {name:29} |"`. Angka
  secara bawaan ke kanan; `{hp:<29}` menaruhnya di kiri seperti teks.
  Baris judul tidak punya label: isinya `"| "` ditambah 36 ditambah
  `" |"`, jadi judulnya mendapat `{title:36}`.

## Tambahan

Kalau lembarnya sudah jalan, coba satu atau beberapa dari ini:

- Tambahkan baris **Luck** dengan angka acak dari 1 sampai 6 (tambahkan
  `import random` di bagian atas; Bab 13).
- Tambahkan baris **Initial** dengan huruf pertama nama dalam huruf
  kapital (Bab 12 dan 14).
- Cetak class dalam huruf kapital dengan `.upper()`.

## Yang belum boleh dipakai

- `if`. Setiap baris lembar dicetak setiap kali.
- Loop. Tulis setiap pertanyaan di barisnya sendiri.
- Fungsi buatanmu sendiri. Fungsi bawaan (`input`, `print`, `int`,
  `str`, `len`) dan method string boleh dipakai.

## Selesai?

Kalau lembarnya menunjukkan setiap nilai dengan label dan baris Power
benar, kamu selesai. Lanjut ke
[Bab 16 — if / elif / else](16-if-elif-else.html).
