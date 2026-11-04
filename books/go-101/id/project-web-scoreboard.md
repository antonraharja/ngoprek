# Mini-proyek Bagian 7: Papan Skor Web

Ini proyek terakhir di buku ini. Proyek ini memakai sedikit dari semuanya: tipe yang menjaga aturannya seperti di Bab 30, error seperti di Bab 21, pengurutan dengan fungsi bernama
seperti di Bab 28, formulir seperti di Bab 33, template seperti di Bab 34, serta JSON dan mutex seperti di Bab 35. Tidak ada yang baru di dalamnya, kecuali satu bagian kecil dari
`fmt.Errorf`, yang dijelaskan di petunjuk.

## Apa yang harus dibuat

Server di `http://localhost:8080` yang menyimpan papan berisi pemain dan skornya:

| Rute | Yang dilakukan |
|------|----------------|
| `GET /` | Menampilkan papan, skor tertinggi lebih dulu, dengan formulirnya. |
| `POST /players` | Menambah pemain dengan skor 0, dari nilai formulir `name`. |
| `POST /points` | Mengubah skor pemain, dari nilai formulir `name` dan `points`. |

Aturan yang harus selalu benar:

- Nama tidak kosong dan paling banyak 30 karakter, dan tidak ada dua pemain dengan nama yang sama.
- Skor selalu dari 0 sampai 1000000.
- Satu perubahan dari -1000 sampai 1000, dan bukan 0.
- Skor yang sama ditampilkan menurut urutan nama.

Ketika formulir berhasil, jawabannya status 303 dan redirect ke `/`. Ketika melanggar aturan, papan ditampilkan lagi dengan pesan, dan dengan status 400. Pemain yang tidak dikenal
mendapat status 404. Penyimpanan yang gagal mendapat status 500, dan papan tetap seperti semula.

Dari jalan yang sebenarnya, dengan tiga pemain, inilah nama dan skor di halaman:

    <td>Ada</td>
    <td>90</td>
    <td>Arif</td>
    <td>40</td>
    <td>Keiko</td>
    <td>40</td>

Response-nya:

    curl.exe -i -d "name=Keiko" http://localhost:8080/players
    HTTP/1.1 400 Bad Request
    <p class="error">Keiko is already on the board.</p>

    curl.exe -i -d "name=Keiko&points=abc" http://localhost:8080/points
    HTTP/1.1 400 Bad Request
    <p class="error">Points must be a whole number.</p>

    curl.exe -i -d "name=Keiko&points=5000" http://localhost:8080/points
    HTTP/1.1 400 Bad Request
    <p class="error">Points must be from -1000 to 1000, and not 0.</p>

    curl.exe -i -d "name=Keiko&points=-50" http://localhost:8080/points
    HTTP/1.1 400 Bad Request
    <p class="error">Keiko has 40 points, so cannot lose 50.</p>

    curl.exe -i -d "name=Nobody&points=5" http://localhost:8080/points
    HTTP/1.1 404 Not Found
    <p class="error">There is no player with that name.</p>

    curl.exe -i -d "name=Keiko&points=-10" http://localhost:8080/points
    HTTP/1.1 303 See Other
    Location: /

Nama seperti `<i>x</i>` ditampilkan sebagai teks:

    <td>&lt;i&gt;x&lt;/i&gt;</td>
    <input type="hidden" name="name" value="&lt;i&gt;x&lt;/i&gt;">

## Susunan file

Kedua versi ada di `projects/web-scoreboard/`:

    starter/
        go.mod
        main.go
        scoreboard/
            scoreboard.go
        templates/
            board.html
    finished/
        go.mod
        main.go
        scoreboard/
            scoreboard.go
        templates/
            board.html

Untuk mengerjakan starter, masuk ke foldernya dan pakai `go run .`:

    cd projects/web-scoreboard/starter
    go run .

Untuk menjalankan versi yang sudah selesai:

    cd projects/web-scoreboard/finished
    go run .

Untuk kembali ke `go-work` sesudahnya:

    cd ../../..

Program ini membaca `templates/board.html`, serta membaca dan menulis `scores.json`, keduanya relatif terhadap folder tempat dia berjalan. File data muncul di sebelah `main.go` saat
pemain pertama ditambahkan. Hapus untuk memulai dengan papan kosong.

Starter bisa langsung dijalankan. `main.go` sudah selesai. Halamannya menampilkan formulir dan baris `TODO`, dan setiap formulir mendapat status 400 dengan baris seperti
`TODO: AddPlayer is not written yet.` TODO-nya ada di `scoreboard/scoreboard.go` dan `templates/board.html`.

## Bahan untuk membuatnya

Ini `finished/main.go`, yang juga dimiliki starter:

```go
// Web Scoreboard -- main (finished).
//
// Run from this folder, because the template and the data file are relative to
// it:
//   cd projects/web-scoreboard/finished
//   go run .

package main

import (
	"bytes"
	"errors"
	"fmt"
	"html/template"
	"net/http"
	"strconv"

	"webscoreboard/scoreboard"
)

const templateFile = "templates/board.html"
const dataFile = "scores.json"

// boardData is everything the template needs.
type boardData struct {
	Error   string
	Players []scoreboard.Player
}

var boardTemplate *template.Template
var board *scoreboard.Board

// showBoard builds the page in memory, and sends it only if that worked.
func showBoard(w http.ResponseWriter, status int, message string) {
	data := boardData{Error: message, Players: board.Players()}

	var page bytes.Buffer
	err := boardTemplate.Execute(&page, data)
	if err != nil {
		fmt.Println("Template error:", err)
		http.Error(w, "The page could not be built.", http.StatusInternalServerError)
		return
	}

	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.WriteHeader(status)
	page.WriteTo(w)
}

// finish turns the result of a change into a response: a redirect on success,
// and otherwise the status that fits the error.
func finish(w http.ResponseWriter, r *http.Request, err error) {
	if err == nil {
		http.Redirect(w, r, "/", http.StatusSeeOther)
		return
	}
	if errors.Is(err, scoreboard.ErrNotSaved) {
		fmt.Println("Save error:", err)
		http.Error(w, "The change could not be saved.", http.StatusInternalServerError)
		return
	}
	if errors.Is(err, scoreboard.ErrUnknownPlayer) {
		showBoard(w, http.StatusNotFound, err.Error())
		return
	}
	showBoard(w, http.StatusBadRequest, err.Error())
}

func handleHome(w http.ResponseWriter, r *http.Request) {
	showBoard(w, http.StatusOK, "")
}

func handleAddPlayer(w http.ResponseWriter, r *http.Request) {
	err := board.AddPlayer(r.FormValue("name"))
	finish(w, r, err)
}

func handleAddPoints(w http.ResponseWriter, r *http.Request) {
	points, err := strconv.Atoi(r.FormValue("points"))
	if err != nil {
		showBoard(w, http.StatusBadRequest, "Points must be a whole number.")
		return
	}

	err = board.AddPoints(r.FormValue("name"), points)
	finish(w, r, err)
}

func main() {
	parsed, err := template.ParseFiles(templateFile)
	if err != nil {
		fmt.Println("Could not read the template:", err)
		fmt.Println("Run this program from its own folder, and check the template.")
		return
	}
	boardTemplate = parsed

	opened, err := scoreboard.Open(dataFile)
	if err != nil {
		fmt.Println("Could not load the scores:", err)
		fmt.Println("Fix or remove the file, then start the server again.")
		return
	}
	board = opened

	http.HandleFunc("GET /{$}", handleHome)
	http.HandleFunc("POST /players", handleAddPlayer)
	http.HandleFunc("POST /points", handleAddPoints)

	fmt.Println("Scoreboard running at http://localhost:8080")
	fmt.Println("Press Ctrl+C to stop it.")

	err = http.ListenAndServe("localhost:8080", nil)
	if err != nil {
		fmt.Println("Server stopped:", err)
	}
}
```

Package `scoreboard` membutuhkan:

- `Player`, dengan field `Name` dan `Score`.
- `Board`, dengan `sync.Mutex`, nama file, dan slice berisi pemain.
- `Open(filename)`, yang mengembalikan `*Board` dan error.
- `byScore(a, b)`, fungsi bernama yang membandingkan dua pemain, untuk `slices.SortFunc`.
- `(b *Board) Players()`, yang mengembalikan salinan yang sudah diurutkan.
- `(b *Board) AddPlayer(name)` dan `(b *Board) AddPoints(name, points)`, yang mengembalikan error.
- `ErrUnknownPlayer` dan `ErrNotSaved`, dua error yang dicari oleh handler.

## Petunjuk

- Jawab dulu tiga pertanyaan dari Bab 30. Apa yang diketahui papan? Apa yang bisa dilakukannya? Apa yang harus tetap benar? Daftar ketiga sudah tertulis di atas.
- `byScore` mengembalikan `b.Score - a.Score` untuk yang tertinggi lebih dulu. Untuk skor yang sama, fungsi itu mengembalikan `strings.Compare(a.Name, b.Name)`, seperti di Bab 28.
- Urutkan salinannya. `Players` tidak boleh mengubah urutan slice milik papan demi satu halaman, dan salinan itu bisa dipakai sesudah kunci dilepas.
- Periksa nama kembar **di dalam** kunci. Kalau kamu memeriksa sebelum mengunci, dua request dengan nama yang sama bisa sama-sama lolos.
- Buat perubahan pada salinan, dengan `slices.Clone`, dan simpan salinan itu. Pertahankan hanya kalau penyimpanan berhasil. Fungsi pembantu bisa mengerjakan langkah-langkah terakhir ini
  untuk kedua metode. Fungsi pembantu yang butuh kunci tidak boleh mengambilnya sendiri, karena pemanggilnya sudah memegangnya. Katakan itu di komentarnya.
- Formulir di setiap baris mengirim nama pemain lewat input tersembunyi: `<input type="hidden" name="name" value="{{.Name}}">`. Nilai ini dikirim seperti nilai lainnya, dan pengunjung
  bisa mengubahnya, jadi `AddPoints` tetap memeriksa bahwa pemainnya ada.

Handler perlu memilih status untuk setiap jenis error, dan tidak bisa membandingkan teksnya. Jadi `scoreboard.go` menyimpan dua error tertentu dalam variabel, seperti yang dilakukan daftar
tugas di Bab 35 dengan `errNoTask`:

```go
var ErrUnknownPlayer = errors.New("There is no player with that name.")
var ErrNotSaved = errors.New("could not save")
```

`errors.Is(err, scoreboard.ErrUnknownPlayer)` lalu mengetahui yang mana. `ErrNotSaved` sebaiknya membawa alasannya juga. Itulah satu bagian baru, `%w` di `fmt.Errorf`:

```go
err := save(b.filename, updated)
if err != nil {
	return fmt.Errorf("%w: %v", ErrNotSaved, err)
}
```

`%w` bekerja seperti `%v`, dan juga memungkinkan `errors.Is` menemukan `ErrNotSaved` di dalam error baru itu. Kegagalan menyimpan yang sebenarnya mencetak ini di terminal, dan pengunjung
hanya mendapat pesan pendek dengan status 500:

    Save error: could not save: open scores.json.tmp: permission denied

Di Windows, akhir pesan itu berbeda susunan katanya.

## Tantangan lebih besar (opsional)

- **Hapus pemain.** Tambahkan `POST /players/remove`, dengan formulir kecil di setiap baris.
- **Halaman pemain.** Tambahkan `GET /players/{name}`, memakai `r.PathValue`, dan tautan dari papan. Untuk membuat tautan, tulis `<a href="/players/{{.Name}}">`, dan uji dengan nama yang
  memuat spasi.
- **Peringkat.** Tampilkan `1`, `2`, `3` di baris-barisnya. `{{range $i, $player := .Players}}` memberikan indeks, dan field di dalam struct bisa menyimpan peringkatnya.
- **Riwayat.** Beri setiap pemain daftar perubahan yang lalu, dan tampilkan di halaman pemain.

Tidak ada yang wajib supaya proyek ini selesai.

## Selesai?

Ketika pemain bisa ditambahkan dan skor bisa diubah, urutannya benar, input yang buruk mendapat pesan yang berguna dengan status yang tepat, dan papan bertahan setelah server dimulai ulang,
proyek ini selesai.

Begitu juga buku ini.

## Apa yang sudah kamu pelajari

Kamu mulai dengan daftar langkah di atas kertas. Sejak itu, kamu sudah mempelajari:

- Merencanakan program dan menelusurinya dengan tangan, sebelum dan sesudah menulisnya.
- Membaca pesan error, dan menuju baris yang disebutnya.
- Variabel, tipe, string, angka, dan membaca input.
- Keputusan dan perulangan, serta pola yang dibuat darinya.
- Fungsi yang mengembalikan nilai dan error, dan memeriksa setiap error.
- Slice, map, pengurutan, dan memecah program menjadi package.
- Struct, metode, pointer, komposisi, dan interface.
- Merancang tipe yang melindungi aturannya sendiri.
- Server: handler, rute, kode status, formulir, template, data yang disimpan, dan data bersama di bawah kunci.
- Bahwa input dari luar programmu tidak boleh dipercaya.

Program yang kamu tulis memang kecil, tetapi itu program sungguhan. Bagian-bagian yang sama menyusun program yang lebih besar.

## Apa selanjutnya

**Buat sesuatu milikmu sendiri.** Tidak ada yang mengajarkan sebanyak program yang kamu ingin ada, dan yang tidak direncanakan buku mana pun untukmu. Daftar buku yang sudah kamu baca, catatan
skor permainan bersama teman, atau kuis kecil semuanya cocok dengan apa yang kamu ketahui. Mulai dari yang kecil, dan ubah ketika sudah berjalan.

**Pelajari apa yang dibutuhkan server publik.** Semua yang ada di buku ini hanya mendengarkan di `localhost`, dan itu disengaja. Sebelum menaruh program di internet, bacalah topik-topik ini,
karena buku ini tidak membahasnya:

- HTTPS, yang melindungi request dalam perjalanannya melewati jaringan.
- Login dan kata sandi, dan cara menyimpannya dengan aman.
- Cross-site request forgery, ketika situs lain membuat browser pengunjung mengirim formulirmu.
- Batas ukuran dan jumlah request, serta timeout, yang tidak diatur oleh `http.ListenAndServe`.

**Pelajari bagian Go berikutnya.** Kira-kira dalam urutan ini:

- `go test`, untuk menulis pengujian fungsimu sendiri. Aturan di `scoreboard` adalah tempat yang baik untuk memulai.
- Goroutine dan channel, yaitu cara Go menjalankan banyak hal pada waktu yang sama. Kamu sudah melihat satu sisinya, karena `net/http` memakai goroutine untuk request-nya.
- Database, ketika file JSON tidak lagi cukup. Package `database/sql` ada di pustaka standar, meskipun driver database-nya tidak.

**Baca materi resminya.** Situs web Go di <https://go.dev/doc/> punya tur, tutorial, dan dokumentasi setiap package di pustaka standar. Kamu bisa membaca `net/http` di sana sekarang, dan sebagian
besar isinya akan masuk akal.

Inilah akhir buku ini.
