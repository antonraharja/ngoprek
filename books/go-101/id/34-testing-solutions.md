# 34. Testing dengan go test — Solusi PR

Solusinya ada di `exercises/34/homework/solutions/`, satu module per soal. Masuk ke folder
sebuah solusi untuk menjalankan test-nya, misalnya:

```bash
cd exercises/34/homework/solutions/01-clamp-test
go test -v
```

Folder itu berada lima tingkat di bawah, jadi `cd ../../../../..` membawamu kembali ke
folder `Go`-mu.

## Soal 1 — Test Clamp

**Soal.** Tulis test untuk `Clamp` dengan tiga pemeriksaan: di dalam rentang, di bawahnya, dan di atasnya.

**Cara berpikir.** Setiap pemeriksaan adalah tiga langkah yang sama dengan `TestCount` di bab
ini: panggil, bandingkan, laporkan. Pilih nilai yang jawabannya kamu tahu tanpa menjalankan
kodenya: `5` di rentang `0` sampai `10` tetap `5`, `-3` menjadi `0`, dan `99` menjadi `10`.
Pakai ulang satu variabel `got` dengan `=` sesudah `:=` yang pertama. Pesannya menyebut
pemanggilannya, hasilnya, dan jawaban yang diinginkan.

**Solusi yang dikerjakan.**

```go
func TestClamp(t *testing.T) {
	got := Clamp(5, 0, 10)
	if got != 5 {
		t.Errorf("Clamp(5, 0, 10) = %d, want 5", got)
	}

	got = Clamp(-3, 0, 10)
	if got != 0 {
		t.Errorf("Clamp(-3, 0, 10) = %d, want 0", got)
	}

	got = Clamp(99, 0, 10)
	if got != 10 {
		t.Errorf("Clamp(99, 0, 10) = %d, want 10", got)
	}
}
```

Dengan `-v`, `go test` mencetak berikut.

Output:

    === RUN   TestClamp
    --- PASS: TestClamp (0.00s)
    PASS
    ok  	clamp	0.193s

Untuk memeriksa test-nya sendiri, rusak `Clamp`: ubah `return hi` menjadi `return x`.
Pemeriksaan ketiga lalu gagal dengan `Clamp(99, 0, 10) = 99, want 10`, dan dua lainnya tetap
lulus.

**Kesalahan umum.**

- Menulis `got := ...` untuk kedua kalinya. Go berhenti dengan
  `no new variables on left side of :=`. Pemanggilan kedua dan ketiga memakai `=`.
- Pesan seperti `wrong answer`. Test-nya gagal di saat yang tepat, tetapi kamu lalu harus
  membuka file test-nya untuk tahu pemanggilan mana yang gagal dan apa hasilnya.
- Hanya men-test nilai di dalam rentang. Test itu lulus meskipun `Clamp` hanya
  mengembalikan `x`, jadi dia tidak membuktikan apa-apa tentang pembatasan.

## Soal 2 — Tahun kabisat

**Soal.** Ubah satu pemeriksaan menjadi test berbentuk tabel, dan jalankan satu baris
dengan `-run`.

**Cara berpikir.** Struct untuk sebuah baris butuh satu field untuk setiap hal yang berubah
dari kasus ke kasus: nama, tahun, dan jawabannya. Itu membuat `want` bertipe `bool`. Loop dan
`t.Run`-nya sama dengan yang di `TestLetter`, dengan `%t` di pesannya, yaitu format verb untuk
`bool`. Keempat baris mencakup keempat jalan melalui `IsLeap`: satu per `return`, ditambah
tahun yang sama sekali tidak habis dibagi 4.

**Solusi yang dikerjakan.**

```go
func TestIsLeap(t *testing.T) {
	tests := []struct {
		name string
		year int
		want bool
	}{
		{"divides by 4", 2024, true},
		{"does not divide by 4", 2023, false},
		{"divides by 100", 1900, false},
		{"divides by 400", 2000, true},
	}

	for _, tc := range tests {
		t.Run(tc.name, func(t *testing.T) {
			got := IsLeap(tc.year)
			if got != tc.want {
				t.Errorf("IsLeap(%d) = %t, want %t", tc.year, got, tc.want)
			}
		})
	}
}
```

Untuk menjalankan baris 1900 saja, tulis nama subtest-nya dengan garis bawah:

```bash
go test -v -run TestIsLeap/divides_by_100
```

Output:

    === RUN   TestIsLeap
    === RUN   TestIsLeap/divides_by_100
    --- PASS: TestIsLeap (0.00s)
        --- PASS: TestIsLeap/divides_by_100 (0.00s)
    PASS
    ok  	leap	0.188s

**Kesalahan umum.**

- `-run TestIsLeap/divides by 100`, dengan spasi. Terminal memecahnya menjadi beberapa
  argumen terpisah, dan `go test` mengeluh tentangnya. Pakai garis bawah, seperti yang
  ditunjukkan output `-v`.
- `-run divides_by_100` tanpa nama test-nya. Bagian pertama dicocokkan dengan nama
  test, `TestIsLeap`, yang tidak mengandungnya, jadi tidak ada yang dijalankan dan kamu
  hanya mendapat `testing: warning: no tests to run`.
- Melewatkan 1900 atau 2000. Baris-baris itulah yang men-test dua aturan khususnya, dan
  baris-baris itulah yang biasanya salah pada `IsLeap` yang keliru.

## Selesai?

Sekarang kamu bisa menulis test, menjalankannya, dan memeriksa banyak kasus dengan satu
tabel. [Bab 34a](34a-testing-errors-and-files.html) men-test error dan file, dan
menunjukkan seberapa banyak kodemu yang dijangkau test.
