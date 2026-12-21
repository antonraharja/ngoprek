# 45b. Men-test handler — Solusi PR

Solusinya ada di `exercises/45/homework/solutions/`. Masing-masing berupa folder: `cd` ke foldernya,
lalu pakai `go run .` atau `go test -v`.

## Soal 1 — Men-test API penghitung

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

`go test -v` diakhiri dengan baris-baris ini.

Output:

    PASS
    ok      countertest     0.180s

**`t.Helper()`** menandai `readValue` sebagai helper. Ketika `t.Fatalf`-nya gagal, Go melaporkan baris di test yang memanggil
`readValue`, bukan baris di dalam helper, dan baris itulah yang ingin kamu lihat.

Untuk memastikan test-nya benar-benar men-test sesuatu, rusak server-nya: ubah `input.By < 1` menjadi `input.By < 0` di `handleAdd`.
Subtest `zero` sekarang harus gagal.

**Kesalahan umum.**

- Tidak me-reset `count` di awal setiap test. `TestAddThenGet` lalu bergantung pada apa yang ditambahkan test sebelumnya,
  dan hasilnya berubah kalau kamu menjalankannya sendirian dengan `go test -run TestAddThenGet`.
- Membandingkan body dengan `{"value":8}`. Server memberi indentasi pada JSON-nya, jadi teksnya berbeda dan test gagal,
  padahal server-nya benar.
- Hanya memeriksa status untuk input yang buruk. Penghitungnya bisa saja tetap berubah, dan justru bug itulah yang paling
  penting.

## Soal 2 — Men-test API sapaan

**Soal.** Test server yang sudah selesai: jawaban yang baik, jawaban error, dan method yang tidak
dimiliki route mana pun.

**Cara berpikir.** Helper `send` sudah diberikan, jadi setiap test adalah: kirim satu request, lalu
periksa yang kembali. Untuk jawaban yang baik, periksa status dulu, dan berhenti dengan `t.Fatalf`
kalau salah, karena body dari request yang gagal bukan sapaan. Lalu decode body-nya ke
`greetingReply` dan bandingkan field-nya. Dua nama dengan langkah yang sama menjadi tabel. Jawaban
error di-decode dengan cara yang sama, ke `errorReply`. Status 405 datang dari router, bukan dari
handler-mu, jadi itu memeriksa bahwa route-nya ditulis dengan `GET`. Body-nya teks biasa, jadi test
hanya memeriksa status dan header `Allow`. Header itu berisi `GET, HEAD`: route `GET` juga menjawab
`HEAD`. `strings.Contains` memeriksa `GET` tanpa bergantung pada sisanya.

**Solusi yang dikerjakan.**

```go
func TestGreet(t *testing.T) {
	tests := []struct {
		name   string
		target string
		want   string
	}{
		{"one word", "/api/greet/Ada", "Hello, Ada!"},
		{"with a space", "/api/greet/Ada%20Lovelace", "Hello, Ada Lovelace!"},
	}

	for _, test := range tests {
		t.Run(test.name, func(t *testing.T) {
			response := send("GET", test.target, "")
			if response.Code != http.StatusOK {
				t.Fatalf("status = %d, want %d", response.Code, http.StatusOK)
			}

			var reply greetingReply
			err := json.Unmarshal(response.Body.Bytes(), &reply)
			if err != nil {
				t.Fatalf("the body %q is not a greeting: %v", response.Body, err)
			}
			if reply.Greeting != test.want {
				t.Errorf("greeting = %q, want %q", reply.Greeting, test.want)
			}
		})
	}
}

func TestGreetTooLong(t *testing.T) {
	response := send("GET", "/api/greet/"+strings.Repeat("a", 21), "")
	if response.Code != http.StatusBadRequest {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusBadRequest)
	}

	var reply errorReply
	err := json.Unmarshal(response.Body.Bytes(), &reply)
	if err != nil {
		t.Fatalf("the body %q is not an error reply: %v", response.Body, err)
	}
	want := "the name can be at most 20 characters"
	if reply.Error != want {
		t.Errorf("error = %q, want %q", reply.Error, want)
	}
}

func TestWrongMethod(t *testing.T) {
	response := send("POST", "/api/greet/Ada", "")
	if response.Code != http.StatusMethodNotAllowed {
		t.Fatalf("status = %d, want %d", response.Code, http.StatusMethodNotAllowed)
	}
	if got := response.Header().Get("Allow"); !strings.Contains(got, "GET") {
		t.Errorf("Allow = %q, want it to list GET", got)
	}
}
```

`go test -v` memberikan ini.

Output:

    === RUN   TestGreet
    === RUN   TestGreet/one_word
    === RUN   TestGreet/with_a_space
    --- PASS: TestGreet (0.00s)
        --- PASS: TestGreet/one_word (0.00s)
        --- PASS: TestGreet/with_a_space (0.00s)
    === RUN   TestGreetTooLong
    --- PASS: TestGreetTooLong (0.00s)
    === RUN   TestWrongMethod
    --- PASS: TestWrongMethod (0.00s)
    PASS
    ok      greetingtest    0.002s

Waktu di baris terakhir berbeda di setiap jalannya.

**Kesalahan umum.**

- Menulis target-nya sebagai `"/api/greet/Ada Lovelace"`. Baris request tidak bisa memuat spasi,
  dan `httptest.NewRequest` menghentikan test dengan
  `panic: invalid NewRequest arguments; malformed HTTP version "Lovelace HTTP/1.0"`.
- Memeriksa `Allow` dengan `==` dan `"GET"`. Header-nya `GET, HEAD`, jadi test-nya gagal, padahal
  server-nya benar.
- Membandingkan body dengan string seperti `{"greeting":"Hello, Ada!"}`. Server memberi indentasi
  pada JSON-nya, jadi teksnya berbeda. Decode body-nya dan bandingkan field-nya.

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

Sekarang kamu bisa membangun API JSON: struct dengan tag, decode yang ketat, route berdasarkan method
dan path, status code yang tepat, dan test yang tidak butuh server yang berjalan. Bab berikutnya,
[Bab 46 — Memanggil API](46-calling-an-api.html), menulis program Go yang berbicara dengannya.
