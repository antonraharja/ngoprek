# 21. Refactoring

Refactoring mengubah struktur kode tanpa mengubah apa yang dilakukannya.
Ini salah satu pekerjaan yang dikerjakan agent dengan baik: perubahannya
mekanis, tersebar di banyak baris, dan membosankan kalau dikerjakan dengan
tangan. Ini juga tempat agent bisa merusak dengan diam-diam. Perubahan
perilaku yang tersembunyi di refactor 200 baris sulit dilihat, dan agent
yang tidak bisa membuat test lulus mungkin mengubah test-nya.

Bab ini menyusun aturan yang membuat refactor bersama Claude aman: test
dulu, satu perubahan per prompt, file test tidak disentuh, commit setelah
setiap langkah. Contohnya memakai `exercises/21/before/`, versi Snipbox v1
dengan kode yang terduplikasi. Kalau di-refactor langkah demi langkah,
versi itu menjadi v1 yang kamu bangun di Bagian 4.

## Jaring pengaman lebih dulu

Refactor hanya seaman test di sekitarnya. Sebelum memintanya, periksa apa
yang dicakup test:

```bash
cd exercises/21/before
go test -cover ./...
```

Output:

    ok  	example.com/snipbox	0.026s	coverage: 67.3% of statements

Dua pertiga statement dijalankan selama test. Yang mana yang tidak?

```bash
go test -coverprofile=cover.out ./...
go tool cover -func=cover.out
```

Output (baris untuk `handlers.go` dan `store.go`):

    example.com/snipbox/handlers.go:18:	home		66.7%
    example.com/snipbox/handlers.go:31:	healthz		0.0%
    example.com/snipbox/handlers.go:40:	newSnippetForm	0.0%
    example.com/snipbox/handlers.go:44:	createSnippet	77.8%
    example.com/snipbox/handlers.go:74:	viewSnippet	83.3%
    example.com/snipbox/handlers.go:92:	rawSnippet	69.2%
    example.com/snipbox/store.go:41:	OpenStore	66.7%
    example.com/snipbox/store.go:58:	Close		100.0%
    example.com/snipbox/store.go:61:	Ping		0.0%
    example.com/snipbox/store.go:64:	CreateSnippet	75.0%
    example.com/snipbox/store.go:74:	Snippet		83.3%
    example.com/snipbox/store.go:95:	ListSnippets	87.5%
    example.com/snipbox/store.go:129:	escapeLike	100.0%

Refactor `viewSnippet` dan `rawSnippet` cukup tercakup. Refactor `healthz`
sama sekali tidak tercakup: kalau rusak, tidak ada test yang akan
memberitahu. Baris yang tidak tercakup di fungsi-fungsi yang tercakup
kebanyakan adalah cabang error (database yang gagal), dan itu normal.

Coverage adalah petunjuk, bukan bukti. Sebuah baris bisa berjalan selama
test tanpa ada assertion yang memeriksa hasilnya. Baca test untuk kode yang
akan kamu ubah, bukan hanya persentasenya.

Kalau jaringnya berlubang, tambal sebelum refactor, dalam langkah
terpisah:

```text
Add tests for the current behavior of healthz and newSnippetForm.
Do not change any non-test file. If a test shows behavior that looks
wrong, keep the test matching the current behavior and tell me.
```

Kalimat terakhir itu penting. Test yang ditulis sebelum refactor
menggambarkan apa yang dilakukan kode sekarang. Kalau Claude menemukan bug
saat menulisnya, kamu ingin diberi tahu, bukan bug itu diperbaiki di commit
yang sama.

## Satu refactor per prompt

`exercises/21/before/store.go` punya kode scan yang sama dua kali: sekali
di `Snippet`, sekali di loop `ListSnippets`. `handlers.go` punya dua belas
baris yang sama yang mem-parse `{id}` dan memuat snippet di `viewSnippet`
dan `rawSnippet`. Itu dua refactor. Minta satu:

```text
Refactor store.go: Snippet and ListSnippets both scan a row into a
Snippet and parse the created time. Move that into one function
scanSnippet that takes something with a Scan method, so it works for
both *sql.Row and *sql.Rows.

Behavior must not change. Do not edit any *_test.go file.
Run go vet ./... and go test ./..., then show git diff --stat.
```

Prompt itu menyebut duplikasinya, bentuk hasilnya, dan tiga aturan: tanpa
perubahan perilaku, tanpa edit test, dan pemeriksaan di akhir. "Rapikan
store.go" yang samar mengundang Claude mengganti nama, menyusun ulang
fungsi, dan memperbaiki komentar di diff yang sama.

Jawaban Claude diakhiri dengan pemeriksaan itu. Jalankan sendiri juga; yang
kamu commit adalah diff-nya, bukan ringkasannya:

```bash
git diff --stat
```

Output:

     store.go | 42 +++++++++++++++++++++---------------------
     1 file changed, 21 insertions(+), 21 deletions(-)

Satu file, sesuai permintaan. Lalu file test-nya:

```bash
git diff --stat -- '*_test.go'
```

Perintah ini tidak mencetak apa pun: tidak ada file test yang berubah. Lalu
test-nya:

```bash
go test -count=1 ./...
```

Output:

    ok  	example.com/snipbox	0.008s

`-count=1` mencegah Go memakai ulang hasil yang di-cache, jadi test-nya
benar-benar dijalankan terhadap kode baru. Commit, lalu minta refactor kedua
di prompt baru:

```bash
git commit -am "Extract scanSnippet from Snippet and ListSnippets"
```

Hasil refactor pertama adalah fungsi `scanSnippet` dan interface `scanner`
di Snipbox v1:

```go
type scanner interface{ Scan(dest ...any) error }

func scanSnippet(sc scanner) (Snippet, error) {
	var sn Snippet
	var created string
	if err := sc.Scan(&sn.ID, &sn.Title, &sn.Body, &created); err != nil {
		return Snippet{}, err
	}
	// ... parse created ...
}
```

`*sql.Row` dan `*sql.Rows` sama-sama punya method `Scan(dest ...any) error`,
jadi keduanya memenuhi interface itu tanpa perlu diubah.

## Kenapa satu per satu

Dua refactor dalam satu diff lebih mahal daripada dua diff:

- Kalau sebuah test gagal, kamu tidak bisa tahu perubahan mana penyebabnya.
- Review-nya lebih sulit: baris dari kedua perubahan bercampur di hunk yang
  sama.
- Langkah kedua yang buruk memaksamu membuang langkah pertama yang baik,
  kecuali kamu memisahkan diff-nya dengan tangan.

Dengan commit setelah setiap langkah, langkah yang gagal hanya berharga
satu `git restore`. [Bab 19](19-small-steps.html) menyampaikan hal yang sama
untuk fitur; untuk refactor ini lebih berlaku lagi, karena refactor
seharusnya tidak mengubah apa pun yang terlihat.

::: try-this
Di `exercises/21/before/`, buat repository Git dan commit. Lalu minta
refactor kedua (`snippetFromURL`) dengan prompt berbentuk sama seperti yang
pertama. Periksa tiga hal: daftar file, file test, run test.
:::

## Test yang berubah

Kadang refactor memang butuh perubahan test. Mengganti nama fungsi yang
di-export atau mengubah signature merusak kode test yang memanggilnya.
Aturannya bukan "jangan pernah sentuh test", tetapi "perubahan test
terlihat dan mekanis". Dua cara menjaganya:

- Katakan di prompt: "File test hanya boleh berubah di tempat yang
  memanggil `CreateSnippet`; tidak ada assertion yang boleh berubah."
- Pisahkan: pertama refactor dengan fungsi lama dipertahankan sebagai
  wrapper tipis, lalu commit kedua yang memperbarui pemanggilnya dan
  menghapus wrapper itu.

Kalau sebuah file test berubah, baca hunk-nya dengan kehati-hatian yang
sama seperti di [Bab 20](20-reviewing-code.html). Assertion yang nilai
harapannya berubah berarti perilakunya berubah, apa pun kata pesan
commit-nya.

## Perilaku di luar test

Test memeriksa apa yang terpikir untuk diperiksa seseorang. Untuk app web
ada pemeriksaan tambahan yang murah: simpan output dari daftar halaman
tetap dari build lama, lalu dari build baru, dan bandingkan.
`exercises/21/snapshot-pages.sh` melakukan ini dengan `curl`:

```bash
./snapshot-pages.sh http://localhost:4000 out-before
# stop the old build, start the new one on the same database file
./snapshot-pages.sh http://localhost:4000 out-after
diff -r out-before out-after && echo "no differences"
```

Output, membandingkan `exercises/21/before/` dengan Snipbox v1 pada
database dengan satu snippet:

    saved 7 pages in out-before
    saved 7 pages in out-after
    no differences

Setiap file yang disimpan berisi body halaman dan status code-nya, jadi
halaman yang berubah dari 404 menjadi 500 juga terlihat. Halaman yang berisi
waktu saat ini tidak bisa dibandingkan dengan cara ini; Snipbox hanya
menampilkan waktu yang tersimpan.

## /simplify

Claude Code menyertakan perintah `/simplify`. Perintah ini menjalankan
beberapa agent review secara paralel pada kode yang berubah, masing-masing
mencari satu jenis perbaikan: kode yang bisa memakai ulang sesuatu yang
sudah ada, kode yang bisa lebih sederhana, kode yang tidak efisien, dan kode
di tingkat abstraksi yang salah. Lalu perintah ini menerapkan perbaikannya.
Perintah ini tidak mencari bug; itu tugas `/code-review`
([Bab 20](20-reviewing-code.html)). Sebuah target bisa menyusul perintahnya,
misalnya file atau direktori.

Pakai seperti refactor lainnya:

- Mulai dari sebuah commit, supaya perubahannya membentuk satu diff.
- Jalankan test dan bandingkan halaman sesudahnya.
- Review diff-nya. Terima yang membuat kode lebih jelas, dan buang yang
  hanya memindahkan kode. `git restore` pada satu file membuang
  perubahannya.
- Kalau perintah ini mengubah banyak file, commit bagian-bagiannya secara
  terpisah dengan `git add -p`.

Usulan penyederhanaan adalah klaim, sama seperti temuan review. "Fungsi ini
tidak dipakai" bisa salah kalau ada yang memanggilnya lewat interface,
template, atau reflection.

## Seberapa besar strukturnya?

Snipbox adalah satu `package main` sekitar seribu baris di v2. Kalau diminta
"memperbaiki struktur", Claude sering menyarankan memecahnya menjadi
`internal/store`, `internal/web` dan `cmd/snipbox`. Itu tata letak yang
wajar untuk app yang lebih besar, dan itu memindahkan hampir setiap baris,
yang membuat setiap diff berikutnya di buku ini lebih sulit dibandingkan.
Untuk pertanyaan seperti ini, minta pilihan sebelum ada kode:

```text
Do not change any files. Snipbox is one package main with about 1000
lines. Give me two or three options for its package layout, with what
each would cost now (files moved, tests changed) and what it would make
easier later. Recommend one, and say what would make you change the
recommendation.
```

Buku ini tetap memakai satu package. Keputusan itu masuk ke `CLAUDE.md`,
supaya session berikutnya tidak membukanya lagi.

## PR (pekerjaan rumah)

File untuk PR ada di `exercises/21/`.

::: homework
### Soal 1 — Tambal jaringnya

Dengan output coverage di bab ini, daftar fungsi-fungsi di
`exercises/21/before/` yang tidak dijalankan test mana pun. Untuk
masing-masing, tulis satu test yang akan kamu minta sebelum me-refactor-nya,
dalam bentuk kalimat ("GET /healthz mengembalikan 200 dan body ok"). Lalu
tulis prompt untuk test-test itu.

### Soal 2 — Dua refactor, dua commit

Kerjakan kedua refactor di `exercises/21/before/` bersama Claude, satu
prompt dan satu commit masing-masing. Setelah setiap langkah, periksa daftar
file, file test, dan run test. Di akhir, bandingkan hasilmu dengan
`projects/03-snipbox-v1/finished/` memakai `diff -r`. Jelaskan setiap
perbedaan yang kamu temukan.

### Soal 3 — Pisahkan validasinya

`createSnippet` di Snipbox v1 memeriksa judul dan body secara inline. Tulis
prompt yang memindahkan pemeriksaan ini ke fungsi
`validateSnippet(title, body string) []string`, dengan file unit test baru
untuknya. File test mana yang boleh berubah, dan mana yang tidak?

### Tantangan — Refactor yang bukan refactor

Seseorang menyederhanakan `render` di `app.go` supaya mengeksekusi template
langsung ke `http.ResponseWriter`, bukan ke buffer lebih dulu. Test-nya
masih lulus. Perilaku apa yang berubah? Jelaskan sebuah error template dan
apa yang diterima browser sebelum dan sesudahnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](21-refactoring-solutions.html).
