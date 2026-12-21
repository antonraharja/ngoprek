# 19. Nested loop — Solusi Pekerjaan Rumah

File solusi `.py` ada di `exercises/19/homework/solutions/`.

## Soal 1 — Persegi panjang tanda pagar

**Soal.** Blok `#` selebar 5 dan setinggi 3.

**Cara berpikir.** Loop luar = baris (3). Loop dalam = kolom (5): bangun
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

**Cara berpikir.** Loop luar memilih `x`; untuk setiap `x`, loop dalam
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

## Soal 3 — Tabel perkalian dengan judul

**Soal.** Grid perkalian 5×5 dengan baris judul dan kolom judul.

**Cara berpikir.** Dua bagian. Baris judul cukup satu loop biasa:
mulai string-nya dengan `"x\t"` lalu tambahkan setiap nomor kolom dan sebuah
tab. Grid-nya adalah nested loop dari bab ini dengan kedua range sampai 5,
tetapi string setiap baris diawali nomor barisnya, bukan string kosong.
`range(1, 6)` berhenti sebelum 6, jadi menghasilkan 1 sampai 5.

**Solusi.**

```python
header = "x\t"
for col in range(1, 6):
    header = header + str(col) + "\t"
print(header)

for row in range(1, 6):
    line = str(row) + "\t"
    for col in range(1, 6):
        line = line + str(row * col) + "\t"
    print(line)
```

Output:

```text
x	1	2	3	4	5	
1	1	2	3	4	5	
2	2	4	6	8	10	
3	3	6	9	12	15	
4	4	8	12	16	20	
5	5	10	15	20	25	
```

**Kesalahan umum.**

- Tidak memakai `str()`. `line + row * col` mencoba menggabungkan string dan
  angka, dan Python berhenti dengan
  `TypeError: can only concatenate str (not "int") to str`.
- Mencetak judul di dalam loop luar. Judulnya lalu muncul di atas setiap
  baris, bukan sekali di atas.
- Memulai setiap baris dengan `line = ""`. Hasil perkaliannya benar, tetapi
  nomor baris di kiri hilang dan kolomnya tidak lagi tepat di bawah judulnya.

## Tantangan — Segitiga rata kanan

**Soal.** Segitiga 6 baris di tepi kanan, di mana baris `n` punya `6 - n`
spasi dan `n` bintang, lalu terbalik.

**Cara berpikir.** Setiap baris adalah spasi diikuti bintang, jadi loop
luar berisi dua loop di dalam berturut-turut. Jumlah spasi turun saat jumlah
bintang naik, dan keduanya selalu berjumlah 6: `range(6 - row)` untuk spasi,
`range(row)` untuk bintang. Untuk membalik segitiganya, buat loop luar
menghitung mundur alih-alih naik (langkah negatif, Bab 18); loop di dalamnya
tetap sama.

**Solusi.**

```python
# growing
for row in range(1, 7):
    line = ""
    for space in range(6 - row):
        line = line + " "
    for star in range(row):
        line = line + "*"
    print(line)

# shrinking
for row in range(6, 0, -1):
    line = ""
    for space in range(6 - row):
        line = line + " "
    for star in range(row):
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

**Kesalahan umum.**

- Menambahkan bintang sebelum spasi. Segitiganya lalu bersandar di tepi kiri,
  dan spasi di akhir setiap baris tidak terlihat.
- Memakai `range(6)` untuk spasi. Setiap baris mendapat enam spasi, jadi
  bintangnya tidak sejajar di kanan.
- Menulis `range(6, 0)` tanpa `-1`. Range-nya kosong dan bagian kedua tidak
  mencetak apa pun.

## Selesai?

Kamu bisa membangun grid dan bentuk dari loop di dalam loop. Bab terakhir
Bagian 4, **Pola loop**, menamai pekerjaan yang paling sering dilakukan loop:
menjumlahkan, menghitung, mencari, dan menandai.
