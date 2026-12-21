# 39. select dan timeout — Solusi PR

File solusi `.go` ada di `exercises/39/homework/solutions/`. Jalankan masing-masing dari
folder `Go`-mu.

## Soal 1 — Mirror tercepat

**Soal.** Bertanya ke tiga mirror sekaligus, dan ambil jawaban pertama, atau menyerah
setelah timeout.

**Cara berpikir.** "Yang mana pun yang siap lebih dulu" adalah tugas `select`. Ada empat hal
yang ditunggu: tiga channel jawaban dan satu jam. Itu satu `select` dengan empat case, dan
setiap case melakukan `return`. Tidak ada lagi yang dibutuhkan: tidak ada loop, tidak
ada WaitGroup. Dua mirror yang kalah tidak pernah diterima jawabannya, tetapi `askMirror`
memberi setiap channel buffer satu, jadi goroutine-nya tetap bisa mengirim dan selesai.

**Solusi yang dikerjakan.**

```go
// fastest asks the three mirrors, and waits at most limit.
func fastest(limit time.Duration) string {
	a := askMirror("mirror A", 400*time.Millisecond)
	b := askMirror("mirror B", 150*time.Millisecond)
	c := askMirror("mirror C", 900*time.Millisecond)

	select {
	case name := <-a:
		return name
	case name := <-b:
		return name
	case name := <-c:
		return name
	case <-time.After(limit):
		return "none"
	}
}
```

Output:

    With 1s: mirror B
    With 100ms: none

Mirror B menjawab setelah 150 milidetik. Dengan batas satu detik, dia menang. Dengan batas
100 milidetik, jamnya siap lebih dulu.

**Kesalahan umum.**

- Menerima dari ketiga channel satu per satu: `<-a`, lalu `<-b`, lalu `<-c`. Itu menunggu
  mirror A lebih dulu, apa pun yang dilakukan yang lain, dan mirror yang paling lambat yang
  menentukan berapa lama waktunya.
- Memanggil `time.After(limit)` sebelum mirror-mirror ditanya, lalu mengerjakan pekerjaan
  lambat lainnya. Jamnya mulai ketika `time.After` dipanggil. Di sini dia dipanggil saat
  `select` dimulai, dan itu sudah benar.

## Soal 2 — Bekerja sampai bel berbunyi

**Soal.** Terus kerjakan langkah-langkah sebuah pekerjaan, dan berhenti pada pemeriksaan
pertama sesudah bel berbunyi.

**Cara memikirkannya.** Program tidak boleh menunggu bel, karena dengan begitu dia sama sekali
tidak bekerja. Dia hanya boleh *melihat* apakah bel sudah berbunyi, dan lanjut kalau belum. Itu
adalah `select` dengan case `default`: case bel berjalan kalau bel sudah siap, dan `default`
langsung berjalan kalau belum. Taruh pemeriksaan itu di awal loop `for` tanpa kondisi, dan
kerjakan satu langkah sesudahnya. Loop berakhir dengan `return` di case bel. `bell` dibuat
sekali, sebelum loop, supaya 500 milidetik itu mulai dihitung dari awal, bukan di setiap
pemeriksaan.

**Solusi.**

```go
func main() {
	bell := time.After(500 * time.Millisecond)
	steps := 0

	for {
		select {
		case <-bell:
			fmt.Printf("Bell! Stopped after %d steps.\n", steps)
			return
		default:
			// The bell has not rung yet: go on working.
		}

		work()
		steps++
		fmt.Println("step", steps)
	}
}
```

Output:

    step 1
    step 2
    step 3
    Bell! Stopped after 3 steps.

Pemeriksaan terjadi pada 0, 200, dan 400 milidetik, sebelum bel, jadi tiga langkah berjalan.
Pemeriksaan sesudah langkah 3, pada 600 milidetik, mendapati bel sudah siap. Langkah yang sudah
dimulai selalu diselesaikan: bel hanya diperhatikan di antara langkah.

**Kesalahan umum.**

- Tidak menulis `default`. Maka `select` menunggu bel pada pemeriksaan pertama, dan program
  mencetak `Bell! Stopped after 0 steps.`
- Menulis `case <-time.After(500 * time.Millisecond):` di dalam loop alih-alih memakai `bell`.
  Setiap pemeriksaan lalu memulai jam baru, yang tidak pernah siap karena `default` berjalan
  lebih dulu, dan loop-nya tidak pernah berakhir. Hentikan dengan Ctrl+C.

## Selesai?

Sekarang kamu bisa menunggu beberapa channel sekaligus, menyerah pada pekerjaan yang lambat,
memeriksa channel tanpa menunggu, dan menjaga ketukan tetap dengan ticker. Bab 39 berlanjut di
[39a. Menghentikan pekerjaan dengan context](39a-stopping-with-context.html), yang menghentikan
sekelompok goroutine sekaligus.
