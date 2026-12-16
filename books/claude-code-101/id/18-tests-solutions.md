# 18. Test — Solusi PR

File solusinya ada di `exercises/18/homework/solutions/`. File-file itu ada
di package `main` dan memakai helper dari `handlers_test.go`
(`newTestServer`, `create`, `get`), jadi salin ke direktori Snipbox-mu di
sebelah test yang sudah ada.

## Soal 1 — Batas body

**Soal.** Uji acceptance criterion 8, buktikan test-nya mendeteksi
pemeriksaan yang hilang, dan tangkap penghitungan dalam byte.

**Cara berpikir.** Batas punya dua sisi: nilai valid terbesar dan nilai
tidak valid terkecil. Uji keduanya. Kasus ketiga menyasar satu
implementasi salah tertentu: `len(body)` menghitung byte, jadi body berisi
20000 karakter dua byte (`é` adalah dua byte di UTF-8) adalah 40000 byte
dan akan ditolak.

**Solusi yang dikerjakan.**
[`body_limit_test.go`](../exercises/18/homework/solutions/body_limit_test.go):

```go
func TestBodyLengthLimit(t *testing.T) {
	srv := newTestServer(t)
	tests := []struct {
		name string
		body string
		want int
	}{
		{"at the limit", strings.Repeat("a", maxBody), http.StatusSeeOther},
		{"one over", strings.Repeat("a", maxBody+1), http.StatusUnprocessableEntity},
		// Characters, not bytes: 20000 two-byte characters are allowed.
		{"multibyte at the limit", strings.Repeat("é", maxBody), http.StatusSeeOther},
	}
	for _, tt := range tests {
		t.Run(tt.name, func(t *testing.T) {
			res := create(t, srv, "limit", tt.body)
			if res.StatusCode != tt.want {
				t.Errorf("got %d, want %d", res.StatusCode, tt.want)
			}
		})
	}
}
```

Dengan pemeriksaan panjang body dihapus dari `createSnippet`:

    --- FAIL: TestBodyLengthLimit (0.00s)
        --- FAIL: TestBodyLengthLimit/one_over (0.00s)
            body_limit_test.go:28: got 303, want 422

Dengan `len(body) > maxBody` alih-alih `utf8.RuneCountInString`:

    --- FAIL: TestBodyLengthLimit (0.00s)
        --- FAIL: TestBodyLengthLimit/multibyte_at_the_limit (0.00s)
            body_limit_test.go:28: got 422, want 303

Setiap mutasi tertangkap oleh tepat satu kasus yang ditulis untuknya.

**Kesalahan umum.** Memakai `maxBody` di test itu disengaja: kalau
batasnya berubah di spec dan di konstanta, test-nya ikut. Menulis `20000`
di test juga bisa dibenarkan (test-nya lalu mengunci angka itu). Memakai
body yang jauh lebih besar seperti 50000 untuk kasus "lebih" tidak bisa
dibenarkan: test-nya juga lolos untuk batas 30000.

## Soal 2 — Test yang lolos karena alasan yang salah

**Soal.** Buat `TestBodyIsEscaped` gagal pada salinan rusak.

**Cara berpikir.** Test ini memeriksa bahwa sesuatu *tidak ada*. Halaman
error, halaman kosong, halaman 404: semuanya tidak berisi script, jadi
semuanya lolos. Test ketiadaan butuh pemeriksaan bahwa halamannya adalah
halaman yang benar, dan pemeriksaan bahwa teks escaped yang diharapkan
*ada*.

**Solusi yang dikerjakan.**
[`escaped_test.go`](../exercises/18/homework/solutions/escaped_test.go):

```go
func TestBodyIsEscaped(t *testing.T) {
	srv := newTestServer(t)
	res := create(t, srv, "xss", "<script>alert(1)</script>")
	code, body := get(t, srv, res.Header.Get("Location"))
	if code != http.StatusOK {
		t.Fatalf("got status %d, want 200", code)
	}
	if strings.Contains(body, "<script>alert(1)") {
		t.Error("snippet body was not escaped")
	}
	if !strings.Contains(body, "&lt;script&gt;alert(1)&lt;/script&gt;") {
		t.Error("escaped snippet body not found on the page")
	}
}
```

Pada salinan rusak (embed sudah diperbaiki):

    --- FAIL: TestBodyIsEscaped (0.00s)
        escaped_test.go:17: got status 500, want 200

Pada salinan yang berjalan, test-nya lolos.

**Kesalahan umum.** Hanya memeriksa status. Kalau begitu, halaman yang
menampilkan snippet tanpa escaping hanya akan gagal di pemeriksaan
pertama kalau ia crash. Ketiga pemeriksaan dibutuhkan: halaman yang benar,
tidak ada script mentah, teks escaped ada.

## Soal 3 — Handler yang tidak tercakup

**Solusi yang dikerjakan.**
[`healthz_test.go`](../exercises/18/homework/solutions/healthz_test.go)
berisi `TestHealthz` (200 dan persis `"ok\n"`) dan `TestNewSnippetForm`
(200, dan form-nya mengirim ke `/snippets` dengan field `title` dan
`body`). Dengan keduanya:

    ok  	example.com/snipbox	0.009s	coverage: 70.0% of statements

dan per fungsi:

    example.com/snipbox/handlers.go:29:	healthz		60.0%
    example.com/snipbox/handlers.go:38:	newSnippetForm	100.0%
    example.com/snipbox/store.go:60:	Ping		100.0%

Seperti apa bug terlihat oleh pengguna:

- **healthz**: secara langsung, tidak terlihat. Monitor atau script
  deployment yang memeriksa `/healthz` akan melaporkan app mati padahal
  hidup, atau hidup padahal database-nya hilang. 40% yang hilang adalah
  cabang kegagalan, yang butuh database yang gagal di-ping; mengujinya
  berarti menutup store sebelum request. Bisa, dan soal pertimbangan.
- **newSnippetForm**: form yang nama field-nya tidak cocok dengan yang
  dibaca `createSnippet`. Setiap pengiriman akan menjawab 422 "Title must
  be 1 to 100 characters" padahal pengguna sudah mengetik judul. Test-nya
  memeriksa nama-nama itu karena itulah kontrak antara kedua handler.

**Kesalahan umum.** Menguji bahwa halaman form berisi kata "New snippet".
Itu memeriksa teks template, yang bisa berubah karena alasan baik, dan
bukan nama field, yang tidak bisa berubah tanpa merusak app.

## Tantangan — Regression test

**Solusi yang dikerjakan.**
[`empty_list_test.go`](../exercises/18/homework/solutions/empty_list_test.go)
membuat satu snippet, lalu meminta dua pencarian yang tidak menemukan
apa-apa:

```go
func TestHomeEmptyResult(t *testing.T) {
	srv := newTestServer(t)
	create(t, srv, "Hello", "hello world")
	for _, path := range []string{"/?q=nothing-matches", "/?q=%25"} {
		if code, _ := get(t, srv, path); code != http.StatusOK {
			t.Errorf("%s: got %d, want 200", path, code)
		}
	}
}
```

Pada salinan rusak:

    --- FAIL: TestHomeEmptyResult (0.00s)
        empty_list_test.go:15: Get "http://127.0.0.1:39441/?q=nothing-matches": EOF

`EOF` adalah sisi client dari panic itu: server menutup koneksi tanpa
menjawab. Pada salinan yang berjalan, test-nya lolos. (Path kedua,
pencarian `%`, juga memeriksa bahwa karakter wildcard tidak menemukan
apa-apa kalau tidak ada judul yang memuatnya.)

`TestHomeEmpty` sudah mencakup database kosong. Test ini mencakup kasus
yang diprediksi hipotesis di [Bab 17](17-running-and-debugging.html): ada
data di database, hasilnya kosong. Regression test harus mencakup apa
yang sebenarnya salah, termasuk varian yang tidak kamu laporkan tetapi
kamu temukan saat debugging. Helper `get` berhenti di request gagal
pertama, itulah sebabnya hanya satu path yang dilaporkan; itu cukup untuk
melihat bug-nya.
