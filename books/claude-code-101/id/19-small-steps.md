# 19. Langkah kecil dan commit

Setiap bab di bagian ini berakhir dengan cara yang sama: pemeriksaan, diff
yang kamu baca, satu commit. Bab ini menjadikannya rutinitas yang kamu
ikuti tanpa perlu memikirkannya, dan memakai fitur terakhir Snipbox v1,
pencarian, sebagai contohnya.

Alasan untuk langkah kecil bukan kerapian. Setiap langkah adalah titik
yang bisa kamu tuju untuk kembali, diff yang cukup kecil untuk di-review
dengan jujur, dan test run yang memberi tahu perubahan mana yang merusak
sesuatu. Session yang menghasilkan 600 baris selama dua jam, belum
di-commit, tidak punya satu pun dari itu. Kalau hasilnya salah, pilihannya
hanya menyimpannya atau membuang semuanya.

## Siklusnya

```text
1. git status            clean working tree, right branch
2. plan                  plan mode for anything that is not trivial
3. one change            one prompt, one purpose
4. check                 go vet, go test, and the command that shows it works
5. read the diff         git diff, every line
6. commit                one commit for the step
7. next step, or /clear  new task, new context
```

Langkah 1 adalah yang sering dilewatkan orang. Kalau working tree tidak
bersih saat kamu mulai, diff berikutnya mencampur pekerjaanmu sendiri
yang belum selesai dengan pekerjaan Claude, dan kamu tidak bisa membedakan
baris mana berasal dari mana.

Langkah 7 lebih penting dengan agent daripada tanpanya. Setelah commit,
detail langkah yang sudah selesai ada di Git, bukan di kepalamu. Detail
itu juga tidak perlu ada di context session. Tugas baru di context yang
bersih mendapat perhatian penuh Claude, dan `CLAUDE.md` serta spec toh
dimuat lagi ([Bab 13](13-the-context-window.html)).

## Seberapa besar satu langkah

Satu langkah cukup kecil kalau:

- kamu bisa menggambarkannya dalam satu baris subject commit tanpa kata
  "dan";
- diff-nya butuh beberapa menit untuk dibaca, bukan setengah jam;
- ia punya pemeriksaannya sendiri: test yang lolos, atau `curl` yang
  menunjukkan perilaku barunya.

"Tambahkan pencarian" adalah fitur. Di Snipbox fitur ini terbagi secara
alami mengikuti lapisan, sama seperti fitur pertama di
[Bab 16](16-first-feature.html):

1. Store belajar mencari: `ListSnippets(query, limit)`, dengan escaping
   `%` dan `_`, dan test store.
2. Halaman depan memakainya: baca `q`, teruskan, tampilkan form-nya.

Setelah langkah 1, app berperilaku persis seperti sebelumnya (handler
meneruskan query kosong), dan test-nya membuktikannya. Setelah langkah 2,
fiturnya terlihat.

## Satu branch per fitur

Bahkan kalau bekerja sendirian, branch per fitur hanya butuh satu
perintah dan memberimu `main` yang bersih: kalau fiturnya ternyata salah,
`main` tidak pernah melihatnya.

```bash
git status
git switch -c search
```

    Switched to a new branch 'search'

Lalu langkah pertama, di plan mode:

```text
Step 1 of 2 for search (spec.md, GET /): only the store.
ListSnippets gets a query parameter: ListSnippets(query string, limit int).
A non-empty query matches title or body with LIKE; %, _ and \ in the
query match themselves. Update the one caller to pass "" for now.
Add a store test: "100%" finds "100% done" and not "1000 done".
Done when go vet ./... and go test ./... pass. Do not touch templates.
```

"Step 1 of 2" memberi tahu Claude bahwa ada langkah kedua, jadi ia tidak
mencoba menyelesaikan fiturnya di langkah ini. "Update the one caller"
menyebut efek samping dari mengubah signature sebelum Claude
menemukannya sendiri.

Pemeriksaannya lolos, dan diff-nya 37 baris di tiga file:

     handlers.go   |  2 +-
     store.go      | 24 +++++++++++++++++++++---
     store_test.go | 16 +++++++++++++++-
     3 files changed, 37 insertions(+), 5 deletions(-)

Intinya, dari `store.go`:

```go
	sqlText := `SELECT id, title, body, created FROM snippets`
	var args []any
	if query != "" {
		sqlText += ` WHERE title LIKE ? ESCAPE '\' OR body LIKE ? ESCAPE '\'`
		pattern := "%" + escapeLike(query) + "%"
		args = append(args, pattern, pattern)
	}
	sqlText += ` ORDER BY id DESC LIMIT ?`
```

Teks SQL dibangun dari potongan-potongan tetap; input pengguna hanya
pernah dikirim sebagai `args`. Itulah baris yang perlu diperiksa di diff
ini. Lalu commit dan mulai langkah 2 di context baru, atau lanjutkan kalau
session-nya masih pendek.

```text
Step 2 of 2 for search: read q in home (spaces trimmed), pass it to
ListSnippets, and add the GET form with field q to home.html, keeping
the searched value in the field. Done when go test ./... passes and
curl "localhost:4000/?q=..." filters the list.
```

Periksa dengan dua snippet, `100% done` dan `1000 done`:

```bash
curl -s "localhost:4000/?q=100%25" | grep -o '<a href="/snippets/[0-9]*">[^<]*</a>'
curl -s "localhost:4000/?q=done"   | grep -o '<a href="/snippets/[0-9]*">[^<]*</a>'
```

    <a href="/snippets/1">100% done</a>

    <a href="/snippets/2">1000 done</a>
    <a href="/snippets/1">100% done</a>

(`%25` adalah `%` yang di-encode untuk URL.) Commit, lalu merge
branch-nya:

```bash
git switch main
git merge --no-ff search
git log --oneline --graph
```

    *   1293330 Merge branch 'search'
    |\
    | * fb48968 Home page: search form with q
    | * f6f3161 Store: search title and body with LIKE, escaping % and _
    |/
    * fc3143f Add /snippets/{id}/raw as text/plain
    * 3a9e7e5 Add store and handler tests
    * 510d22a Add creating, viewing and listing snippets
    * fb84777 Add server skeleton with required flags and /healthz

Itulah seluruh riwayat Snipbox v1: tujuh commit, masing-masing dengan satu
tujuan. `--no-ff` mempertahankan merge commit, jadi dua commit pencarian
tetap terlihat sebagai satu fitur. Apakah kamu ingin itu atau garis lurus
(`git merge` dengan fast-forward, atau rebase) adalah konvensi tim; pilih
satu dan tulis di `CLAUDE.md`. Di Bagian 2 kamu sudah mem-push branch dan
membuka pull request ([Bab 09](09-pull-requests.html)); dengan remote,
langkah 7 di siklus ini menjadi push dan pull request.

## Pesan commit

Claude menulis pesan commit yang wajar, karena ia baru saja membaca
diff-nya. Tetap baca setiap pesan sebelum dipakai. Settings proyek dari
Bagian 3 menaruh `git commit` di daftar `ask`, jadi kamu melihat
perintahnya dulu.

Pesan punya baris subject dan, kalau berguna, body:

    Add creating, viewing and listing snippets

    Store: CreateSnippet, Snippet, ListSnippets. Handlers for /, /snippets/new,
    POST /snippets and /snippets/{id}, with templates embedded in the binary.
    Invalid input gives 422 with the form filled in again.

- **Subject**: apa yang dilakukan commit, dalam bentuk perintah ("Add",
  "Fix", "Remove"), paling banyak sekitar 72 karakter, tanpa titik.
- **Body**: apa yang dibutuhkan pembaca `git log` setahun lagi dan tidak
  bisa dilihat di diff: kenapa, alternatif mana yang ditolak, apa yang
  sengaja tidak dikerjakan.
- **Bukan**: "Update files", "Fix bug", "Changes from Claude", daftar
  setiap file yang disentuh (diff sudah punya itu), atau ringkasan
  percakapan.

Supaya pesannya konsisten, taruh konvensinya di `CLAUDE.md`, misalnya
"Commit subjects: imperative, under 72 characters, no prefixes". Claude
Code juga menambahkan trailer atribusi ke commit yang ia buat; setting
`attribution` mengaturnya ([Bab 14](14-permissions-and-settings.html)).

## Membatalkan: alat yang mana

Ada beberapa jalan kembali, dan masing-masing bekerja di tingkat yang
berbeda.

| Situasi | Alat |
|---|---|
| Claude sedang menuju arah yang salah, saat ini juga | Esc untuk menyela, lalu katakan apa yang harus dilakukan |
| Beberapa prompt terakhir salah arah, belum ada yang di-commit | `/rewind` (atau Esc Esc) ke titik sebelumnya: kode, percakapan, atau keduanya |
| Perubahan yang belum di-commit di beberapa file salah | `git restore <file>`; `git clean -n` lalu `-f` untuk file baru |
| Seluruh langkah yang belum di-commit harus dibuang | `git restore .` dan `git clean` |
| Sebuah commit salah, dan sudah di-merge atau di-push | `git revert <commit>` |
| Sebuah commit di branch-mu sendiri yang belum di-push salah | `git reset` ([Bab 07a](07a-undoing-changes.html)), dengan hati-hati |
| Seluruh branch fitur salah | `git switch main` dan hapus branch-nya |

`/rewind` dan Git menyelesaikan masalah yang berbeda. Checkpoint melacak
edit yang dibuat Claude dengan alat edit-nya selama session. Checkpoint
cepat, bisa memutar balik percakapan bersama kodenya (jadi ide yang salah
juga keluar dari context), dan bersifat lokal untuk session itu.
Checkpoint tidak melacak perubahan yang dibuat oleh perintah shell, dan
bukan riwayat yang bisa dilihat orang lain. Git adalah catatannya:
mencakup setiap file, bertahan setelah session selesai, dan dibagikan.

Aturan praktisnya: di dalam satu langkah, `/rewind` adalah jalan kembali
yang cepat. Begitu langkah sudah di-commit, Git adalah jalan kembalinya.
Dengan commit kecil, kamu jarang butuh yang lebih berat dari
`git restore`.

Contoh `git restore` dalam praktik. Sebuah eksperimen meninggalkan satu
perubahan dan satu file baru:

```bash
git status --short
```

     M store.go
    ?? notes.txt

```bash
git restore store.go
git clean -n
git clean -f
```

    Would remove notes.txt
    Removing notes.txt

`git clean -n` mendaftar apa yang akan dihapus. Selalu jalankan sebelum
`-f`: file untracked tidak ada di Git, jadi `clean -f` tidak bisa
dibatalkan.

Dan revert, ketika form pencarian ternyata salah setelah merge:

```bash
git revert --no-edit fb48968
```

    [main 30e551f] Revert "Home page: search form with q"
     Date: Wed Dec 16 12:14:32 2026 +0700
     2 files changed, 1 insertion(+), 8 deletions(-)

Revert adalah commit baru yang membatalkan commit lama. Riwayatnya
menyimpan keduanya, dan itu yang kamu inginkan di branch bersama. Karena
langkah store adalah commit terpisah, me-revert form tetap meninggalkan
pencarian di store, sudah di-test dan belum dipakai. Dengan satu commit
besar, tidak ada yang bisa di-revert selain semuanya.

::: try-this
Di sebuah session, minta Claude melakukan perubahan yang tidak berniat
kamu simpan, biarkan ia mengedit dua file, lalu tekan Esc dua kali dan
rewind ke sebelum prompt itu, sambil memulihkan kodenya. Periksa dengan
`git status` bahwa working tree bersih lagi. Lalu lakukan hal yang sama
dengan perubahan yang dibuat Claude lewat perintah shell (misalnya
`go mod tidy` setelah menambahkan import), dan periksa apa yang
dipulihkan `/rewind` dan apa yang tidak.
:::

## Menjaga session tetap fokus

- **Satu fitur per session.** Mulai session untuk pencarian, akhiri
  setelah merge. `/clear` sebelum fitur berikutnya.
- **Catat apa yang belum selesai.** Kalau sebuah langkah baru setengah
  jadi di akhir hari, jangan commit sesuatu yang rusak; tulis keadaannya
  dalam catatan pendek (apa yang sudah, apa berikutnya, apa yang kamu
  temukan) dan mulai session berikutnya dengan catatan itu.
- **Perhatikan penyimpangan.** Ketika Claude mulai mengedit file yang
  tidak ada hubungannya dengan langkah ini, hentikan. "Only store.go and
  store_test.go in this step" boleh saja dikatakan di tengah session.
- **Jangan biarkan temuan sampingan ikut masuk.** Claude menemukan bug di
  file lain saat mengerjakan pencarian. Bagus: catat, selesaikan
  langkahnya, commit, lalu perbaiki bug itu sebagai langkah tersendiri
  dengan test dan commit-nya sendiri. Commit yang bilang "Add search"
  tetapi juga mengubah penanganan error di tempat lain adalah commit yang
  tidak bisa di-review atau di-revert dengan bersih oleh siapa pun.

## PR (pekerjaan rumah)

File-nya ada di `exercises/19/homework/`.

::: homework
### Soal 1 — Pecah sebuah prompt

`exercises/19/homework/01-big-prompt.txt` meminta seluruh fitur tag dalam
satu prompt. Pecah menjadi langkah-langkah, masing-masing berakhir dengan
satu commit. Untuk setiap langkah, sebutkan cara memeriksanya.

### Soal 2 — Pesan commit

`exercises/19/homework/02-diffs.txt` berisi tiga diff dari repository
Snipbox tanpa pesannya. Tulis pesan untuk masing-masing.

### Soal 3 — Jalan kembali yang mana

Untuk setiap situasi, sebutkan alatnya dan perintahnya:

1. Claude sudah mengedit empat file dalam dua prompt terakhir, belum ada
   yang di-commit, dan kamu sadar pendekatannya salah.
2. Commit kemarin di `main`, yang sudah di-push, merusak tampilan raw.
3. Claude menjalankan `go get` untuk module yang tidak diizinkan
   `CLAUDE.md`, dan `go.mod` serta `go.sum` berubah. Tidak ada yang lain
   berubah.
4. Kamu ada di branch fitur dengan tiga commit, belum di-push, dan commit
   terakhir seharusnya tidak ada.

### Tantangan — Pencarian lagi

Buat branch dari commit sebelum pencarian (`git switch -c search-2
<commit>`), dan bangun pencarian lagi dalam dua langkah dengan
prompt-mu sendiri. Bandingkan dua commit-mu dengan yang ada di bab ini:
daftar file, ukuran, dan pesannya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](19-small-steps-solutions.html).
