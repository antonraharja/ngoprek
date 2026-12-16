# 20. Me-review kode Claude — Solusi PR

Daftar lengkap temuan ada di
`exercises/20/homework/solutions/findings.txt`. Output di bawah berasal dari
run di server yang diatur ke UTC+7; waktu di output-mu bergantung pada zona
waktumu dan kapan kamu menjalankannya.

## Soal 1 — Sisa patch expiry

**Cara berpikir.** Ikuti urutan membaca sekali lagi, pelan-pelan. Untuk
setiap baris yang membaca input, tanyakan apa yang terjadi dengan nilai
kosong, nilai negatif, nilai yang sangat besar, dan teks. Untuk setiap
query, tanyakan baris mana yang dikembalikannya dan baris mana yang tidak
lagi dikembalikan. Untuk setiap nama baru, periksa bahwa ada yang
memakainya.

**Temuan.** Tiga dari bab, lalu sisanya:

| # | Di mana | Kategori | Temuan |
|---|---|---|---|
| 1 | `static/style.css` | Scope melebar | Warna link dan lebar halaman diubah; bukan bagian dari tugas |
| 2 | `handlers_test.go`, setelah baris 91 | Test diubah | Case "long title" di `TestCreateValidation` dihapus tanpa alasan |
| 3 | `store.go:55-57` | Perilaku karangan, error ditelan | Komentarnya mengklaim SQLite menghapus baris yang kedaluwarsa; kenyataannya tidak. Error `ALTER TABLE` diabaikan di setiap start |
| 4 | `handlers.go:13` | Scope melebar | `listSize = 50` diganti nama menjadi `pageLimit` dan dinaikkan ke 100 |
| 5 | `handlers.go:51` | Error ditelan | `days, _ := strconv.Atoi(...)`: `seven` menjadi 0 |
| 6 | `handlers.go:52-54` | Default karangan | Field kosong atau yang tidak bisa di-parse menjadi 7 hari. Tidak ada yang memutuskan itu |
| 7 | `handlers.go:51` | Validasi hilang | Hari negatif membuat snippet yang sudah kedaluwarsa; angka besar membuat `time.Duration` overflow dan menghasilkan tanggal di tahun 1989 |
| 8 | `store.go:69-71` | Bug (zona waktu) | `expires` diformat dalam waktu lokal, `created` dan perbandingannya dalam UTC. Di server UTC+7 sebuah snippet hidup 7 jam lebih lama dari yang diminta; di UTC-5, 5 jam lebih singkat |
| 9 | `store.go:91`, `store.go:94` | Bug (prioritas SQL) | `WHERE expires > ? AND title LIKE ? OR body LIKE ?` dibaca sebagai `(expires > ? AND title LIKE ?) OR body LIKE ?`: snippet kedaluwarsa muncul kembali di hasil pencarian kalau body-nya cocok |
| 10 | `store.go:79` | Requirement terlewat | `Snippet` tidak memeriksa `expires`: snippet kedaluwarsa masih disajikan di `/snippets/{id}` dan `/raw` |
| 11 | `store.go:91` | Kompatibilitas data | Setiap snippet yang dibuat sebelum patch punya `expires` NULL. `NULL > ?` tidak bernilai true, jadi semua snippet lama hilang dari daftar |
| 12 | `store.go:33`, `store.go:134` | Kode mati | Field `Expires` tidak pernah diisi (query-nya tidak memilih kolom itu), dan `isExpired` tidak pernah dipanggil |

Nomor baris mengacu pada file setelah patch diterapkan.

**Kesalahan umum.** Berhenti setelah compiler dan test sama-sama setuju.
Setiap temuan di atas lolos `go vet` dan `go test`. Juga: menghitung temuan
7 sebagai dua bug terpisah. Nilai negatif dan overflow adalah pemeriksaan
yang sama yang hilang: nilainya harus berada di rentang yang diputuskan
seseorang.

## Soal 2 — Buktikan

**Cara berpikir.** Setiap bukti adalah rangkaian perintah yang output-nya
salah dengan cara yang bisa dilihat siapa saja. Temuan kompatibilitas data
butuh database yang ditulis v1, jadi jalankan v1 lebih dulu.

**Solusi yang dikerjakan.** Build kedua versi, lalu jalankan v1 dan buat
satu snippet:

```bash
curl -s -o /dev/null -w "%{http_code}\n" -d "title=Old note&body=written with v1" localhost:4000/snippets
```

Output:

    303

Hentikan v1 dan jalankan build yang sudah di-patch dengan file database yang
sama. Snippet lama hilang dari daftar, tetapi halamannya masih bisa dibuka:

```bash
curl -s localhost:4000/ | grep -E 'No snippets|href="/snippets/[0-9]'
curl -s -o /dev/null -w "%{http_code}\n" localhost:4000/snippets/1
```

Output:

    <p>No snippets.</p>
    200

Tiga snippet dengan nilai expiry yang tidak biasa:

```bash
for d in -1 seven 200000; do
  curl -s -o /dev/null -w "%{redirect_url}\n" \
    -d "title=Days $d&body=deploy notes&expires=$d" localhost:4000/snippets
done
curl -s localhost:4000/ | grep -oE 'href="/snippets/[0-9]+">[^<]*'
```

Output:

    http://localhost:4000/snippets/2
    http://localhost:4000/snippets/3
    http://localhost:4000/snippets/4
    href="/snippets/3">Days seven

Hanya `seven` yang ada di daftar: nilai itu diubah menjadi 7 hari karangan.
`-1` sudah kedaluwarsa, dan `200000` overflow. Pencarian menampilkan
ketiganya lagi, karena `OR`:

```bash
curl -s "localhost:4000/?q=deploy" | grep -oE 'href="/snippets/[0-9]+">[^<]*'
curl -s localhost:4000/snippets/2/raw
```

Output:

    href="/snippets/4">Days 200000
    href="/snippets/3">Days seven
    href="/snippets/2">Days -1
    deploy notes

Nilai yang tersimpan menunjukkan masalah zona waktu dan overflow-nya:

```bash
sqlite3 snipbox.db "SELECT id, title, created, expires FROM snippets"
```

Output:

    1|Old note|2026-12-16 05:09:30|
    2|Days -1|2026-12-16 05:09:38|2026-12-15 12:09:38
    3|Days seven|2026-12-16 05:09:38|2026-12-23 12:09:38
    4|Days 200000|2026-12-16 05:09:38|1989-12-26 12:35:04

`created` adalah 05:09 UTC; `expires` untuk "7 hari" adalah 12:09, tujuh jam
lebih lambat dari 05:09 tanggal 23. Snippet 1 sama sekali tidak punya
`expires`.

## Soal 3 — Prompt review

**Cara berpikir.** Reviewer di session baru hanya tahu apa yang dikatakan
prompt. Tanpa tugas aslinya ia tidak bisa menemukan scope yang melebar;
tanpa "jangan ubah file" ia mungkin mulai memperbaiki; tanpa "cara
mereproduksi" temuannya sulit diperiksa.

**Solusi yang dikerjakan.** Bandingkan prompt-mu dengan poin-poin ini:

- Tugas aslinya, dikutip.
- Di mana perubahannya (`git diff`, ditambah file baru dari `git status`).
- Apa yang dicari, dalam daftar pendek (scope, test, error, validasi,
  klaim, data lama).
- Tanpa edit.
- Lokasi dan cara reproduksi untuk setiap temuan.

Untuk patch ini, prompt tanpa pertanyaan soal data lama kemungkinan besar
akan melewatkan temuan 11: reviewer membaca kode baru, dan tidak ada apa pun
di kode baru yang menyebut baris-baris yang sudah ada.

## Tantangan — Terima, tolak, tanya

**Cara berpikir.** Sebagian besar temuan di sini diterima. Yang butuh
keputusan adalah soal apa yang seharusnya dilakukan fiturnya, bukan soal
kodenya: apakah 7 hari default yang baik? Apakah snippet kedaluwarsa harus
mengembalikan 404 atau halaman yang mengatakan sudah kedaluwarsa? Itu
kembali ke spec ([Bab 11](11-plan-mode-and-specs.html)), bukan ke
perbaikan.

**Solusi yang dikerjakan.** Salah satu kemungkinan jawaban:

- Terima: 2, 3, 5, 7, 8, 9, 10, 11, 12.
- Tolak atau pisahkan: 1 dan 4 (commit terpisah kalau memang diinginkan,
  bukan bagian dari perubahan ini).
- Tanya: 6. Form-nya butuh keputusan: field wajib, daftar pilihan tetap (1,
  7, 30 hari, tidak pernah), atau tanpa expiry kalau kosong. Apa pun yang
  dipilih masuk ke spec.

Dua test yang gagal sebelum perbaikan:

```go
func TestSearchHidesExpired(t *testing.T) {
	s := newTestStore(t)
	s.CreateSnippet("old", "deploy notes", -1)
	got, err := s.ListSnippets("deploy", 10)
	if err != nil {
		t.Fatal(err)
	}
	if len(got) != 0 {
		t.Fatalf("got %d snippets, want 0", len(got))
	}
}

func TestExpiredSnippetNotServed(t *testing.T) {
	s := newTestStore(t)
	id, _ := s.CreateSnippet("old", "x", -1)
	if _, err := s.Snippet(id); !errors.Is(err, ErrNotFound) {
		t.Fatalf("got %v, want ErrNotFound", err)
	}
}
```

Keduanya memakai `CreateSnippet(title, body, days)` dari versi yang sudah
di-patch. Dengan patch apa adanya, test pertama menemukan satu snippet dan
test kedua menemukan snippet yang kedaluwarsa.
