# 19. Nested loop

Sebuah loop mengulang sebuah blok. Bagaimana jika blok itu berisi loop *lain*?
Itulah **nested loop**: loop dalam berjalan sampai habis pada *setiap* putaran
loop luar. Nested loop membangun grid, tabel, dan apa saja yang punya baris dan
kolom.

## Sebuah loop di dalam loop

Letakkan satu `for` di dalam `for` lain. Loop dalam selesai dulu sebelum loop
luar lanjut:

```python
for outer in range(1, 4):
    for inner in range(1, 3):
        print(outer, inner)
```

Output:

```text
1 1
1 2
2 1
2 2
3 1
3 2
```

Ikuti urutannya. Selama `outer` bernilai `1`, loop dalam berjalan melalui `1`
dan `2`. Lalu `outer` menjadi `2` dan loop dalam berjalan lagi dari awal. Itu
`3 × 2 = 6` kali `print` berjalan.

::: warn
Beri kedua variabel loop nama yang **berbeda**. Kalau keduanya `i`, loop luar
tetap berjalan tiga putaran penuh, karena `for` mengambil angka berikutnya dari
range, bukan dari `i`. Tetapi setelah loop dalam selesai, `i` berisi nilai
terakhir loop dalam, jadi baris setelah loop dalam yang memakai `i` mendapat
angka yang salah. `row`/`col` atau `i`/`j` adalah pasangan yang umum.
:::

::: try-this
Buka `exercises/19/02-same-name.py`. Kedua loop memakai `i`. Jalankan dan
lihat baris yang tercetak setelah setiap loop dalam. Lalu ganti nama variabel
luar menjadi `row`, cetak `row` di baris itu, dan jalankan lagi.
:::

## Membangun satu baris sekaligus

Satu nilai per baris jarang cocok untuk grid. Triknya: loop **luar** menangani
baris; loop **dalam** membangun satu string, yang dicetak ketika barisnya
selesai. `"\t"` adalah karakter tab dari Bab 12; karakter ini menyejajarkan
angka-angka dalam kolom.

```python
for row in range(1, 4):
    line = ""
    for col in range(1, 4):
        line = line + str(row * col) + "\t"
    print(line)
```

Hasilnya adalah grid perkalian 3×3.

Output:

```text
1	2	3	
2	4	6	
3	6	9	
```

Perhatikan `line = ""` berada *di dalam* loop luar tetapi *di luar* loop
dalam. String itu mulai kosong untuk setiap baris, terisi di loop dalam, dan
dicetak setelahnya.

::: try-this
Buka `exercises/19/01-grid.py`. Ubah `row * col` menjadi `row + col` untuk
membuat grid penjumlahan. Angka mana yang paling sering muncul?
:::

## Segitiga dengan range dalam yang berubah

Range dalam bisa bergantung pada variabel luar. Jalankan dari `1` sampai `row`
dan kamu mendapat segitiga:

```python
for row in range(1, 5):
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
```

Baris 1 menjalankan `range(1, 2)`, sekali; baris 4 menjalankan `range(1, 5)`,
empat kali. Bentuknya muncul dari angka-angkanya.

## Berapa kali bloknya berjalan?

Kalikan jumlahnya. Loop luar 10 kali yang membungkus loop dalam 10 kali
menjalankan blok dalam `10 × 10 = 100` kali. Angkanya cepat membesar: tiga
nested loop masing-masing 100 kali menjalankan blok terdalam sejuta kali.

## Pekerjaan Rumah

File pekerjaan rumah ada di `exercises/19/homework/`.

::: homework
### Soal 1 — Persegi panjang tanda pagar

Buka `exercises/19/homework/01-rectangle.py`. Dengan nested loop, cetak
persegi panjang `#` selebar 5 dan setinggi 3:

```text
#####
#####
#####
```

`"#" * 5` dari Bab 12 membuat satu baris dalam satu langkah; di sini, buat
dengan loop di dalam untuk melatih nested loop.

### Soal 2 — Pasangan koordinat

Buka `exercises/19/homework/02-coords.py`. Cetak setiap pasangan `(x, y)`
untuk `x` dan `y` dari 1 sampai 3, satu per baris: `(1, 1)`, `(1, 2)`, dan
seterusnya. Sembilan baris.

### Soal 3 — Tabel perkalian dengan judul

Buka `exercises/19/homework/03-times-table.py`. Cetak grid perkalian dari
`1×1` sampai `5×5` dengan label, dengan tab setelah setiap nilai. Baris
pertama adalah judul: `x`, lalu angka 1 sampai 5. Setiap baris sesudahnya
diawali nomor barisnya, lalu lima hasil perkaliannya:

```text
x	1	2	3	4	5	
1	1	2	3	4	5	
2	2	4	6	8	10	
3	3	6	9	12	15	
4	4	8	12	16	20	
5	5	10	15	20	25	
```

### Tantangan — Segitiga rata kanan

Buka `exercises/19/homework/04-triangle.py`. Cetak segitiga `*` setinggi 6
baris yang bersandar di tepi kanan: baris `n` punya `6 - n` spasi, lalu `n`
bintang.

```text
     *
    **
   ***
  ****
 *****
******
```

Buat setiap baris dengan loop di dalam, satu untuk spasi dan satu untuk
bintang, bukan dengan `*` pada string. Sebagai tambahan, lalu cetak terbalik:
6 bintang di baris pertama, 1 di baris terakhir, tetap di tepi kanan.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](19-nested-loops-solutions.html).
