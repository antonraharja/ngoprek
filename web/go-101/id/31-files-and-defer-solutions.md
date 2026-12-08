# 31. File dan defer — Solusi PR

File solusi `.go` ada di `exercises/31/homework/solutions/`. Jalankan masing-masing dari
`go-work`, seperti biasa.

## Soal 1 — File daftar belanja

**Soal.** Tulis slice berisi barang ke sebuah file, satu barang bernomor per baris.

**Cara berpikir.** Ini bentuk `writeTable` dari bab tadi: buat, tunda penutupan, bungkus
dengan writer, lakukan loop, flush, tutup. Hanya badan loop-nya yang berubah.
Indeks dari `range` dimulai dari 0, dan daftarnya harus dimulai dari 1, jadi cetak `i+1`.

**Solusi yang dikerjakan.**

```go
func writeList(name string, items []string) error {
	f, err := os.Create(name)
	if err != nil {
		return err
	}
	defer f.Close()

	w := bufio.NewWriter(f)
	for i, item := range items {
		fmt.Fprintf(w, "%d. %s\n", i+1, item)
	}

	err = w.Flush()
	if err != nil {
		return err
	}
	return f.Close()
}
```

Output:

    1. rice
    2. eggs
    3. tea
    4. bananas

**Kesalahan umum.**

- Melewatkan `w.Flush()`. Program tidak mencetak apa-apa setelah file dibaca kembali,
  karena filenya kosong: teksnya tidak pernah keluar dari writer.
- Lupa `\n` di format. Keempat barang berakhir di satu baris,
  `1. rice2. eggs3. tea4. bananas`.
- Menulis `fmt.Fprintf(f, ...)` alih-alih `fmt.Fprintf(w, ...)`. Ini tetap berjalan,
  karena keduanya tempat yang bisa ditulisi, tetapi melewati writer dan membuat banyak
  penulisan kecil. Mencampur keduanya lebih buruk: teks yang ditulis ke `f` tiba sebelum
  teks yang masih menunggu di `w`, jadi baris-barisnya keluar tidak berurutan.

## Soal 2 — Baris terpanjang

**Soal.** Temukan baris terpanjang dalam sebuah file, beserta nomor barisnya.

**Cara berpikir.** Ini pola loop "terbaik sejauh ini" dari Bab 20, dengan baris dari
scanner sebagai ganti angka dari slice. Simpan penghitung baris, dan dua variabel untuk
yang terbaik: nomornya dan teksnya. Bandingkan panjang setiap baris dengan panjang yang
terbaik sejauh ini. Loop scan-nya sama dengan yang di `printNumbered`, dan
pemeriksaan `scanner.Err()` datang setelahnya.

**Solusi yang dikerjakan.**

```go
func longestLine(name string) (int, string, error) {
	f, err := os.Open(name)
	if err != nil {
		return 0, "", err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	number := 0
	bestNumber := 0
	best := ""
	for scanner.Scan() {
		number++
		line := scanner.Text()
		if len(line) > len(best) {
			bestNumber = number
			best = line
		}
	}

	err = scanner.Err()
	if err != nil {
		return 0, "", err
	}
	return bestNumber, best, nil
}
```

Output:

    Line 4 is the longest (37 bytes):
    and stops when there is nothing more.

`>` mempertahankan baris pertama ketika dua baris sama panjang. Dengan `>=`, baris
terakhir yang menang.

**Kesalahan umum.**

- Memanggil `scanner.Text()` dua kali dalam satu putaran, atau memanggil `scanner.Scan()`
  di dalam badan loop. Setiap `Scan` berpindah ke baris berikutnya, jadi pemanggilan
  kedua melewatkan satu baris.
- Lupa memeriksa `scanner.Err()`. Program tetap berjalan pada puisi itu, tetapi kalau
  pembacaan pernah gagal di tengah jalan, dia akan melaporkan baris terpanjang dari
  sebagian file saja, seolah tidak terjadi apa-apa.

## Soal 3 — Penghitung jalan

**Soal.** Hitung baris dalam sebuah file, dengan file yang tidak ada dianggap 0, dan
tambahkan satu baris ke akhirnya.

**Cara berpikir.** Dua pekerjaan terpisah, jadi dua fungsi. `countLines` adalah loop
scan dengan penghitung. Satu-satunya bagian baru adalah tempat file yang tidak ada
ditangani: `os.Open` adalah tempat hal itu ketahuan, jadi pemeriksaan `errors.Is` datang
tepat setelahnya, sebelum pemeriksaan umum `err != nil`. Urutannya penting: pemeriksaan
umum juga akan menangkap file yang tidak ada. `appendLine` adalah fungsi dari bab tadi,
tanpa perubahan.

**Solusi yang dikerjakan.**

```go
func countLines(name string) (int, error) {
	f, err := os.Open(name)
	if errors.Is(err, os.ErrNotExist) {
		return 0, nil
	}
	if err != nil {
		return 0, err
	}
	defer f.Close()

	scanner := bufio.NewScanner(f)
	count := 0
	for scanner.Scan() {
		count++
	}
	return count, scanner.Err()
}

func appendLine(name string, line string) error {
	f, err := os.OpenFile(name, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0644)
	if err != nil {
		return err
	}
	defer f.Close()

	_, err = fmt.Fprintln(f, line)
	if err != nil {
		return err
	}
	return f.Close()
}
```

Dua kali jalan:

    This is run 1.

    This is run 2.

`runs.txt` lalu berisi:

    Run 1
    Run 2

`return count, scanner.Err()` mengembalikan hitungan bersama error-nya. Kalau error-nya
tidak `nil`, pemanggil tidak memakai hitungannya, seperti yang dijelaskan Bab 21.

**Kesalahan umum.**

- Melewatkan `os.O_APPEND`. File ditulis dari awalnya, dan setiap kali jalan menimpa baris
  pertama. File tidak pernah punya lebih dari satu baris, jadi setiap jalan setelah yang
  pertama mengatakan `This is run 2.`
- Melewatkan `os.O_CREATE`. Jalan pertama gagal, karena filenya belum ada:
  `open runs.txt: The system cannot find the file specified.`
- Memakai `os.ReadFile` dan `strings.Split(text, "\n")` untuk menghitung. File yang
  diakhiri akhir baris menghasilkan satu bagian kosong tambahan, jadi hitungannya
  kelebihan satu.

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

Output di Windows:

    Files:   4
    Total:   218 bytes
    Largest: exercises\31\sample\readme.txt (85 bytes)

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
apa pun yang kamu sebut, dan membuat `.exe` pertamamu.
