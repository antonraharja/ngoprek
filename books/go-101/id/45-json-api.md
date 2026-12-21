# 45. JSON masuk dan keluar

Bagian 9 membangun halaman untuk manusia: browser bertanya, dan server menjawab dengan HTML. Bagian 10 membahas aplikasi
yang sungguh dipakai orang, dan banyak di antaranya berbicara dengan *program*, bukan dengan manusia. Aplikasi ponsel, skrip,
atau server lain meminta data, menerimanya dalam bentuk JSON, lalu memutuskan sendiri cara menampilkannya. Server yang menjawab
program seperti ini disebut **API** (application programming interface).

Bab ini membangun API JSON untuk daftar belanja, dalam tiga halaman. Halaman ini menunjukkan
bagaimana Go menulis struct sebagai JSON dengan nama yang kamu pilih, dan bagaimana membaca JSON
dari orang asing dengan ketat, menolak apa pun yang tidak cocok. Keduanya berjalan tanpa server.
Bab 45a membangun server-nya, dan Bab 45b men-test-nya tanpa menjalankan server sama sekali. Bab
berikutnya menulis sisi lainnya: program Go yang memanggilnya.

## Halaman untuk manusia, data untuk program

Server yang dibangun bab ini, di Bab 45a, tidak punya HTML dan tidak punya form. Setiap route menerima JSON, memberikan JSON, atau keduanya:

| Route | Yang dilakukan |
|------|----------------|
| `GET /api/items` | Menjawab dengan semua item, sebagai array JSON. `?q=tea` hanya menyisakan item yang namanya mengandung `tea`. |
| `GET /api/items/{id}` | Menjawab dengan satu item. |
| `POST /api/items` | Membuat item dari JSON di body, dan menjawab dengan item itu. |
| `DELETE /api/items/{id}` | Menghapus item. |

Method mengatakan *apa yang dilakukan*, dan path mengatakan *benda yang mana*. `GET` dan `POST` pada path yang sama melakukan
pekerjaan yang berbeda, dan `DELETE` adalah method yang belum pernah kamu pakai: method ini meminta server menghapus sesuatu.
Path-nya diawali `/api/`, kebiasaan umum yang memisahkan API dari halaman-halaman lain yang mungkin dimiliki server yang sama.

Satu item dalam JSON terlihat seperti ini:

```json
{
  "id": 1,
  "name": "Rice",
  "quantity": 2
}
```

Nama-namanya huruf kecil. Di Bab 44, JSON memakai nama field Go, seperti `"Text"`, karena filenya hanya dibaca oleh programmu
sendiri. API dibaca oleh program orang lain, jadi kamu memilih namanya sendiri, dan menjaganya tetap sama selamanya.

## Struct tag

Field harus diekspor, dengan huruf kapital, supaya `encoding/json` bisa melihatnya. **Struct tag** memberinya nama lain di
JSON. Ini `exercises/45/01-struct-tags.go`, yang tidak punya server:

```go
type item struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
	Note     string `json:"note,omitempty"`
}

func show(value any) {
	data, err := json.Marshal(value)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Println(string(data))
}

func main() {
	show(item{ID: 1, Name: "Rice", Quantity: 2})
	show(item{ID: 2, Name: "Tea", Quantity: 1, Note: "green"})

	var fromText item
	text := `{"name": "Soap", "colour": "white"}`
	err := json.Unmarshal([]byte(text), &fromText)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}
	fmt.Printf("%+v\n", fromText)

	var none []item
	show(none)
	show([]item{})
}
```

Output:

    {"id":1,"name":"Rice","quantity":2}
    {"id":2,"name":"Tea","quantity":1,"note":"green"}
    {ID:0 Name:Soap Quantity:0 Note:}
    null
    []

Tag adalah teks di dalam backtick setelah tipe. Tag bukan kode: tag adalah catatan yang bisa dibaca package, dan
`encoding/json` membaca bagian yang diawali `json:`. Tulis persis seperti ini, tanpa spasi di sekitar titik dua. Salah ketik
seperti `json: "id"` tidak memberikan error, dan tag-nya diabaikan begitu saja.

- **`json:"id"`** memberi field itu nama `id` di JSON, baik saat menulis maupun saat membaca. Saat membaca, huruf besar dan
  kecil tidak berpengaruh: `"ID"` dan `"Id"` mengisi field yang sama.
- **`,omitempty`** menghilangkan field itu ketika isinya nilai nol, di sini string kosong. Item pertama sama sekali tidak punya
  `note`.
- **`json.Marshal`** adalah `json.MarshalIndent` dari Bab 44 tanpa pindah baris. Program tidak membutuhkannya, tetapi server di
  Bab 45a tetap memberi indentasi pada jawabannya, supaya kamu bisa membacanya.
- **`any`** adalah interface tanpa method, yang juga ditulis `interface{}`. Setiap tipe punya nol method itu, jadi parameter
  bertipe `any` menerima nilai bertipe apa pun (interface ada di Bab 29). `json.Marshal` sendiri menerima `any`.

Baris ketiga menunjukkan apa yang dilakukan `json.Unmarshal` dengan JSON yang tidak cocok dengan struct. `"colour"` tidak punya
field, jadi dilewati tanpa error. `id` dan `quantity` tidak ada, jadi tetap bernilai nol. Untuk file yang ditulis programmu
sendiri, itu praktis. Untuk request dari orang asing, itu menyembunyikan kesalahan, seperti yang ditunjukkan bagian berikutnya.

Dua baris terakhir adalah jebakan. Slice yang dideklarasikan dan tidak pernah diisi bernilai `nil`, dan JSON menampilkan `nil`
sebagai `null`. Slice kosong yang dibuat dengan `[]item{}` menjadi `[]`. Program yang meminta daftar mengharapkan daftar,
meskipun kosong, dan sebagian program akan rusak karena `null`. Jadi API sebaiknya selalu mengirim slice kosong, jangan
pernah slice `nil`.

::: try-this
Di `exercises/45/01-struct-tags.go`, hapus `,omitempty` dari tag `Note` dan jalankan programnya lagi. Lalu ubah `json:"name"`
menjadi `json:"Name"`. Apa yang berubah di output-nya?
:::

## Membaca JSON dengan ketat

Client bisa mengirim apa saja: tipe yang salah, field yang salah ketik, setengah objek, atau tidak ada apa-apa. Server
sebaiknya menolak semua itu dengan pesan yang jelas, bukannya menyimpan item dengan jumlah 0. Ini
`exercises/45/02-strict-decoding.go`, lagi-lagi tanpa server:

```go
type itemInput struct {
	Name     string `json:"name"`
	Quantity int    `json:"quantity"`
}

// decodeInput reads exactly one JSON object with only known fields.
func decodeInput(body io.Reader) (itemInput, error) {
	var input itemInput

	decoder := json.NewDecoder(body)
	decoder.DisallowUnknownFields()

	err := decoder.Decode(&input)
	if err != nil {
		return itemInput{}, err
	}

	// A second Decode must find nothing at all, or there was extra data.
	err = decoder.Decode(&struct{}{})
	if !errors.Is(err, io.EOF) {
		return itemInput{}, errors.New("the body must hold one JSON object only")
	}
	return input, nil
}
```

`main` mencoba enam body, masing-masing sesuatu yang mungkin dikirim client:

```go
bodies := []string{
	`{"name": "Rice", "quantity": 2}`,
	`{"name": "Rice", "quantity": "two"}`,
	`{"name": "Rice", "colour": "white"}`,
	`{"name": "Rice"`,
	``,
	`{"name": "Rice"} {"name": "Tea"}`,
}
```

Output:

    OK: {Name:Rice Quantity:2}
    Error: json: cannot unmarshal string into Go struct field itemInput.quantity of type int
    Error: json: unknown field "colour"
    Error: unexpected EOF
    Error: EOF
    Error: the body must hold one JSON object only

Hanya body pertama yang lolos. Ini yang baru:

- **`io.Reader`** adalah interface dari package `io` untuk apa saja yang bisa kamu baca byte-nya, sedikit demi sedikit: file
  yang terbuka, string lewat `strings.NewReader`, atau body sebuah request. `decodeInput` tidak peduli yang mana.
- **`json.NewDecoder(body)`** membuat decoder yang membaca JSON dari sebuah reader. `json.Unmarshal` butuh semua byte di dalam
  slice dulu. Body request datang sebagai reader, jadi decoder adalah pasangan yang wajar.
- **`decoder.DisallowUnknownFields()`** mengubah field yang tidak punya pasangan di struct menjadi error. Tanpa ini,
  `{"name": "Rice", "qty": 2}` akan diterima dengan jumlah 0, dan client tidak akan pernah tahu soal salah ketiknya.
- **`decoder.Decode(&input)`** membaca satu nilai JSON dan mengisi `input`, seperti `json.Unmarshal`.
- **`Decode` yang kedua** memeriksa bahwa tidak ada apa-apa setelah objek itu. Ketika reader sudah habis, `Decode`
  mengembalikan `io.EOF` ("end of file"). Apa pun selain itu, misalnya objek kedua, ditolak. `&struct{}{}` adalah pointer ke
  struct kosong, tujuan decode yang langsung membuang isinya.

Dua error pendek itu perlu dijelaskan. `unexpected EOF` berarti JSON-nya berhenti di tengah. `EOF` biasa dari `Decode`
*pertama* berarti body-nya kosong.

Struct dengan tag untuk menulis dan decoding yang ketat untuk membaca adalah semua JSON yang
dibutuhkan server. Bab 45a menaruh keduanya di belakang route.

## PR

Starter PR ada di `exercises/45/homework/`. Masing-masing bisa langsung dijalankan dan menampilkan
baris pengganti. Jalankan dari folder `Go`-mu.

::: homework
### Soal 1 — Resep dalam JSON

Buka `exercises/45/homework/05-recipe-json.go`. Beri `recipe` struct tag, dengan `note` dihilangkan
ketika kosong. Sebuah resep punya slice bahan. Tulis `newRecipe`, yang memulai slice itu kosong dan
bukan `nil`, supaya resep yang belum punya bahan menampilkan `"ingredients": []` dan bukan `null`.
Cetak omelet dan sup sebagai satu array JSON. Lalu baca teks di `main` dengan `json.Unmarshal`, dan
lihat apa yang terjadi pada `"Minutes"` dan `"rating"`.

### Soal 2 — Pembaca pesanan yang ketat

Buka `exercises/45/homework/06-strict-order.go`. Tulis `decodeOrder`, yang membaca satu pesanan
dengan ketat, dan `checkOrder`, yang menolak produk kosong dan jumlah di luar 1 sampai 10. Untuk
setiap body di `main`, cetak `OK: 3 x Tea`, `Invalid JSON:` dengan error dari decoder, atau
`Refused:` dengan error dari pemeriksaan. Decoding hanya memeriksa *bentuk* JSON-nya. Masuk akal
atau tidaknya nilai-nilainya adalah langkah terpisah.
:::

Buntu atau sudah selesai? Buka [halaman solusi PR](45-json-api-solutions.html).

Bab ini berlanjut di [45a. API item](45a-items-api.html).
