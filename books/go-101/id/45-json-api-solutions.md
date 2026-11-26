# 45. Membangun API JSON — Solusi PR

Solusinya ada di `exercises/45/homework/solutions/`. Soal 1 dan 2 berupa file tunggal, dijalankan dari `go-work`. Soal 3 dan
tantangannya berupa folder: `cd` ke foldernya, lalu pakai `go run .` atau `go test -v`.

## Soal 1 — API quote

**Soal.** Sajikan daftar quote yang tetap sebagai JSON, semuanya atau satu berdasarkan ID.

**Cara berpikir.** Tag-nya dulu, karena tag menentukan apa yang dilihat client. Lalu dua helper, disalin dari bab tadi,
bersama struct `errorReply` untuk `writeError`. Handler daftar cukup satu baris: slice-nya sudah menjadi jawabannya. Handler
satu quote punya tiga kemungkinan hasil yang sama dengan `handleGetItem`: ID yang buruk, quote yang tidak ada, atau
quote-nya. Tanpa store, mencari quote adalah loop pencarian dari Bab 20. Daftar quote-nya tidak pernah berubah,
jadi handler bisa membacanya tanpa mutex, seperti di Bab 44.

**Solusi yang dikerjakan.**

```go
type quote struct {
	ID     int    `json:"id"`
	Text   string `json:"text"`
	Author string `json:"author"`
}

type errorReply struct {
	Error string `json:"error"`
}

func handleListQuotes(w http.ResponseWriter, r *http.Request) {
	writeJSON(w, http.StatusOK, quotes)
}

func handleGetQuote(w http.ResponseWriter, r *http.Request) {
	id, err := strconv.Atoi(r.PathValue("id"))
	if err != nil {
		writeError(w, http.StatusBadRequest, "the id must be a whole number")
		return
	}

	for _, q := range quotes {
		if q.ID == id {
			writeJSON(w, http.StatusOK, q)
			return
		}
	}
	writeError(w, http.StatusNotFound, fmt.Sprintf("no quote has the id %d", id))
}
```

`writeJSON` dan `writeError` sama dengan yang di bab tadi, tanpa perubahan. Hasilnya:

    curl.exe -i http://localhost:8080/api/quotes/2
    HTTP/1.1 200 OK
    Content-Type: application/json

    {
      "id": 2,
      "text": "Errors are values.",
      "author": "Rob Pike"
    }

    curl.exe -i http://localhost:8080/api/quotes/9
    HTTP/1.1 404 Not Found
    Content-Type: application/json

    {
      "error": "no quote has the id 9"
    }

    curl.exe -i http://localhost:8080/api/quotes/abc
    HTTP/1.1 400 Bad Request
    Content-Type: application/json

    {
      "error": "the id must be a whole number"
    }

`return` di dalam loop itu penting. Tanpanya, handler berlanjut setelah loop dan menulis 404 setelah quote-nya.
Go lalu mencetak `superfluous response.WriteHeader call` di terminal, seperti di Bab 41.

**Kesalahan umum.**

- Tag dengan spasi, seperti `json: "text"`. Go tidak protes, tag-nya diabaikan, dan JSON-nya menulis `"Text"`.
- Menulis jawaban tidak-ditemukan di dalam loop, di sebuah `else`. Maka quote pertama yang tidak cocok langsung
  mengirim 404, dan loop tidak pernah sampai ke quote yang benar.
- Mengirim error dengan `http.Error`. Itu berjalan, tetapi body-nya teks biasa, dan client yang mengharapkan JSON tidak bisa
  membacanya. Di API, setiap jawaban sebaiknya JSON.

## Soal 2 — API suhu

**Soal.** Konversi suhu yang dikirim sebagai JSON, dan tolak input yang buruk dengan pesan yang jelas.

**Cara berpikir.** Dua struct: satu untuk request dan satu untuk jawaban. Bagian yang licin adalah `celsius` yang tidak ada.
Dengan field `float64` biasa, `{}` ter-decode menjadi `0`, dan server dengan senang hati menjawab 32 °F. Field pointer dimulai
sebagai `nil`, dan decoder hanya mengisinya kalau field-nya ada. Jadi `nil` berarti tidak ada, dan `0` berarti nol yang
sungguhan. Setelah itu, handler-nya punya langkah yang sama dengan `handleCreateItem`: decode, periksa, jawab. Pembulatan ke
satu angka desimal adalah `math.Round(x*10) / 10` dari Bab 13.

**Solusi yang dikerjakan.**

```go
const maxBodyBytes = 1024
const absoluteZero = -273.15

// convertRequest uses a pointer, so that a missing celsius is nil and not 0.
type convertRequest struct {
	Celsius *float64 `json:"celsius"`
}

type convertReply struct {
	Celsius    float64 `json:"celsius"`
	Fahrenheit float64 `json:"fahrenheit"`
}

func handleConvert(w http.ResponseWriter, r *http.Request) {
	var input convertRequest
	err := readJSON(w, r, &input)
	if err != nil {
		writeError(w, http.StatusBadRequest, "invalid JSON: "+err.Error())
		return
	}
	if input.Celsius == nil {
		writeError(w, http.StatusBadRequest, "celsius is missing")
		return
	}

	celsius := *input.Celsius
	if celsius < absoluteZero {
		writeError(w, http.StatusBadRequest, "celsius cannot be below -273.15")
		return
	}

	fahrenheit := celsius*9/5 + 32
	fahrenheit = math.Round(fahrenheit*10) / 10
	writeJSON(w, http.StatusOK, convertReply{Celsius: celsius, Fahrenheit: fahrenheit})
}
```

`readJSON`, `writeJSON`, dan `writeError` sama dengan yang di bab tadi, dengan batas yang lebih kecil. Untuk mencobanya dengan
`curl.exe`, taruh setiap body di sebuah file, seperti di bab tadi, dan kirim dengan `-d "@file"`. Jawabannya:

| Body | Status | Jawaban |
|------|--------|---------|
| `{"celsius": 21.5}` | 200 | `{"celsius": 21.5, "fahrenheit": 70.7}` |
| `{"celsius": 0}` | 200 | `{"celsius": 0, "fahrenheit": 32}` |
| `{"celsius": -40}` | 200 | `{"celsius": -40, "fahrenheit": -40}` |
| `{}` | 400 | `celsius is missing` |
| `{"celsius": -300}` | 400 | `celsius cannot be below -273.15` |
| `{"celsius": 20, "kelvin": 293}` | 400 | `invalid JSON: json: unknown field "kelvin"` |

Di output yang sebenarnya, jawabannya diberi indentasi. JSON menulis `32.0` sebagai `32`: di JSON, angka ya angka saja. PR
bab berikutnya menulis client Go untuk server ini.

**Kesalahan umum.**

- Field `float64` biasa. `{}` memberikan 32 °F, dengan status 200, dan client tidak pernah tahu bahwa dia lupa mengirim suhunya.
- Membaca `*input.Celsius` sebelum memeriksa `nil`. Body `{}` lalu membuat handler crash dengan `invalid memory address or nil
  pointer dereference`. Package `net/http` menangkap crash itu dan menutup koneksinya, jadi client sama sekali tidak mendapat
  jawaban.
- Membulatkan dengan `float64(int(x*10)) / 10`. Cara itu memotong, bukan membulatkan, dan salah arah untuk angka negatif.

## Soal 3 — Mengetes API penghitung

**Soal.** Tulis test untuk server yang sudah selesai dengan `httptest`.

**Cara berpikir.** Helper `send` sudah diberikan, jadi setiap test adalah: reset penghitung, kirim request, periksa apa yang
kembali. Setiap jawaban berbentuk `{"value": N}`, jadi helper kedua yang men-decode-nya menghemat lima baris yang sama di
setiap test. Bandingkan angka hasil decode, bukan teksnya: server memberi indentasi pada JSON-nya, dan test yang membandingkan
string akan rusak ketika spasinya berubah. Untuk input yang buruk, pakai tabel dengan satu baris per body, seperti di bab tadi.
Setiap subtest me-reset penghitung, supaya satu baris tidak memengaruhi baris berikutnya.

**Solusi yang dikerjakan.**

```go
// readValue decodes a {"value": N} body, and stops the test if it cannot.
func readValue(t *testing.T, response *httptest.ResponseRecorder) int {
	t.Helper()
	var reply valueReply
	err := json.Unmarshal(response.Body.Bytes(), &reply)
	if err != nil {
		t.Fatalf("the body %q is not a value: %v", response.Body, err)
	}
	return reply.Value
}

func TestGetStartsAtZero(t *testing.T) {
	count = &counter{}

	response := send("GET", "/api/counter", "")

	if response.Code != http.StatusOK {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusOK)
	}
	if got := response.Header().Get("Content-Type"); got != "application/json" {
		t.Errorf("Content-Type = %q, want application/json", got)
	}
	if got := readValue(t, response); got != 0 {
		t.Errorf("value = %d, want 0", got)
	}
}

func TestAddThenGet(t *testing.T) {
	count = &counter{}

	response := send("POST", "/api/counter/add", `{"by": 5}`)
	if response.Code != http.StatusOK {
		t.Fatalf("first add: status = %d, want %d", response.Code, http.StatusOK)
	}
	if got := readValue(t, response); got != 5 {
		t.Errorf("first add: value = %d, want 5", got)
	}

	send("POST", "/api/counter/add", `{"by": 3}`)

	response = send("GET", "/api/counter", "")
	if got := readValue(t, response); got != 8 {
		t.Errorf("value = %d, want 8", got)
	}
}

func TestAddRejectsBadInput(t *testing.T) {
	tests := []struct {
		name string
		body string
	}{
		{"not JSON", `hello`},
		{"unknown field", `{"by": 5, "times": 2}`},
		{"zero", `{"by": 0}`},
		{"too big", `{"by": 101}`},
		{"text", `{"by": "five"}`},
		{"empty body", ``},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			count = &counter{}

			response := send("POST", "/api/counter/add", test.body)
			if response.Code != http.StatusBadRequest {
				t.Errorf("status = %d, want %d", response.Code, http.StatusBadRequest)
			}
			if count.Value() != 0 {
				t.Errorf("the counter changed to %d", count.Value())
			}
		})
	}
}
```

`go test -v` diakhiri dengan:

    PASS
    ok      countertest     0.180s

**`t.Helper()`** menandai `readValue` sebagai helper. Ketika `t.Fatalf`-nya gagal, Go melaporkan baris di test yang memanggil
`readValue`, bukan baris di dalam helper, dan baris itulah yang ingin kamu lihat.

Untuk memastikan test-nya benar-benar mengetes sesuatu, rusak server-nya: ubah `by < 1` menjadi `by < 0` di `handleAdd`.
Subtest `zero` sekarang harus gagal.

**Kesalahan umum.**

- Tidak me-reset `count` di awal setiap test. `TestAddThenGet` lalu bergantung pada apa yang ditambahkan test sebelumnya,
  dan hasilnya berubah kalau kamu menjalankannya sendirian dengan `go test -run TestAddThenGet`.
- Membandingkan body dengan `{"value":8}`. Server memberi indentasi pada JSON-nya, jadi teksnya berbeda dan test gagal,
  padahal server-nya benar.
- Hanya memeriksa status untuk input yang buruk. Penghitungnya bisa saja tetap berubah, dan justru bug itulah yang paling
  penting.

## Tantangan — Mengubah item

**Soal.** Tambahkan `PUT /api/items/{id}` ke API item, dengan method store, handler, dan test.

**Cara berpikir.** Mulai dari bawah, di store, seperti saran starter-nya. `Update` adalah `Delete` dengan perubahan yang
berbeda: cari indeksnya, buat salinan, ubah salinannya, simpan, dan baru setelah itu ganti daftar di memori. Mengubah
`s.items` sebelum menyimpan akan membuat memori dan file tidak cocok kalau penyimpanan gagal. Handler-nya menggabungkan dua
handler yang sudah kamu punya: dia membaca ID seperti `handleGetItem`, dan membaca serta memeriksa body seperti
`handleCreateItem`. Baca ID-nya dulu, supaya ID yang buruk ditolak sebelum body dibaca. Jawabannya 200, bukan 201, karena
tidak ada yang baru dibuat.

**Solusi yang dikerjakan.** Di `store.go`:

```go
func (s *itemStore) Update(id int, name string, quantity int) (item, error) {
	s.mu.Lock()
	defer s.mu.Unlock()

	index := -1
	for i, it := range s.items {
		if it.ID == id {
			index = i
		}
	}
	if index == -1 {
		return item{}, errNotFound
	}

	updated := slices.Clone(s.items)
	updated[index].Name = name
	updated[index].Quantity = quantity

	err := s.save(updated, s.nextID)
	if err != nil {
		return item{}, err
	}
	s.items = updated
	return updated[index], nil
}
```

Di `main.go`:

```go
func handleUpdateItem(w http.ResponseWriter, r *http.Request) {
	id, ok := readID(w, r)
	if !ok {
		return
	}

	var input itemInput
	err := readJSON(w, r, &input)
	var tooBig *http.MaxBytesError
	if errors.As(err, &tooBig) {
		writeError(w, http.StatusRequestEntityTooLarge,
			fmt.Sprintf("the body can be at most %d bytes", tooBig.Limit))
		return
	}
	if err != nil {
		writeError(w, http.StatusBadRequest, "invalid JSON: "+err.Error())
		return
	}

	input.Name = strings.TrimSpace(input.Name)
	err = checkInput(input)
	if err != nil {
		writeError(w, http.StatusBadRequest, err.Error())
		return
	}

	updated, err := store.Update(id, input.Name, input.Quantity)
	if errors.Is(err, errNotFound) {
		writeError(w, http.StatusNotFound, fmt.Sprintf("no item has the id %d", id))
		return
	}
	if err != nil {
		fmt.Println("Save error:", err)
		writeError(w, http.StatusInternalServerError, "the item could not be saved")
		return
	}
	writeJSON(w, http.StatusOK, updated)
}
```

Di `main_test.go`, satu test untuk keberhasilan, dan satu tabel untuk cara-cara gagalnya. Setiap baris dimulai dengan satu
item, mengirim `PUT` yang buruk, dan memeriksa bahwa item itu tidak berubah:

```go
func TestUpdate(t *testing.T) {
	useTempStore(t)
	send("POST", "/api/items", `{"name": "Rice", "quantity": 2}`)

	response := send("PUT", "/api/items/1", `{"name": "Brown rice", "quantity": 5}`)
	if response.Code != http.StatusOK {
		t.Fatalf("PUT status = %d, want %d; body %s", response.Code, http.StatusOK, response.Body)
	}

	got, err := store.Get(1)
	if err != nil {
		t.Fatalf("Get: %v", err)
	}
	want := item{ID: 1, Name: "Brown rice", Quantity: 5}
	if got != want {
		t.Errorf("after PUT, item = %+v, want %+v", got, want)
	}
}

func TestUpdateRejects(t *testing.T) {
	tests := []struct {
		name   string
		target string
		body   string
		want   int
	}{
		{"no such item", "/api/items/9", `{"name": "Tea", "quantity": 1}`, http.StatusNotFound},
		{"bad id", "/api/items/abc", `{"name": "Tea", "quantity": 1}`, http.StatusBadRequest},
		{"empty name", "/api/items/1", `{"name": "", "quantity": 1}`, http.StatusBadRequest},
		{"unknown field", "/api/items/1", `{"name": "Tea", "quantity": 1, "id": 5}`, http.StatusBadRequest},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			useTempStore(t)
			send("POST", "/api/items", `{"name": "Rice", "quantity": 2}`)

			response := send("PUT", test.target, test.body)
			if response.Code != test.want {
				t.Errorf("status = %d, want %d; body %s", response.Code, test.want, response.Body)
			}
			got, err := store.Get(1)
			if err != nil || got.Name != "Rice" {
				t.Errorf("the item changed to %+v", got)
			}
		})
	}
}
```

`TestUpdate` memeriksa store-nya, bukan hanya jawabannya: handler bisa saja mengirim JSON yang benar tanpa menyimpan apa pun.
Baris `unknown field` menunjukkan bahwa client tidak bisa mengubah ID dengan mengirimnya, karena `itemInput` tidak punya field
`ID`.

**Kesalahan umum.**

- Mengubah item di dalam loop `for _, it := range s.items` dengan `it.Name = name`. `it` adalah salinan, seperti di Bab
  22, jadi daftarnya tidak berubah, dan jawabannya masih menampilkan nama lama.
- Mengubah `s.items` langsung lalu menyimpan sesudahnya. Kalau penyimpanan gagal, client mendapat 500, tetapi perubahannya tetap
  ada di memori, dan `GET` berikutnya menampilkannya.
- Lupa menambah route-nya. Handler-nya bisa dikompilasi, tetapi setiap `PUT` mendapat 405 dari router.
- Menjawab 201 Created. Tidak ada yang dibuat, jadi kode yang benar adalah 200.

## Selesai?

Sekarang kamu bisa membangun API JSON: struct dengan tag, decode yang ketat, route berdasarkan method dan path, status code yang
tepat, dan test yang tidak butuh server yang berjalan. Bab berikutnya, [Bab 46 — Memanggil API](46-calling-an-api.html), menulis
program Go yang berbicara dengannya.
