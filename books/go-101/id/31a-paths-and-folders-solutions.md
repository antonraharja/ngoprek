# 31a. Path dan folder — Solusi PR

File solusi `.go` ada di `exercises/31/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu, seperti biasa.

## Soal 1 — Path lengkap di dalam folder

**Soal.** Lihat isi satu folder, dan cetak setiap entri dengan path lengkapnya.

**Cara berpikir.** Ini `exercises/31/09-list-folder.go` dengan dua perubahan. Entri hanya
tahu namanya sendiri, `readme.txt`, jadi path-nya disusun dengan
`filepath.Join(folder, entry.Name())`, yang menaruh pemisah yang tepat. Lalu
`if entry.IsDir()` yang sudah ada di contoh itu memilih apa yang dicetak, dan menambah
salah satu dari dua penghitung.

**Solusi yang dikerjakan.**

```go
folder := filepath.Join("exercises", "31", "sample")

entries, err := os.ReadDir(folder)
if err != nil {
	fmt.Println("Error:", err)
	return
}

files := 0
folders := 0
for _, entry := range entries {
	path := filepath.Join(folder, entry.Name())
	if entry.IsDir() {
		fmt.Println(path, "is a folder")
		folders++
	} else {
		fmt.Printf("%s (%s)\n", path, filepath.Ext(path))
		files++
	}
}
fmt.Printf("Files: %d, folders: %d\n", files, folders)
```

Di Windows, program ini mencetak berikut.

Output:

    exercises\31\sample\readme.txt (.txt)
    exercises\31\sample\recipes is a folder
    exercises\31\sample\shopping.txt (.txt)
    Files: 2, folders: 1

Di Ubuntu, path-nya memakai `/` sebagai ganti `\`.

Output:

    exercises/31/sample/readme.txt (.txt)
    exercises/31/sample/recipes is a folder
    exercises/31/sample/shopping.txt (.txt)
    Files: 2, folders: 1

**Kesalahan umum.**

- Menggabungkan dengan `+`, seperti `folder + "/" + entry.Name()`. Program tetap berjalan,
  tetapi di Windows path-nya lalu mencampur `\` dan `/`: `exercises\31\sample/readme.txt`.
  `filepath.Join` selalu memakai satu jenis pemisah.
- Memanggil `filepath.Ext` untuk folder. `recipes` tidak punya titik, jadi hasilnya `""`,
  dan barisnya mencetak `()`. Periksa `IsDir` dulu.
- Mengira `recipes/rice.txt` ada di daftar. `os.ReadDir` hanya melihat satu folder.
  Tantangannya menjelajah ke folder-folder di bawahnya.

## Tantangan — Laporan folder

**Soal.** Jelajahi pohon folder, hitung file-nya, jumlahkan ukurannya, dan temukan yang
terbesar.

**Cara berpikir.** Mulai dari `exercises/31/10-walk.go`, yang sudah menghitung dan
menjumlahkan. File terbesar adalah pasangan "terbaik sejauh ini" lagi: path-nya dan
ukurannya. Variabel-variabel itu tinggal di `main`, dan function literal mengubahnya,
itulah sebabnya fungsinya berupa literal dan bukan fungsi bernama. Folder dilewati dengan
`return nil` sebelum apa pun dihitung.

**Solusi yang dikerjakan.**

```go
root := filepath.Join("exercises", "31", "sample")
files := 0
var total int64
largestPath := ""
var largestSize int64

err := filepath.WalkDir(root, func(path string, d fs.DirEntry, err error) error {
	if err != nil {
		return err
	}
	if d.IsDir() {
		return nil
	}

	info, err := d.Info()
	if err != nil {
		return err
	}
	files++
	total += info.Size()
	if largestPath == "" || info.Size() > largestSize {
		largestPath = path
		largestSize = info.Size()
	}
	return nil
})
if err != nil {
	fmt.Println("Error:", err)
	return
}

fmt.Println("Files:  ", files)
fmt.Println("Total:  ", total, "bytes")
if files > 0 {
	fmt.Printf("Largest: %s (%d bytes)\n", largestPath, largestSize)
}
```

Di Windows, program ini mencetak berikut.

Output:

    Files:   4
    Total:   218 bytes
    Largest: exercises\31\sample\readme.txt (85 bytes)

Di Ubuntu, path-nya memakai `/` sebagai ganti `\`.

Output:

    Files:   4
    Total:   218 bytes
    Largest: exercises/31/sample/readme.txt (85 bytes)

`largestPath == ""` membuat file pertama menjadi yang terbesar sejauh ini, bahkan kalau
file itu kosong. `if` terakhir mencegah tercetaknya baris yang tidak masuk akal untuk
folder tanpa file.

**Kesalahan umum.**

- Menulis `largestSize := 0`. Itu membuatnya `int`, dan membandingkannya dengan
  `info.Size()` berhenti dengan `mismatched types int64 and int`. Deklarasikan dengan
  `var largestSize int64`.
- Mengembalikan `fs.SkipDir` atau error untuk folder. Itu menghentikan penjelajahan masuk
  ke dalamnya. Kembalikan `nil` untuk melanjutkan.
- Lupa `return nil` di akhir function literal. Go berhenti dengan `missing return`, sama
  seperti fungsi lain yang punya tipe kembalian.

## Selesai?

Sekarang kamu bisa membaca, menulis, dan menjelajahi file. Bab berikutnya memberi
programmu perintah dari baris perintah, supaya program yang sama bisa bekerja pada file
apa pun yang kamu sebut, dan membuat file program pertamamu yang berjalan tanpa `go run`.
