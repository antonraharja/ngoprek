# 19. Nested loop — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/19/homework/solutions/`.

## Soal 1 — Persegi panjang tanda pagar

**Soal.** Blok `#` selebar 5 dan setinggi 3.

**Cara memikirkannya.** Loop luar = baris (3). Loop dalam = kolom (5): bangun
satu baris berisi lima `#`, lalu cetak.

**Solusi.**

```python
for row in range(1, 4):
    line = ""
    for col in range(1, 6):
        line = line + "#"
    print(line)
```

Output:

```text
#####
#####
#####
```

**Kesalahan umum.**

- Meletakkan `line = ""` sebelum loop luar. String-nya tidak pernah mulai dari
  awal lagi, jadi baris-barisnya sepanjang 5, 10, dan 15 karakter.
- Menukar kedua range. `range(1, 6)` di luar dan `range(1, 4)` di dalam
  memberikan persegi panjang selebar 3 dan setinggi 5.

## Soal 2 — Pasangan koordinat

**Soal.** Cetak setiap `(x, y)` untuk x dan y dari 1 sampai 3.

**Cara memikirkannya.** Loop luar memilih `x`; untuk setiap `x`, loop dalam
melalui setiap `y`. f-string (Bab 11) menaruh kedua angka di antara tanda
kurung.

**Solusi.**

```python
for x in range(1, 4):
    for y in range(1, 4):
        print(f"({x}, {y})")
```

Output:

```text
(1, 1)
(1, 2)
(1, 3)
(2, 1)
(2, 2)
(2, 3)
(3, 1)
(3, 2)
(3, 3)
```

**Kesalahan umum.**

- Memakai `x` untuk kedua loop. f-string-nya lalu mencetak nilai dalam dua
  kali, seperti `(1, 1)`, `(2, 2)`, `(3, 3)`, ... Setiap loop butuh variabelnya
  sendiri.

## Soal 3 — Tabel perkalian

**Soal.** Grid perkalian 5×5.

**Cara memikirkannya.** Ini grid 3×3 dari bab ini dengan kedua range sampai 5.
`range(1, 6)` berhenti sebelum 6, jadi memberikan 1 sampai 5.

**Solusi.**

```python
for row in range(1, 6):
    line = ""
    for col in range(1, 6):
        line = line + str(row * col) + "\t"
    print(line)
```

Output:

```text
1	2	3	4	5	
2	4	6	8	10	
3	6	9	12	15	
4	8	12	16	20	
5	10	15	20	25	
```

**Kesalahan umum.**

- Tidak memakai `str()`. `line + row * col` mencoba menggabungkan string dan
  angka, dan Python berhenti dengan
  `TypeError: can only concatenate str (not "int") to str`.
- Menulis `range(1, 5)`, yang berhenti di 4 dan memberikan grid 4×4.

## Tantangan — Segitiga siku-siku

**Soal.** Segitiga 6 baris di mana baris `n` punya `n` bintang, lalu terbalik.

**Cara memikirkannya.** Loop dalam berjalan sebanyak `row` kali, jadi jumlah
bintangnya mengikuti nomor baris. Untuk membalik segitiganya, buat loop luar
menghitung mundur, bukan naik (langkah negatif, Bab 18).

**Solusi.**

```python
# growing
for row in range(1, 7):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)

# shrinking
for row in range(6, 0, -1):
    line = ""
    for star in range(1, row + 1):
        line = line + "*"
    print(line)
```

Output:

```text
*
**
***
****
*****
******
******
*****
****
***
**
*
```

Kedua bagian hanya berbeda pada arah loop luar: `range(1, 7)` naik,
`range(6, 0, -1)` turun. Loop dalamnya sama.

**Kesalahan umum.**

- Memakai range dalam yang tetap `range(1, 7)` alih-alih `range(1, row + 1)`.
  Range dalam yang tetap memberikan persegi panjang; segitiga muncul karena
  jumlah putaran dalam diikat ke baris saat ini.
- Menulis `range(6, 0)` tanpa `-1`. Range-nya kosong dan bagian kedua tidak
  mencetak apa pun.

## Selesai?

Kamu bisa membangun grid dan bentuk dari loop di dalam loop. Bab terakhir
Bagian 4, **Pola loop**, menamai pekerjaan yang paling sering dilakukan loop:
menjumlahkan, menghitung, mencari, dan menandai.
