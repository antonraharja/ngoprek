# 11a. Membaca plan baris demi baris — Solusi PR

File solusinya ada di `exercises/11/homework/solutions/`.

## Soal 1 — Membaca plan

**Cara berpikir.** Pakai pertanyaan dari bab ini untuk setiap baris: apa
yang diasumsikan tentang kode yang sudah ada, nilai mana yang tidak
diputuskan siapa pun, apa yang tidak diminta, bagaimana ia akan di-test.
Lalu baca plan-nya sekali lagi untuk mencari apa yang *tidak ada*: plan
bisa salah karena ada yang terlewat.

**Solusi yang dikerjakan.** `solutions/11a-01-problems.txt` berisi daftar
lengkapnya. Yang penting:

- **Baris 1, kolom berisi daftar dipisah koma.** Kelihatannya sederhana
  dan membuat setiap langkah sesudahnya lebih sulit. Tag yang berisi koma
  merusaknya, dan filter butuh pencocokan teks. Tabel `snippet_tags`
  dengan satu baris per tag membuat filternya tepat dan bisa di-index.
- **Baris 4, `LIKE` untuk filter tag.** `?tag=go` cocok dengan `golang`
  dan `mongo`. Lebih buruk lagi, plan-nya tidak menyebut bahwa filter itu
  tetap memakai pemeriksaan visibilitas: query baru adalah tempat
  snippet privat bisa bocor ([Bab 22](22-adding-accounts.html)).
- **Baris 6 dan 7, aturan karangan.** Peka huruf besar-kecil dan batasnya
  (20 tag, 50 karakter) tidak ada di prompt. Memotong tag yang panjang
  mengubah input tanpa memberi tahu pengguna.
- **Baris 8 dan 9, scope creep.** Tag cloud dan perubahan pada search.
- **Baris 10, "fix the tests".**
- **Yang tidak ada:** apakah tag bisa diubah setelah snippet dibuat?

**Kesalahan umum.** Menemukan baris 1 lalu berhenti. Plan dengan satu
masalah struktural biasanya juga punya masalah detail, dan masalah itu
terbawa ke plan berikutnya kalau tidak ada yang menyebutnya.

## Soal 2 — Commit

**Cara berpikir.** Urutkan commit-nya supaya setiap commit menambahkan
sesuatu yang dipakai commit berikutnya, dan tidak ada yang terlihat
sebelum ia berfungsi. Penyimpanan dulu, lalu input, lalu tampilan, lalu
fitur yang bergantung pada ketiganya (filter).

**Solusi yang dikerjakan.** `solutions/11a-02-commits.txt`:

1. Tabel dan fungsi store, dengan test store. Pengguna tidak melihat
   apa-apa.
2. Field form, validasi, penyimpanan saat create. Tag tersimpan, belum
   ditampilkan.
3. Tampilan di halaman snippet dan di daftar.
4. Filter `?tag=`, dengan test visibilitas dan pagination.

Commit 4 paling akhir karena paling berisiko (query baru), dan karena saat
itu sudah ada tag sungguhan untuk difilter.

**Kesalahan umum.** Satu commit per file (`store.go`, lalu
`handlers.go`...). App tidak berfungsi di antara commit-commit itu, jadi
tidak satu pun bisa di-revert sendiri.

## Soal 3 — Prompt di balik plan

**Cara berpikir.** Setiap masalah di Soal 1 berasal dari keputusan yang
dibiarkan terbuka oleh prompt. Tutup keputusan itu di prompt, dengan
jawabannya atau dengan "tanya aku".

**Solusi yang dikerjakan.** `solutions/11a-03-prompt.txt`:

```text
/plan Owners can add tags to a snippet when they create it. The home
page can filter by one tag with ?tag=. Work on the current code (v2).
- Store tags in their own table, not in a text column.
- The tag filter matches exact tags only, and keeps the visibility rules
  and pagination of the home page.
- Ask me about: case, allowed characters, limits on count and length.
  Do not choose these values yourself.
- Invalid input gives 422, as elsewhere. Do not shorten input.
- Only what is asked: no tag cloud, no change to search, no editing.
- Existing tests must pass unchanged. List the new tests in the plan.
- End with go vet ./... and go test ./...
```

Beberapa baris ini aturan umum (tanpa default, 422, test tidak diubah).
Tempatnya di `CLAUDE.md`, supaya hanya baris khusus fitur yang tinggal di
prompt ([Bab 12](12-claude-md-and-memory.html)).

## Tantangan — Edit atau tolak

**Cara berpikir.** Cocokkan plan dengan permintaannya sebelum memeriksa
detailnya. Permintaannya: sembunyikan snippet yang kedaluwarsa. Plan-nya:
hapus dengan timer dan subcommand baru.

**Solusi yang dikerjakan.** Tolak. Plan-nya menjawab pertanyaan yang lain,
dan sebagian besar barisnya mengikuti dari situ. Pesannya, di
`solutions/11a-04-answer.txt`, menyebut apa yang salah dalam satu kalimat
dan mengulang permintaannya dengan batasan yang tidak ada di prompt
pertama.

Dua detail tetap layak diperhatikan meski plan-nya ditolak. Baris 5
menyimpan Unix timestamp, format waktu ketiga di samping format teks
`created`. Baris 4 membiarkan penulis mengetik jumlah hari berapa pun,
jadi 0, -1, dan 100000 semuanya butuh aturan. Kalau kamu menulis prompt
baru, tutup keduanya: format `created`, dan daftar pilihan yang tetap.
