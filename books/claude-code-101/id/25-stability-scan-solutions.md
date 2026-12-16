# 25. Scan stabilitas — Solusi PR

File-nya ada di `exercises/25/homework/solutions/`.

## Soal 1 — Scan v2

**Cara memikirkannya.** Jalankan setiap tool dan catat hasilnya, bahkan
kalau hasilnya "tidak ada apa-apa". Lalu pikirkan jalur request di app
itu: apa yang terjadi antara koneksi dibuka dan response ditulis, dan
langkah mana yang tidak punya batas.

**Contoh solusi.** Di `projects/04-snipbox-v2/finished/`:

```bash
go vet ./...
staticcheck ./...
go test -race ./...
```

`go vet` dan `staticcheck` tidak mencetak apa-apa dan keluar dengan 0.
Test-nya lolos:

    ok  	example.com/snipbox	3.198s

Dua masalah stabilitas yang tidak bisa ditemukan tool-tool ini:

- **Tidak ada timeout server.** `main.go` membuat `&http.Server{Addr: ...,
  Handler: ...}` tanpa `ReadHeaderTimeout`, `ReadTimeout`,
  `WriteTimeout` atau `IdleTimeout`. `exercises/25/slowheader.py` bisa
  menahan koneksi terbuka selama yang ia mau. Tidak ada test yang membuka
  koneksi lambat, dan tidak ada linter yang tahu berapa lama request-mu
  seharusnya berlangsung.
- **Tidak ada graceful shutdown.** `log.Fatal(srv.ListenAndServe())`
  berarti SIGTERM langsung mengakhiri proses, di tengah request apa pun.
  Test suite tidak pernah mengirim signal ke server.

Jawaban lain juga boleh, misalnya ukuran body form (yang hanya dibatasi
oleh default 10 MB dari `ParseForm`).

**Kesalahan umum.** Menganggap "semua tool lolos" berarti "tidak ada
masalah". Starter hasil akhir pekan juga lolos dari tool yang sama.

## Soal 2 — Nyata atau tidak

**Cara memikirkannya.** Untuk setiap klaim, cari baris yang dibicarakan
klaim itu, dan periksa apakah mekanisme yang digambarkannya memang ada di
kode. Lalu periksa apakah akibatnya memang mengikuti.

**Contoh solusi.**

1. **Salah.** `ListSnippets` mengirim kata pencarian lewat placeholder
   (`s.title LIKE ? ESCAPE '\'`) dan pola pencariannya dibuat oleh
   `escapeLike`. Tidak ada bagian dari pencarian yang sampai ke teks SQL.
   (Parameter `sort` yang sampai ke sana, dan itu temuan 2 di Bab 26;
   sebuah scan bisa menunjuk fungsi yang benar dengan alasan yang salah.)
2. **Salah.** `ListSnippets` punya `defer rows.Close()` tepat setelah
   query, jadi rows ditutup di setiap return, termasuk return error di
   dalam loop.
3. **Nyata.** `main.go` berisi `srv := &http.Server{Addr: cfg.addr,
   Handler: app.routes()}`. `python3 exercises/25/slowheader.py 4000 30`
   mencetak `still open after 30s`.
4. **Salah.** `scanSnippet` memanggil `time.Parse` dan mengembalikan
   error-nya (`bad created time`). `time.Parse` tidak panic pada input
   yang buruk.
5. **Salah, dan kenyataannya lebih buruk.** `net/http` me-recover panic
   di goroutine milik handler lalu menutup koneksinya. `go a.notify(sn)`
   berjalan di goroutine baru, yang tidak di-recover siapa pun: panic di
   sana menghentikan seluruh server. Saat ini tidak ada yang panic di
   `notify`, tetapi klaim itu membalik akibatnya.
6. **Nyata.** `log.Fatal(srv.ListenAndServe())` dan tidak ada penanganan
   signal. Aksi default Go untuk SIGTERM langsung mengakhiri proses.

Tiga dari enam klaim salah. Rasio itu tidak aneh untuk scan yang diminta
mencari masalah: ia akan menemukan sesuatu, bahkan di tempat yang tidak
ada masalahnya.

## Soal 3 — Reproduksi kebocoran dalam test

**Cara memikirkannya.** Test-nya butuh webhook yang tidak pernah menjawab
selama test berjalan, dan cara untuk mengatakan "panggilan ini belum
kembali". Sebuah channel yang ditutup saat `notify` kembali, ditambah
`select` dengan `time.After` satu detik, melakukan itu.

**Contoh solusi.** `exercises/25/homework/solutions/notify_test.go`:

```go
func TestNotifyHangs(t *testing.T) {
	release := make(chan struct{})
	hook := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		<-release // never answer while the test runs
	}))
	defer hook.Close()
	defer close(release) // runs first: lets the handler return so Close does not block

	t.Setenv("SNIPBOX_WEBHOOK_URL", hook.URL)
	a, _ := newTestServer(t)

	done := make(chan struct{})
	go func() {
		a.notify(Snippet{ID: 1, Owner: "ana", Title: "hello"})
		close(done)
	}()
	select {
	case <-done:
		t.Fatal("notify returned; the webhook never answered, so it should still wait")
	case <-time.After(time.Second):
	}
}
```

Di starter:

    --- PASS: TestNotifyHangs (1.00s)

Urutan dua baris `defer` itu penting. Panggilan defer dijalankan dari yang
terakhir ke yang pertama, jadi `close(release)` berjalan sebelum
`hook.Close()`. `httptest.Server.Close` menunggu handler yang sedang
berjalan, dan handler baru kembali setelah `release` ditutup.

Test ini mendokumentasikan bug-nya; ia tidak menjaga dari bug itu.
Setelah perbaikan di Bab 28 (client dengan timeout 5 detik), test ini
tetap lolos, karena 5 detik lebih lama dari 1. Test yang kamu simpan
adalah kebalikannya: beri client timeout pendek di dalam test, lalu
pastikan `notify` **memang** kembali dalam waktu itu.

## Tantangan — Coba buat crash

**Contoh solusi.** Build starter, simpan satu snippet public, lalu
jalankan load generator ke halamannya dengan 100 worker selama 10 detik:

```bash
cd exercises/25/hammer
go run . http://localhost:4000/snippets/1 100 10
```

    ok 136178, failed 0

Server-nya masih berjalan setelah itu, dan log-nya hanya berisi baris
`listening`. Di run ini, 136.178 request tidak memicu pemeriksaan
`concurrent map writes`. Hasilmu bisa berbeda: tergantung jumlah core
CPU, versi Go, dan timing.

Kenapa tetap harus diperbaiki:

- Runtime Go mendeteksi penulisan map yang bersamaan secara best-effort.
  Tidak crash di sebuah test bukan berarti tidak bisa crash di production,
  dengan beban berbeda di mesin berbeda.
- Bahkan tanpa crash, penghitungnya kehilangan sebagian penambahan, dan
  map yang ditulis saat sedang membesar bisa berakhir dalam keadaan rusak.
- Laporan race detector adalah fakta tentang kode: dua goroutine
  mengakses memori yang sama, salah satunya menulis, dan tidak ada yang
  mengatur urutannya. Itu bug, apa pun yang ditunjukkan satu run.

Ini kasus di mana reproduksi lewat beban adalah test yang salah. Race
detector itulah reproduksinya.
