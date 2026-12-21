# 19. Nested loop

Loop mengulang sebuah blok. Bagaimana kalau blok itu berisi loop *lain*?
Itulah **nested loop**: loop dalam berjalan penuh pada *setiap* putaran
loop luar. Nested loop membuat kisi, tabel, dan apa pun yang punya baris
dan kolom.

## Loop di dalam loop

Taruh satu `for` di dalam `for` lain. Loop dalam selesai sebelum loop luar
bergerak:

```go
for outer := 1; outer <= 3; outer++ {
	for inner := 1; inner <= 2; inner++ {
		fmt.Println(outer, inner)
	}
}
```

Output:

    1 1
    1 2
    2 1
    2 2
    3 1
    3 2

Ikuti urutannya. Selama `outer` bernilai `1`, loop dalam berjalan (`1`, `2`). Lalu
`outer` menjadi `2` dan loop dalam berjalan lagi. Itu `3 × 2 = 6` kali jalan.

::: warn
Beri kedua variabel loop nama yang **berbeda**. `row`/`col` atau `i`/`j` adalah
pasangan yang umum. Memakai `i` untuk keduanya bisa dikompilasi, tetapi `i` di dalam
adalah variabel baru yang menyembunyikan `i` di luar, sehingga di dalam loop dalam
kamu tidak bisa membaca hitungan luar:

```go
for i := 1; i <= 2; i++ {
	for i := 1; i <= 2; i++ {
		fmt.Println("inner", i)
	}
	fmt.Println("outer", i)
}
```

Output:

    inner 1
    inner 2
    outer 1
    inner 1
    inner 2
    outer 2
:::

## Membangun satu baris sekaligus

Satu nilai per baris jarang cocok untuk kisi. Trik yang biasa: loop **luar**
menangani baris; loop **dalam** membangun satu string, yang dicetak ketika barisnya
selesai. `+=` menambah ke string, dan `strconv.Itoa` dari Bab 14 mengubah setiap angka
menjadi teks:

```go
for row := 1; row <= 3; row++ {
	line := ""
	for col := 1; col <= 3; col++ {
		line += strconv.Itoa(row*col) + "\t"
	}
	fmt.Println(line)
}
```

Hasilnya kisi perkalian 3×3.

Output:

    1       2       3
    2       4       6
    3       6       9

Perhatikan `line := ""` berada *di dalam* loop luar tetapi *di luar* loop
dalam. Ia diatur ulang setiap baris, terisi di loop dalam, lalu dicetak. `"\t"` dari
Bab 12 menaruh tab setelah setiap angka, yang membuat kolomnya sejajar.

::: try-this
Buka `exercises/19/01-grid.go`. File ini mencetak kisi 3×3. Ubah hanya dua nilai akhirnya
untuk membuatnya 5×5.
:::

## Segitiga dengan loop dalam yang berubah

Kondisi loop dalam bisa bergantung pada variabel luar. Jalankan dari `1` sampai
`row` dan kamu mendapat segitiga:

```go
for row := 1; row <= 4; row++ {
	line := ""
	for star := 1; star <= row; star++ {
		line += "*"
	}
	fmt.Println(line)
}
```

Output:

    *
    **
    ***
    ****

Baris 1 menjalankan loop dalam sekali; baris 4 menjalankannya empat kali. Bentuknya
datang dari hitungannya.

::: note
`strings.Repeat("*", row)` dari Bab 14 bisa membangun setiap baris dalam satu panggilan.
Menulis loop-nya sendiri adalah latihannya di sini, dan banyak kisi punya baris yang
tidak bisa dibangun `strings.Repeat`, seperti kisi perkalian di atas.
:::

## Berapa kali isi loop berjalan?

Kalikan hitungannya. Loop luar 10 di sekitar loop dalam 10 menjalankan isinya
`10 × 10 = 100` kali. Jumlah ini cepat membesar: tiga loop masing-masing 100 berarti
satu juta kali jalan. Komputer menangani sejuta langkah sederhana dengan cepat, tetapi
hitungannya layak diperiksa sebelum kamu menambah satu tingkat lagi.

## PR

Starter PR ada di `exercises/19/homework/`. Setiap starter bisa langsung dijalankan dan
mencetak satu baris pengganti.

::: homework
### Soal 1 — Persegi panjang dari tanda pagar

Buka `exercises/19/homework/01-rectangle.go`. Dengan nested loop, cetak persegi
panjang dari `#` selebar 5 dan setinggi 3:

    #####
    #####
    #####

### Soal 2 — Pasangan koordinat

Buka `exercises/19/homework/02-coords.go`. Cetak setiap pasangan `(x, y)` untuk `x` dan
`y` dari 1 sampai 3, satu per baris: `(1, 1)`, `(1, 2)`, dan seterusnya. Sembilan baris.

### Soal 3 — Setengah tabel perkalian

Buka `exercises/19/homework/03-times-table.go`. Cetak kisi perkalian dari `1×1` sampai
`5×5`, tapi hanya pada diagonal dan di bawahnya: baris 1 berisi satu angka, baris 2 berisi
dua, dan baris 5 berisi lima. Taruh tab setelah setiap angka.

### Tantangan — Segitiga rata kanan

Buka `exercises/19/homework/04-triangle.go`. Cetak segitiga dari `*` setinggi 6 baris,
dengan baris `n` berisi `n` bintang, yang berjajar rata di **kanan**:

         *
        **
       ***
      ****
     *****
    ******

Setiap baris dimulai dengan spasi: 5 di baris pertama, tidak ada di baris terakhir.
Hitung dulu berapa spasi yang dibutuhkan baris `n` sebelum kamu menulis loop-nya.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](19-nested-loops-solutions.html).
