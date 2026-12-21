# Mini-proyek Bagian 9: Papan Skor Web

Ini proyek terakhir di Bagian 9. Proyek ini memakai sedikit dari semuanya: tipe yang menjaga aturannya seperti di Bab 30, error seperti di Bab 21a, pengurutan dengan fungsi bernama
seperti di Bab 28, error yang dibungkus seperti di Bab 33, form seperti di Bab 42, template seperti di Bab 43, serta JSON dan mutex seperti di Bab 44. Tabel HTML dan field form tersembunyi ada di Bab 41
dan 42.

## Apa yang harus dibuat

Server di `http://localhost:8080` yang menyimpan papan berisi pemain dan skornya:

| Route | Yang dilakukan |
|------|----------------|
| `GET /` | Menampilkan papan, skor tertinggi lebih dulu, dengan form-nya. |
| `POST /players` | Menambah pemain dengan skor 0, dari nilai form `name`. |
| `POST /points` | Mengubah skor pemain, dari nilai form `name` dan `points`. |

Aturan yang harus selalu benar:

- Nama tidak kosong dan paling banyak 30 karakter, dan tidak ada dua pemain dengan nama yang sama.
- Skor selalu dari 0 sampai 1000000.
- Satu perubahan dari -1000 sampai 1000, dan bukan 0.
- Skor yang sama ditampilkan menurut urutan nama.

Ketika form berhasil, jawabannya status 303 dan redirect ke `/`. Ketika melanggar aturan, papan ditampilkan lagi dengan pesan, dan dengan status 400. Pemain yang tidak dikenal
mendapat status 404. Penyimpanan yang gagal mendapat status 500, dan papan tetap seperti semula.

Dari jalan yang sebenarnya, dengan tiga pemain, inilah nama dan skor di halaman.

Output:

    <td>Ada</td>
    <td>90</td>
    <td>Arif</td>
    <td>40</td>
    <td>Keiko</td>
    <td>40</td>

Response-nya:

Windows:

```bash
curl.exe -i -d "name=Keiko" http://localhost:8080/players
```

Ubuntu:

```bash
curl -i -d "name=Keiko" http://localhost:8080/players
```

Output:

    HTTP/1.1 400 Bad Request
    <p class="error">Keiko is already on the board.</p>

Windows:

```bash
curl.exe -i -d "name=Keiko&points=abc" http://localhost:8080/points
```

Ubuntu:

```bash
curl -i -d "name=Keiko&points=abc" http://localhost:8080/points
```

Output:

    HTTP/1.1 400 Bad Request
    <p class="error">Points must be a whole number.</p>

Windows:

```bash
curl.exe -i -d "name=Keiko&points=5000" http://localhost:8080/points
```

Ubuntu:

```bash
curl -i -d "name=Keiko&points=5000" http://localhost:8080/points
```

Output:

    HTTP/1.1 400 Bad Request
    <p class="error">Points must be from -1000 to 1000, and not 0.</p>

Windows:

```bash
curl.exe -i -d "name=Keiko&points=-50" http://localhost:8080/points
```

Ubuntu:

```bash
curl -i -d "name=Keiko&points=-50" http://localhost:8080/points
```

Output:

    HTTP/1.1 400 Bad Request
    <p class="error">Keiko has 40 points, so cannot lose 50.</p>

Windows:

```bash
curl.exe -i -d "name=Nobody&points=5" http://localhost:8080/points
```

Ubuntu:

```bash
curl -i -d "name=Nobody&points=5" http://localhost:8080/points
```

Output:

    HTTP/1.1 404 Not Found
    <p class="error">There is no player with that name.</p>

Windows:

```bash
curl.exe -i -d "name=Keiko&points=-10" http://localhost:8080/points
```

Ubuntu:

```bash
curl -i -d "name=Keiko&points=-10" http://localhost:8080/points
```

Output:

    HTTP/1.1 303 See Other
    Location: /

Nama seperti `<i>x</i>` ditampilkan sebagai teks.

Output:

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

```bash
cd projects/web-scoreboard/starter
go run .
```

Untuk menjalankan versi yang sudah selesai:

```bash
cd projects/web-scoreboard/finished
go run .
```

Untuk kembali ke folder `Go`-mu sesudahnya:

```bash
cd ../../..
```

Program ini membaca `templates/board.html`, serta membaca dan menulis `scores.json`, keduanya relatif terhadap folder tempat dia berjalan. File data muncul di sebelah `main.go` saat
pemain pertama ditambahkan. Hapus untuk memulai dengan papan kosong.

Starter bisa langsung dijalankan. `main.go` sudah selesai. Halamannya menampilkan form dan baris `TODO`, dan setiap form mendapat status 400 dengan baris seperti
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
		showBoard(w, http.StatusNotFound, "There is no player with that name.")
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
- Urutkan salinannya. `Players` tidak boleh mengubah urutan slice milik papan demi satu halaman, dan salinan itu bisa dipakai sesudah lock dilepas.
- Periksa nama kembar **di dalam** lock. Kalau kamu memeriksa sebelum me-lock, dua request dengan nama yang sama bisa sama-sama lolos.
- Buat perubahan pada salinan, dengan `slices.Clone`, dan simpan salinan itu. Pertahankan hanya kalau penyimpanan berhasil. Fungsi pembantu bisa mengerjakan langkah-langkah terakhir ini
  untuk kedua method. Fungsi pembantu yang butuh lock tidak boleh mengambilnya sendiri, karena pemanggilnya sudah memegangnya. Katakan itu di komentarnya.
- Form di setiap baris mengirim nama pemain lewat input tersembunyi: `<input type="hidden" name="name" value="{{.Name}}">`. Nilai ini dikirim seperti nilai lainnya, dan pengunjung
  bisa mengubahnya, jadi `AddPoints` tetap memeriksa bahwa pemainnya ada.

Handler perlu memilih status untuk setiap jenis error, dan tidak bisa membandingkan teksnya. Jadi `scoreboard.go` menyimpan dua error sentinel, seperti di Bab 33 dan seperti yang dilakukan
daftar tugas di Bab 44 dengan `errNoTask`:

```go
var ErrUnknownPlayer = errors.New("unknown player")
var ErrNotSaved = errors.New("could not save")
```

`errors.Is(err, scoreboard.ErrUnknownPlayer)` lalu mengetahui yang mana. Teksnya untuk programmer, seperti kata Bab 33, jadi handler menampilkan pesannya sendiri kepada pengunjung untuk
masing-masing. Error lainnya, seperti `Please enter a name.`, ditulis untuk pengunjung dan ditampilkan apa adanya. Karena itu error tersebut diawali huruf kapital dan diakhiri titik, tidak seperti aturan di Bab 33. `ErrNotSaved` sebaiknya membawa alasannya juga, jadi bungkus dengan `%w`:

```go
err := save(b.filename, updated)
if err != nil {
	return fmt.Errorf("%w: %v", ErrNotSaved, err)
}
```

`errors.Is` tetap menemukan `ErrNotSaved` di dalam error baru itu. Kegagalan menyimpan yang sebenarnya mencetak ini di terminal, dan pengunjung
hanya mendapat pesan pendek dengan status 500.

Output:

    Save error: could not save: open scores.json.tmp: Access is denied.

Di Ubuntu, pesan itu diakhiri dengan `permission denied`.

## Tantangan lebih besar (opsional)

- **Hapus pemain.** Tambahkan `POST /players/remove`, dengan form kecil di setiap baris.
- **Halaman pemain.** Tambahkan `GET /players/{name}`, memakai `r.PathValue`, dan tautan dari papan. Untuk membuat tautan, tulis `<a href="/players/{{.Name}}">`, dan coba test dengan nama yang
  memuat spasi.
- **Peringkat.** Tampilkan `1`, `2`, `3` di baris-barisnya. `{{range $i, $player := .Players}}` memberikan indeks,
  dihitung dari 0, seperti di "Indeks di dalam range" di Bab 43. Template tidak bisa menambahkan 1 ke indeks itu,
  jadi beri `Player` field `Rank` dan isi di Go sebelum `Execute`.
- **Riwayat.** Beri setiap pemain daftar perubahan yang lalu, dan tampilkan di halaman pemain.
- **Testing.** Tulis `scoreboard/scoreboard_test.go`, seperti di Bab 34 dan 34a, dengan test berbentuk tabel untuk `AddPoints` dan file papan di `t.TempDir()`.

Tidak ada yang wajib supaya proyek ini selesai.

## Selesai?

Ketika pemain bisa ditambahkan dan skor bisa diubah, urutannya benar, input yang buruk mendapat pesan yang berguna dengan status yang tepat, dan papan bertahan setelah server dimulai ulang,
Bagian 9 selesai. Lanjut ke [Bab 45 — JSON masuk dan keluar](45-json-api.html), awal dari Bagian 10.
