# 34a. Men-test error dan file — Solusi PR

Solusinya ada di `exercises/34/homework/solutions/`, satu module per soal. Masuk ke folder
sebuah solusi untuk menjalankan test-nya, misalnya:

```bash
cd exercises/34/homework/solutions/03-average
go test -v
```

Folder itu berada lima tingkat di bawah, jadi `cd ../../../../..` membawamu kembali ke
folder `Go`-mu.

## Soal 1 — Rata-rata

**Soal.** Temukan dan perbaiki bug dari test yang gagal, lalu tulis test untuk kasus kosong.

**Cara berpikir.** Jalankan `go test` dulu.

Output:

    --- FAIL: TestOf (0.00s)
        --- FAIL: TestOf/half_result (0.00s)
            average_test.go:30: Of([1 2]) = 1, want 1.5
    FAIL
    exit status 1
    FAIL	average	0.205s

Hanya baris dengan setengah yang gagal, dan yang hilang tepat setengahnya. Itu menunjuk ke
pembagian. `sum / len(numbers)` membagi dua `int`, yang membuang bagian di belakang koma,
seperti yang ditunjukkan Bab 13 dengan `7 / 2`. Di sini `3 / 2` hasilnya `1`. Mengubah hasilnya
menjadi `float64` sesudahnya sudah terlambat. Ubah kedua angka menjadi `float64` *sebelum*
membagi.

Kasus kosong adalah test untuk error tertentu, jadi pakai `errors.Is` dan sentinel
`ErrEmpty`, seperti yang dilakukan `TestParseOutOfRange` di Bab 34a.

**Solusi yang dikerjakan.** Di `average.go`, baris terakhir menjadi:

```go
	return float64(sum) / float64(len(numbers)), nil
```

Dan test barunya, dengan `"errors"` ditambahkan ke import `average_test.go`:

```go
func TestOfEmpty(t *testing.T) {
	_, err := Of([]int{})
	if !errors.Is(err, ErrEmpty) {
		t.Errorf("Of([]) error = %v, want ErrEmpty", err)
	}
}
```

`go test` sekarang mencetak `PASS` dan baris `ok`.

**Kesalahan umum.**

- Mengubah `want` di test menjadi `1`. Test-nya lalu lulus, dan bug-nya tetap ada.
  Ketika sebuah test gagal, tanyakan dulu apakah kodenya atau test-nya yang salah. Di
  sini rata-rata 1 dan 2 adalah 1,5, jadi kodenya yang salah.
- Menulis `float64(sum) / len(numbers)`. Go tidak mencampur tipe angka, dan berhenti dengan
  `mismatched types float64 and int`.
- Hanya memeriksa `err == nil` di `TestOfEmpty`. Itu lulus untuk error apa saja. `errors.Is`
  memeriksa bahwa error-nya yang benar.

## Tantangan — Penghitung kunjungan

**Soal.** Tulis test untuk fungsi yang membaca dan menulis file, memakai `t.TempDir()`.

**Cara berpikir.** Setiap test yang disarankan menjadi satu fungsi `Test`, dan
masing-masing membuat nama filenya sendiri dengan `filepath.Join(t.TempDir(), ...)`. Lalu:

- **Menghitung naik.** Panggil `Next` tiga kali pada file yang sama. Variabel loop-nya bisa
  menjadi jawaban yang diinginkan: pemanggilan pertama seharusnya memberi 1, yang kedua 2, dan
  seterusnya. Error menghentikan test dengan `t.Fatalf`, karena hitungan sesudahnya tidak
  akan berarti apa-apa.
- **File terpisah.** Dua nama dalam satu folder sementara. Hitung naik yang pertama dua kali;
  yang kedua seharusnya tetap mulai dari 1.
- **Bukan angka.** Test-nya harus membuat file buruk itu sendiri, dengan `os.WriteFile`,
  sebelum memanggil `Next`. Kalau persiapan itu gagal, itu bukan salah `Next`, jadi test
  berhenti dengan pesannya sendiri.

**Solusi yang dikerjakan.**

```go
func TestNextCountsUp(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "visits.txt")

	for want := 1; want <= 3; want++ {
		got, err := Next(filename)
		if err != nil {
			t.Fatalf("call %d: %v", want, err)
		}
		if got != want {
			t.Errorf("call %d returned %d, want %d", want, got, want)
		}
	}
}

func TestNextSeparateFiles(t *testing.T) {
	dir := t.TempDir()
	first := filepath.Join(dir, "first.txt")
	second := filepath.Join(dir, "second.txt")

	_, err := Next(first)
	if err != nil {
		t.Fatalf("Next(first): %v", err)
	}
	_, err = Next(first)
	if err != nil {
		t.Fatalf("Next(first): %v", err)
	}

	got, err := Next(second)
	if err != nil {
		t.Fatalf("Next(second): %v", err)
	}
	if got != 1 {
		t.Errorf("Next(second) = %d, want 1", got)
	}
}

func TestNextNotANumber(t *testing.T) {
	filename := filepath.Join(t.TempDir(), "visits.txt")
	err := os.WriteFile(filename, []byte("abc\n"), 0644)
	if err != nil {
		t.Fatalf("setting up: %v", err)
	}

	_, err = Next(filename)
	if err == nil {
		t.Fatal("Next on a file holding \"abc\" gave no error")
	}
}
```

Import-nya adalah `"os"`, `"path/filepath"`, dan `"testing"`. Di `TestNextSeparateFiles`,
`t.TempDir()` dipanggil sekali dan disimpan di `dir`, jadi kedua file berada di folder yang
sama. Itu membuat test-nya lebih kuat: file-filenya bersebelahan, dan tetap tidak
tercampur.

`go test -cover` mencetak cakupannya.

Output:

    PASS
    coverage: 84.6% of statements
    ok  	counter	0.231s

`go test "-coverprofile=cover.out"` dan `go tool cover -html="cover.out"` menunjukkannya
dengan warna merah. Dua baris yang tidak dicapai test mana pun adalah `return 0, err` sesudah `os.ReadFile`
gagal karena alasan selain file yang tidak ada, dan yang sesudah `os.WriteFile` gagal. Membuat
kegagalan itu terjadi dengan sengaja, misalnya dengan file yang tidak boleh kamu baca, itu
repot dan berbeda antara Windows dan Ubuntu. 84,6% dengan setiap jalur normal dan jalur isi
yang buruk sudah di-test adalah hasil yang baik.

**Kesalahan umum.**

- Memakai `"visits.txt"` tanpa `t.TempDir()`. Jalan pertama lulus dan meninggalkan filenya.
  Jalan kedua mulai dari 4, dan `TestNextCountsUp` gagal.
- Memanggil `t.TempDir()` terpisah untuk `first` dan `second` lalu mengira keduanya ada di
  folder yang sama. Setiap pemanggilan membuat folder baru. Test-nya tetap lulus, tetapi
  tidak lagi memeriksa dua file yang bersebelahan.
- Lupa meng-import `"testing"`. File starter-nya belum punya import, dan Go berhenti dengan
  `undefined: testing`.

## Selesai?

Sekarang kamu bisa membuktikan bahwa kodemu bekerja, dan menjaganya tetap bekerja ketika
kamu mengubahnya. Bab berikutnya, [Waktu dan tanggal](35-time-and-dates.html), adalah alat
terakhir yang dibutuhkan daftar tugas: membaca jam, menulis tanggal, dan menghitung hari. Bab
itu juga menunjukkan cara men-test kode yang bergantung pada waktu.
