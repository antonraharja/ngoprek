# 28. Memperbaiki temuan — Solusi PR

File-nya ada di `exercises/28/homework/solutions/`.

## Soal 1 — Test untuk penghitung view

**Cara memikirkannya.** Test yang sudah ada mengirim request bersamaan
tetapi tidak memeriksa apa pun tentang hasilnya. Test yang memeriksa
jumlah persisnya mengubah "penambahan yang hilang" menjadi kegagalan yang
tidak butuh race detector, asalkan penambahan cukup sering hilang.

**Contoh solusi.** `exercises/28/homework/solutions/views_test.go`:

```go
func TestViewCountIsExact(t *testing.T) {
	_, srv := newTestServer(t)
	ana := newClient(t, srv)
	ana.register("ana")
	loc := ana.create("popular", "read me", true)

	var wg sync.WaitGroup
	for range 20 {
		wg.Go(func() {
			res, err := http.Get(srv.URL + loc)
			if err != nil {
				t.Error(err)
				return
			}
			res.Body.Close()
		})
	}
	wg.Wait()

	_, body := ana.get(loc) // the 21st view
	if !strings.Contains(body, " 21 views ") {
		t.Fatalf("want 21 views, page says: %q", body[strings.Index(body, `<p class="meta">`):strings.Index(body, "<pre>")])
	}
}
```

Di starter, tanpa `-race`, tiga run berturut-turut:

    ok  	example.com/snipbox	0.063s
    ok  	example.com/snipbox	0.063s
    ok  	example.com/snipbox	0.063s

Jumlahnya benar setiap kali. Dengan `-race`, test yang sama gagal dengan
`WARNING: DATA RACE`. Setelah perbaikan dengan mutex, test itu lolos
dengan `-race`:

    --- PASS: TestViewCountIsExact (1.12s)

Jadi jawaban pertanyaannya adalah tidak: jumlah yang persis adalah test
yang berguna untuk fiturnya, dan test yang buruk untuk race-nya. Dua
puluh penambahan jarang bertabrakan. Simpan keduanya: test ini untuk
perilakunya, `-race` di CI untuk konkurensinya.

## Soal 2 — Terima secara tertulis

**Cara memikirkannya.** Risiko yang diterima butuh fakta yang sama dengan
sebuah temuan (apa, di mana, seberapa buruk), ditambah alasan kenapa
risiko itu bisa diterima sekarang dan sebuah kondisi yang mengakhiri
penerimaan itu.

**Contoh solusi.**

    ### 9. Webhook goroutine per snippet — ACCEPTED 2026-12-16

    After the fix, each saved snippet starts one goroutine that posts to
    the webhook and gives up after 5 seconds (notifyClient.Timeout).
    Remaining risk: a slow webhook and a burst of saves keep up to
    (saves per 5 seconds) goroutines and connections open.

    Why accepted: Snipbox has a handful of users; saving requires a login;
    a burst of 1000 saves holds 1000 goroutines for 5 seconds, which the
    server handles.

    Revisit when: Snipbox is opened to public registration, the webhook
    log shows timeouts, or saves per minute exceed 100. The fix then is
    one worker goroutine with a bounded channel, dropping (and logging)
    notifications when the channel is full.

    Owner: ana

Tanggal, pemilik yang disebut namanya, dan pemicu yang konkret adalah
pembeda antara risiko yang diterima dan risiko yang terlupakan.

## Soal 3 — Highlight versi pendek

**Cara memikirkannya.** Escape mengubah `&` menjadi `&amp;` dan `<`
menjadi `&lt;`. Query yang cocok dengan sebagian dari rangkaian escape
seperti itu akan mendapat tag `<mark>` yang disisipkan di tengahnya.

**Contoh solusi.** `exercises/28/homework/solutions/highlight_short_test.go`
menaruh kedua versi berdampingan:

```go
func highlightShort(title, q string) template.HTML {
	t := template.HTMLEscapeString(title)
	eq := template.HTMLEscapeString(q)
	return template.HTML(strings.ReplaceAll(t, eq, "<mark>"+eq+"</mark>"))
}
```

```bash
go test -run TestHighlightShort -v ./...
```

    highlight_short_test.go:25: title="Tom & Jerry" q="amp"
          short: Tom &<mark>amp</mark>; Jerry
          fixed: Tom &amp; Jerry
    highlight_short_test.go:25: title="a < b" q="lt"
          short: a &<mark>lt</mark>; b
          fixed: a &lt; b
    highlight_short_test.go:25: title="<script>alert(1)</script>" q="script"
          short: &lt;<mark>script</mark>&gt;alert(1)&lt;/<mark>script</mark>&gt;
          fixed: &lt;<mark>script</mark>&gt;alert(1)&lt;/<mark>script</mark>&gt;

Pencarian `amp` membuat judul "Tom & Jerry" tampil sebagai
`Tom &amp; Jerry` dengan `amp` di-highlight: entity-nya rusak, dan browser
menampilkan karakter-karakternya. Versi yang benar sama sekali tidak
cocok, karena judulnya tidak mengandung "amp".

Apakah ini XSS? Bukan. Satu-satunya markup yang ditambahkan versi pendek
adalah `<mark>` dan `</mark>`. Judul dan query sudah di-escape sebelum
penggantian, jadi keduanya tidak bisa memuat `<` sendiri, dan memecah
sebuah entity tidak bisa menciptakannya: `&<mark>lt</mark>;` tampil
sebagai teks `&lt;`, bukan sebagai `<`. Ini bug tampilan. Itu membuatnya
berseverity low, dan tetap menjadi alasan untuk memilih versi yang tidak
pernah mengedit teks yang sudah di-escape.

## Tantangan — Perbaikan struktural untuk temuan 3

**Cara memikirkannya.** Bug-nya bisa terjadi karena `Store.Snippet`
mengembalikan snippet apa pun dan setiap handler harus ingat untuk
memeriksa. Jadikan pemeriksaan itu bagian dari satu-satunya cara memuat
snippet.

**Contoh solusi.** Dua perubahan:

1. Ganti `Store.Snippet(id)` dengan
   `Store.VisibleSnippet(id, viewerID int64)`, yang query-nya membawa
   aturannya:

   ```sql
   SELECT ... FROM snippets s JOIN users u ON u.id = s.owner_id
   WHERE s.id = ? AND (s.public = 1 OR s.owner_id = ?)
   ```

   Snippet private milik orang lain menjadi `ErrNotFound`, persis seperti
   snippet yang tidak ada. Tidak ada handler yang bisa mendapat snippet
   tanpa memberikan viewer. (Delete sudah bekerja seperti ini:
   `DELETE ... WHERE id = ? AND owner_id = ?`.)
2. Sebuah test yang mengenal setiap route dengan `{id}`:

   ```go
   var snippetRoutes = []string{"/snippets/%d", "/snippets/%d/raw"}
   ```

   Test ini membuat snippet private untuk `ana` dan me-request setiap
   route sebagai `budi` dan sebagai pengunjung, dengan harapan 404. Test
   kedua gagal kalau ada route dengan `{id}` yang didaftarkan tetapi
   tidak ada di daftar itu; untuk itu, simpan tabel route dalam satu
   slice yang di-loop oleh `routes()`, lalu bandingkan dengan
   `snippetRoutes`.

Test kedua inilah yang akan menangkap kasus akhir pekan: handler
`rawSnippet` yang baru didaftarkan di route yang sudah ada, tetapi
`/snippets/{id}/download` yang baru akan tertangkap oleh perbandingan
daftar itu.
