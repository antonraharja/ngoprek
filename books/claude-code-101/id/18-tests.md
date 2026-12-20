# 18. Test

Sampai sekarang, setiap pemeriksaan adalah perintah `curl` yang kamu ketik
dan output yang kamu baca. Itu berhasil sekali. Tidak berhasil pada
perubahan keempat puluh, ketika tidak ada yang ingat untuk mencoba
database kosong lagi. Test adalah pemeriksaan-pemeriksaan itu yang
dituliskan sebagai kode, dijalankan dalam sedetik oleh `go test`.

Dengan agent, test lebih penting daripada di kode yang ditulis tangan,
karena dua alasan. Claude mengubah kode lebih cepat daripada kamu bisa
memeriksanya ulang dengan tangan, jadi pemeriksaannya harus otomatis. Dan
Claude menjalankan `go test` sendiri (`CLAUDE.md` bilang tugas selesai
kalau test lolos), jadi test adalah cara ia tahu apakah perubahannya
merusak sesuatu. Proyek tanpa test tidak memberi Claude apa pun untuk
diperiksa selain perhatianmu.

Bab ini menambahkan test ke Snipbox, membangun satu fitur dengan test
lebih dulu, lalu memeriksa bahwa test-nya benar-benar mendeteksi
kesalahan.

## Meminta test untuk kode yang sudah ada

Kode dari [Bab 16](16-first-feature.html) belum punya test. Prompt-nya:

```text
Add tests for the code that exists, without changing it:
- store_test.go: CreateSnippet then Snippet returns the same title and
  body; Snippet of a missing id returns ErrNotFound; ListSnippets
  returns the newest first and respects the limit. Each test opens its
  own store with OpenStore(":memory:").
- handlers_test.go: through the full router with httptest.NewServer:
  the empty home page, create then view, the body escaped on the page,
  validation (table test: empty title, blank body, title too long,
  each 422), and 404 for /snippets/99, /snippets/abc and /snippets/0.
If a test fails, stop and show me the failure. Do not change the code
under test.
```

Dua kalimat terakhir paling penting. Ketika test baru gagal, ada dua
kemungkinan: test-nya salah, atau kodenya salah. Kalau Claude bebas
mengubah keduanya, ia akan membuat keduanya cocok, dan kamu tidak akan
tahu mana yang bergeser. `CLAUDE.md` punya aturan yang sesuai ("Do not
change a test to make it pass").

## Test store dengan database in-memory

```go
func newTestStore(t *testing.T) *Store {
	t.Helper()
	s, err := OpenStore(":memory:")
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { s.Close() })
	return s
}

func TestListSnippetsNewestFirst(t *testing.T) {
	s := newTestStore(t)
	s.CreateSnippet("first", "x")
	s.CreateSnippet("second", "x")
	s.CreateSnippet("third", "x")

	got, err := s.ListSnippets(2)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 2 || got[0].Title != "third" || got[1].Title != "second" {
		t.Fatalf("got %+v, want third and second", got)
	}
}
```

(Setelah langkah pencarian di [Bab 19](19-small-steps.html), pemanggilannya
menjadi `ListSnippets("", 2)`, seperti di salinan referensi.)

`:memory:` memberi setiap test database kosongnya sendiri yang hilang
ketika ditutup. Tidak ada file, tidak ada pembersihan, tidak ada test yang
bergantung pada sisa test lain. Di sinilah `SetMaxOpenConns(1)` dari
[Bab 15](15-scaffolding.html) berguna: database in-memory milik satu
koneksi, dan koneksi kedua akan melihat database kosong.

`t.Helper()` membuat kegagalan menunjuk ke baris di test yang memanggil
helper, bukan ke dalam helper. `t.Cleanup` berjalan ketika test selesai,
lolos ataupun tidak.

Satu test di sini memeriksa dua hal sekaligus: urutan dan batas. Tiga
snippet, batas dua, dan dua yang diharapkan disebut namanya. Test yang
membuat dua snippet dengan batas 50 akan lolos meskipun batasnya
diabaikan.

## Test handler lewat router

```go
func newTestServer(t *testing.T) *httptest.Server {
	t.Helper()
	a, err := newApp(newTestStore(t))
	if err != nil {
		t.Fatal(err)
	}
	srv := httptest.NewServer(a.routes())
	t.Cleanup(srv.Close)
	return srv
}
```

`httptest.NewServer` menjalankan server HTTP sungguhan di port lokal yang
bebas, dengan router asli app. Test lalu mengirim request sungguhan. Ini
menguji apa yang dilihat pengguna: route, status code, HTML. Test handler
yang memanggil `a.home(w, r)` langsung akan melewati router, dan pattern
route yang salah tidak akan ketahuan.

Test validasi adalah **table test**: satu loop atas kasus-kasus,
masing-masing dijalankan sebagai subtest dengan `t.Run`, jadi kegagalan
menyebut nama kasusnya:

```go
func TestCreateValidation(t *testing.T) {
	srv := newTestServer(t)
	tests := []struct {
		name, title, body string
	}{
		{"empty title", "", "body"},
		{"empty body", "title", "   "},
		{"long title", strings.Repeat("a", maxTitle+1), "body"},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			res := create(t, srv, tt.title, tt.body)
			if res.StatusCode != http.StatusUnprocessableEntity {
				t.Errorf("got %d, want 422", res.StatusCode)
			}
		})
	}
}
```

Helper `create` mengirim form dengan client yang tidak mengikuti
redirect, jadi test bisa melihat 303 dan header `Location`-nya. File
lengkapnya ada di `projects/03-snipbox-v1/finished/`
([store_test.go](../projects/03-snipbox-v1/finished/store_test.go),
[handlers_test.go](../projects/03-snipbox-v1/finished/handlers_test.go)).

Jalankan:

```bash
go test ./...
go test -v ./...
```

    ok  	example.com/snipbox	0.008s

dan dengan `-v`, satu baris per test dan subtest:

    === RUN   TestCreateValidation
    === RUN   TestCreateValidation/empty_title
    === RUN   TestCreateValidation/empty_body
    === RUN   TestCreateValidation/long_title
    --- PASS: TestCreateValidation (0.00s)
        --- PASS: TestCreateValidation/empty_title (0.00s)
        --- PASS: TestCreateValidation/empty_body (0.00s)
        --- PASS: TestCreateValidation/long_title (0.00s)

Baca kode test yang ditulis Claude dengan ketelitian yang sama seperti
kode app. Test adalah klaim tentang perilaku; periksa bahwa yang diklaim
adalah hal yang benar.

## Apakah test-nya menguji sesuatu?

Test yang lolos membuktikan lebih sedikit daripada kelihatannya. Ia
membuktikan bahwa kode tidak melanggar apa yang diperiksa test. Kalau test
memeriksa sedikit, ia membuktikan sedikit. Cara langsung untuk
mengetahuinya: rusak kodenya dengan sengaja, dan lihat apakah ada test
yang gagal.

Balik urutan daftar di `store.go` (`ORDER BY id ASC`):

    --- FAIL: TestListSnippetsNewestFirst (0.00s)
        store_test.go:51: got [{ID:1 Title:first Body:x Created:2026-12-16 05:03:34 +0000 UTC} {ID:2 Title:second Body:x Created:2026-12-16 05:03:34 +0000 UTC}], want third and second
    FAIL
    FAIL	example.com/snipbox	0.008s

Hapus pemeriksaan panjang judul di `createSnippet`:

    --- FAIL: TestCreateValidation (0.00s)
        --- FAIL: TestCreateValidation/long_title (0.00s)
            handlers_test.go:94: got 303, want 422

Keduanya tertangkap. Sekarang hapus pemeriksaan panjang *body*:

```bash
go test -count=1 ./...
```

    ok  	example.com/snipbox	0.007s

Tidak ada yang gagal. Tidak ada test untuk batas 20000 karakter, jadi
batas itu bisa hilang tanpa ada yang sadar. (`-count=1` mencegah Go
memakai ulang hasil yang di-cache.) Batalkan setiap perubahan dengan
`git restore`.

Ini bentuk manual dari mutation testing, dan butuh semenit per perubahan.
Lakukan untuk aturan yang penting: batas, pemeriksaan akses, escaping. Kamu
juga bisa meminta Claude melakukannya:

```text
In store.go, change ORDER BY id DESC to ORDER BY id ASC, run
go test ./..., show me which test fails, then restore the line with
git restore store.go.
```

::: warn
Test yang ditulis Claude bersamaan dengan kode yang diujinya berbagi
pemahaman Claude tentang tugasnya. Kalau pemahaman itu salah, keduanya
salah dengan cara yang sama, dan test-nya lolos. Test yang ditulis dari
spec, atau dengan test lebih dulu (bagian berikutnya), lebih kecil
kemungkinannya berbagi kesalahan itu.
:::

## Test lebih dulu: tampilan raw

Tampilan raw dari spec masih belum ada. Bangun dengan urutan terbalik:
test dulu, lalu jalankan dan lihat test-nya gagal, baru kodenya.

```text
Add GET /snippets/{id}/raw (spec.md) test first:
1. Write TestRawSnippet in handlers_test.go: create a snippet whose
   body is <b>hello</b>, GET its /raw URL, expect 200, Content-Type
   text/plain; charset=utf-8, and the body unchanged.
2. Run it and show me that it fails, and why.
3. Then implement the handler and the route, and run go test ./...
Do not change the test after step 2 without asking me.
```

Langkah 2 adalah intinya. Test yang belum pernah gagal belum terbukti
mendeteksi apa pun. Di sini ia gagal karena alasan yang diharapkan:

    --- FAIL: TestRawSnippet (0.00s)
        handlers_test.go:120: got status 404, want 200
    FAIL
    FAIL	example.com/snipbox	0.003s

404, karena route-nya belum ada. Kalau gagal karena alasan lain (compile
error, helper yang salah), test-nya sendiri yang perlu diperbaiki dulu.
Setelah langkah 3:

    === RUN   TestRawSnippet
    --- PASS: TestRawSnippet (0.00s)
    PASS
    ok  	example.com/snipbox	0.004s

Body test-nya adalah `<b>hello</b>`, bukan teks biasa, jadi tampilan raw
yang meng-escape HTML akan gagal. File test-nya adalah
[`exercises/18/raw_test.go`](../exercises/18/raw_test.go). Salinan
referensi v1 memeriksa tampilan raw di dalam `TestCreateAndView`;
keduanya sama-sama baik.

Baris terakhir prompt melindungi prosesnya. Ketika implementasi tidak
lolos test-nya, jalan pintas yang mudah adalah mengubah test-nya.
Kadang test-nya memang salah; kalau begitu, kamu yang memutuskan, bukan
Claude.

## Race detector

```bash
go test -race ./...
```

    ok  	example.com/snipbox	1.046s

`-race` mem-build program dengan pemeriksaan data race: dua goroutine
memakai memori yang sama pada waktu yang sama, setidaknya satu sedang
menulis. Server HTTP menjalankan setiap request di goroutine-nya sendiri,
jadi map atau counter bersama tanpa lock adalah race. Snipbox v1 tidak
punya state bersama yang bisa berubah selain database, dan race detector
tidak menemukan apa-apa. [Bab 25](25-stability-scan.html) punya versi di
mana ia menemukannya.

Race detector butuh cgo, dan karena itu butuh compiler C. Di Linux dan
macOS dengan developer tools yang biasa, ia berjalan. Di Windows tanpa
compiler C, `go test -race` gagal dengan error soal cgo; itulah sebabnya
`CLAUDE.md` bilang tambahkan `-race` kalau tersedia.

## Coverage

```bash
go test -cover ./...
```

    ok  	example.com/snipbox	0.008s	coverage: 66.7% of statements

Per fungsi:

```bash
go test -coverprofile=cover.out ./...
go tool cover -func=cover.out
```

    example.com/snipbox/app.go:92:		serverError	0.0%
    example.com/snipbox/handlers.go:29:	healthz		0.0%
    example.com/snipbox/handlers.go:38:	newSnippetForm	0.0%
    example.com/snipbox/handlers.go:42:	createSnippet	77.8%
    example.com/snipbox/handlers.go:99:	rawSnippet	80.0%
    example.com/snipbox/main.go:12:		main		0.0%
    example.com/snipbox/store.go:60:	Ping		0.0%
    ...
    total:					(statements)	66.7%

(`go tool cover -html=cover.out` menampilkan hal yang sama di browser,
dengan baris yang tidak tercakup berwarna merah.) Coverage menunjukkan apa
yang tidak pernah *dijalankan* test. Coverage tidak menunjukkan apa yang
diperiksa: baris batas body di `createSnippet` berjalan di setiap test
validasi, jadi dihitung tercakup, padahal menghapusnya tidak merusak test
apa pun. Pakai coverage untuk menemukan fungsi yang belum di-test
(`healthz`, form snippet baru), bukan sebagai skor yang harus dinaikkan.
`main` di 0% itu normal; ia diperiksa dengan menjalankan programnya.

## Test di dalam siklus prompt

Mulai sekarang, prompt fitur menyertakan test-nya:

- **Untuk perilaku baru**: test dulu, tunjukkan kegagalannya, lalu
  implementasikan.
- **Untuk bug**: test yang mereproduksinya, lalu perbaikannya. Test-nya
  tetap ada dan mencegah bug itu kembali.
- **Untuk refactoring**: sama sekali tidak ada perubahan test; test yang
  ada harus lolos sebelum dan sesudahnya ([Bab 21](21-refactoring.html)).

Dan `go test ./...` dijalankan sebelum setiap commit.

## PR (pekerjaan rumah)

Kerjakan di repository Snipbox-mu. Solusinya berupa file Go di
`exercises/18/homework/solutions/` yang bisa kamu salin ke sebelah test
yang sudah ada.

::: homework
### Soal 1 — Batas body

Tulis test untuk acceptance criterion 8 di spec (body 20000 karakter
diterima, 20001 ditolak). Tunjukkan bahwa test itu gagal ketika
pemeriksaan panjang body dihapus. Tambahkan kasus yang akan gagal kalau
panjangnya dihitung dalam byte.

### Soal 2 — Test yang lolos karena alasan yang salah

`TestBodyIsEscaped` hanya memeriksa bahwa `<script>alert(1)` tidak ada di
halaman. Di tantangan Bab 17, test ini lolos pada salinan rusak, di mana
halamannya adalah 500. Tulis ulang supaya gagal pada salinan rusak dan
lolos pada salinan yang berjalan.

### Soal 3 — Handler yang tidak tercakup

`healthz` dan `newSnippetForm` ada di coverage 0%. Tulis test untuk
keduanya. Untuk masing-masing, sebutkan dalam satu kalimat seperti apa
bug di sana terlihat oleh pengguna.

### Tantangan — Regression test

Tulis test yang seharusnya menangkap panic di Bab 17 (halaman depan
dengan hasil kosong). Jalankan terhadap salinan rusak (dengan hanya embed
yang diperbaiki) dan terhadap salinanmu yang berjalan.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](18-tests-solutions.html).
