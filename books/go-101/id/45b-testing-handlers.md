# 45b. Men-test handler

Bab 45a membangun API item dan mencobanya dengan curl, satu request demi satu request. Halaman ini
men-test handler yang sama dengan `go test`, tanpa server yang berjalan dan tanpa jaringan:
`net/http/httptest` membuat request-nya dan menyimpan jawabannya, dan test-nya memeriksa status,
header, dan JSON-nya.

## Men-test handler dengan httptest

Mencoba setiap route dengan curl setelah setiap perubahan lama-lama membosankan. Bab 34 men-test fungsi dengan `go test`.
Handler juga fungsi, tetapi butuh `http.ResponseWriter` dan `*http.Request`. Package **`net/http/httptest`** membuat keduanya,
tanpa server dan tanpa jaringan. Ini bagian atas `exercises/45/03-items-api/main_test.go`:

```go
// useTempStore gives the handlers an empty store in a temporary folder.
func useTempStore(t *testing.T) {
	s, err := openItemStore(filepath.Join(t.TempDir(), "items.json"))
	if err != nil {
		t.Fatalf("openItemStore: %v", err)
	}
	store = s
}

// send runs one request through the routes and returns what was written.
func send(method string, target string, body string) *httptest.ResponseRecorder {
	request := httptest.NewRequest(method, target, strings.NewReader(body))
	recorder := httptest.NewRecorder()
	routes().ServeHTTP(recorder, request)
	return recorder
}
```

- **`httptest.NewRequest`** membuat request, seolah-olah client mengirimnya. Body-nya berupa reader, jadi `strings.NewReader`
  mengubah string menjadi reader.
- **`httptest.NewRecorder`** membuat `ResponseWriter` yang tidak menulis apa pun ke jaringan. Dia menyimpan apa yang ditulis
  handler: `Code` berisi status, `Header()` berisi header, dan `Body` berisi body.
- **`routes().ServeHTTP(recorder, request)`** memberikan request ke router, yang memilih handler dari method dan path, persis
  seperti server sungguhan. Pola yang salah juga tertangkap oleh test.
- **`useTempStore`** mengarahkan `store` tingkat package ke store baru yang kosong di `t.TempDir()`, dari Bab 34a. Setiap test
  dimulai tanpa item, dan `items.json` yang asli tidak pernah disentuh.

Dengan kedua helper itu, sebuah test terbaca seperti percakapan:

```go
func TestCreateThenGet(t *testing.T) {
	useTempStore(t)

	response := send("POST", "/api/items", `{"name": " Rice ", "quantity": 2}`)
	if response.Code != http.StatusCreated {
		t.Fatalf("POST status = %d, want %d; body %s", response.Code, http.StatusCreated, response.Body)
	}
	if got := response.Header().Get("Location"); got != "/api/items/1" {
		t.Errorf("Location = %q, want /api/items/1", got)
	}

	response = send("GET", "/api/items/1", "")
	if response.Code != http.StatusOK {
		t.Fatalf("GET status = %d, want %d", response.Code, http.StatusOK)
	}
	var got item
	err := json.Unmarshal(response.Body.Bytes(), &got)
	if err != nil {
		t.Fatalf("body is not an item: %v", err)
	}
	want := item{ID: 1, Name: "Rice", Quantity: 2}
	if got != want {
		t.Errorf("got %+v, want %+v", got, want)
	}
}
```

Test ini men-decode jawaban ke sebuah `item` dan membandingkan struct, bukan membandingkan teks. Dengan begitu, perubahan spasi
atau urutan field tidak merusaknya. Dua struct bisa dibandingkan dengan `==` kalau semua field-nya bisa. Nama `" Rice "` sengaja
diberi spasi: test ini juga memeriksa bahwa handler memangkasnya.

Input yang buruk di-test dengan table-driven test, dengan satu subtest per body, seperti di Bab 34:

```go
tests := []struct {
	name string
	body string
	want int
}{
	{"not JSON", `hello`, http.StatusBadRequest},
	{"unknown field", `{"name": "Rice", "quantity": 2, "colour": "white"}`, http.StatusBadRequest},
	{"empty name", `{"name": "  ", "quantity": 2}`, http.StatusBadRequest},
	{"no quantity", `{"name": "Rice"}`, http.StatusBadRequest},
	{"two objects", `{"name": "Rice", "quantity": 2} {}`, http.StatusBadRequest},
	{"too big", `{"name": "` + strings.Repeat("a", 5000) + `"}`, http.StatusRequestEntityTooLarge},
}
```

Setiap subtest mengirim body-nya, memeriksa statusnya, dan memeriksa bahwa `store.All()` masih kosong: request yang buruk tidak
boleh menambah apa pun. Test lainnya memeriksa daftar kosong, ID yang buruk dan yang tidak ada, menghapus dua kali, dan bahwa
item bertahan ketika file dibuka untuk kedua kalinya.

Jalankan dari folder server:

```bash
cd exercises/45/03-items-api
go test -v
```

Output-nya dimulai seperti ini, dan diakhiri dengan baris yang penting.

Output:

    === RUN   TestListEmpty
    --- PASS: TestListEmpty (0.00s)
    === RUN   TestCreateThenGet
    --- PASS: TestCreateThenGet (0.00s)
    === RUN   TestCreateRejectsBadInput
    === RUN   TestCreateRejectsBadInput/not_JSON
    ...
    PASS
    ok      itemsapi        0.215s

Waktunya berbeda dari satu kali jalan ke kali berikutnya. Go menulis spasi di nama subtest sebagai `_`.

Semua test ini mengganti `store` tingkat package, dan itu tidak masalah karena test berjalan satu per satu. Test yang memanggil
`t.Parallel()` tidak bisa berbagi seperti ini. Untuk server kecil, satu variabel tingkat package yang disiapkan oleh `main`
sudah cukup.

::: try-this
Rusak server dengan sengaja: di `handleCreateItem`, ubah `http.StatusCreated` menjadi `http.StatusOK`, lalu jalankan `go test`.
Kemudian ubah route `"DELETE /api/items/{id}"` menjadi `"DELETE /api/item/{id}"`. Test mana yang gagal, dan apa katanya?
Kembalikan keduanya.
:::

## PR

Starter PR ada di `exercises/45/homework/`. Masing-masing berupa folder dengan `go.mod` sendiri,
jadi `cd` ke foldernya dan pakai `go run .` dan `go test -v`. Setiap starter bisa langsung
dijalankan: test-nya dilewati sampai kamu menulisnya.

::: homework
### Soal 1 — Men-test API penghitung

Buka folder `exercises/45/homework/03-test-counter`. Server-nya sudah selesai. Di `main_test.go`,
tulis tiga test: penghitung dimulai dari 0, menambah 5 lalu 3 memberikan 8, dan sebuah tabel body
buruk yang masing-masing mendapat status 400 dan membiarkan penghitung tetap 0.

### Soal 2 — Men-test API sapaan

Buka folder `exercises/45/homework/07-test-greeting`. Server-nya sudah selesai:
`GET /api/greet/{name}` menjawab dengan `{"greeting": "Hello, Ada!"}`, atau dengan 400 untuk nama
yang lebih dari 20 karakter. Di `main_test.go`, tulis tiga test. `TestGreet` berupa tabel dengan
`Ada` dan `Ada Lovelace`. Spasi tidak bisa ditulis di path request, jadi target-nya
`/api/greet/Ada%20Lovelace`, dan handler-nya menerima nama itu dengan spasinya.
`TestGreetTooLong` men-decode jawaban error dan memeriksa pesannya. `TestWrongMethod` mengirim
`POST`, lalu memeriksa status 405 dan bahwa header `Allow` mencantumkan `GET`.

### Tantangan — Mengubah item

Buka folder `exercises/45/homework/04-update-items`, salinan API dari Bab 45a. Tambahkan
`PUT /api/items/{id}`, yang mengganti nama dan jumlah sebuah item. Body-nya sama seperti untuk
`POST`, dan diperiksa dengan cara yang sama. Jawab dengan 200 dan item yang sudah diubah, 400 untuk
ID atau body yang buruk, dan 404 untuk ID yang tidak punya item. Tulis method `Update` milik store,
lalu handler-nya, lalu `TestUpdate`.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](45b-testing-handlers-solutions.html).

Itulah akhir Bab 45. Bab berikutnya, [Bab 46](46-calling-an-api.html), menulis program Go yang
memanggil API ini.
