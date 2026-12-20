# 10. Menulis prompt

Prompt adalah satu-satunya deskripsi tugas yang diterima Claude. Claude
tidak melihat tiket, percakapanmu dengan rekan kerja, atau gambaran
fitur jadi yang ada di kepalamu. Kalau hasilnya salah, penyebabnya sering
kali prompt yang membiarkan satu keputusan terbuka, lalu Claude yang
mengambil keputusan itu untukmu.

Bab ini menunjukkan apa saja yang perlu ada di prompt untuk tugas coding,
dengan versi lemah dan versi kuat dari permintaan yang sama, semuanya
untuk Snipbox, app yang mulai kamu bangun di Bagian 4.

## Lima bagian prompt tugas

Prompt untuk perubahan kode melakukan lima hal. Tidak semua prompt perlu
menuliskan kelimanya, tetapi setiap bagian yang kamu lewatkan adalah
keputusan yang diambil Claude.

1. **Tujuan.** Apa yang harus berbeda setelah pekerjaan selesai, dalam
   bentuk perilaku, bukan file. "Pengunjung bisa mencari snippet
   berdasarkan judul" adalah tujuan. "Edit `handlers.go`" bukan.
2. **Context.** Hal yang tidak bisa ditemukan Claude dengan membaca
   repository: kenapa perubahan ini dibutuhkan, siapa yang memakainya,
   keputusan yang sudah diambil, file yang penting.
3. **Batasan.** Apa yang harus tetap seperti sekarang, library mana yang
   boleh dipakai, file mana yang tidak boleh disentuh, aturan gaya.
4. **Definisi selesai.** Syarat yang membuatmu mau menerima hasilnya.
   Daftar yang bisa kamu centang.
5. **Cara memverifikasi.** Perintah yang membuktikan bahwa hasilnya
   jalan: test, build, panggilan `curl`. Claude bisa menjalankannya dan
   membaca hasilnya sebelum bilang pekerjaannya selesai.

Bagian terakhir paling penting untuk agent. Model chat hanya bisa bilang
bahwa kodenya seharusnya jalan. Claude Code bisa menjalankan
`go test ./...` dan memperbaiki yang gagal, tetapi hanya kalau ia tahu
perintah mana yang dihitung sebagai bukti.

## Lemah dan kuat

### Kotak pencarian

Lemah:

```text
add search
```

Claude harus menebak di mana kotaknya diletakkan, apa yang dicari (judul,
isi, atau keduanya), apakah pencocokannya case-sensitive, apa yang
terjadi kalau query-nya kosong, dan bagaimana cara mengetesnya. Tebakannya
akan masuk akal. Belum tentu sesuai dengan maumu.

Kuat:

```text
Add search to the snippet list on the home page.

- A GET form on / with one field named q.
- Match q against title and body, case-insensitive, anywhere in the text.
- An empty q shows the normal list (newest 50).
- Characters % and _ in q must match themselves, not act as wildcards.
- Use a parameterised query; no string concatenation into SQL.

Done when: go test ./... passes and there is a store test for the
% and _ case. Do not change the snippet page or the database schema.
```

Prompt ini punya tujuan (baris pertama), batasan (query berparameter,
schema tidak berubah), definisi selesai, dan cara memverifikasi.

### Bug

Lemah:

```text
the snippet page is broken, fix it
```

Kuat:

```text
GET /snippets/abc returns 500 and the log shows:

    strconv.ParseInt: parsing "abc": invalid syntax

A snippet id that is not a positive integer should give 404, the same
page as a missing snippet. Add a handler test for /snippets/abc and
/snippets/0, then fix it. Run go test ./... before you finish.
```

Versi kuat memuat perilaku yang teramati, teks error persis seperti yang
dicetak, perilaku yang diharapkan, dan test yang harus ada sesudahnya.

### Refactor

Lemah:

```text
clean up the code
```

Kuat:

```text
handlers.go is 400 lines. Split the snippet handlers and the account
handlers into snippets.go and accounts.go in the same package.
Move code only: no renames, no behaviour changes, no new
abstractions. go vet ./... and go test ./... must pass before and after.
```

"Clean up" memberi Claude izin untuk mengubah apa saja. Menulis *move
code only* menjaga diff-nya cukup kecil untuk di-review, yang menjadi
topik [Bab 20](20-reviewing-code.html).

::: try-this
Ambil satu tugas dari pekerjaanmu minggu ini dan tulis sebagai prompt
satu baris. Lalu tulis ulang dengan lima bagian tadi. Hitung berapa
keputusan yang dibiarkan terbuka oleh versi pertama.
:::

## Minta Claude bertanya dulu

Kalau kamu belum yakin apa yang kamu mau, katakan itu, dan biarkan Claude
bertanya:

```text
I want to add an expiry date to snippets. Before you write any code,
ask me the questions you need answered: what happens to expired
snippets, who can set the date, what the default is if there is one.
Ask them one at a time.
```

Bentuk yang mirip menyebutkan keputusan yang ingin kamu pegang sendiri:

```text
Add pagination to the home page. Ask me before deciding the page size
and the URL parameter names.
```

Claude berhenti di titik-titik itu dan bertanya. Sisanya ia putuskan
sendiri.

## Satu tugas per prompt

Prompt dengan tiga tugas yang tidak berhubungan menghasilkan satu diff
besar berisi tiga perubahan yang bercampur. Kalau salah satunya keliru,
kamu harus mengurainya.

```text
Add search, fix the date format on the snippet page, and update
the README.
```

Kirim ini sebagai tiga prompt, dan commit setelah masing-masing
([Bab 19](19-small-steps.html)). Langkah kecil lebih mudah di-review,
lebih mudah dibatalkan, dan menjaga context window tetap kecil
([Bab 13](13-the-context-window.html)).

Pengecualiannya adalah daftar perubahan yang sebenarnya satu perubahan,
misalnya "ganti nama `Snippet.Text` menjadi `Snippet.Body` di semua
tempat".

## Menunjuk file

Ketik `@` diikuti path untuk memasukkan file ke dalam prompt:

```text
@store.go @handlers.go
ListSnippets is called with a limit of 50 in one place and 20 in
another. Make both use one constant.
```

Claude bisa menemukan file sendiri dengan mencari, tetapi menyebutkan
namanya menghemat pencarian dan menghilangkan kemungkinan ia memilih file
dengan nama mirip. `@` diikuti folder menampilkan isi folder itu. File
yang sangat besar tidak dimasukkan utuh; untuk file seperti itu, sebutkan
nama fungsi atau rentang barisnya di teks prompt.

## Menempelkan error utuh

Tempelkan output error lengkap, bukan ringkasannya. "Test-nya gagal" tidak
memberi tahu Claude apa pun. Output-nya memberi tahu nama test, file dan
baris, apa yang diharapkan, dan apa yang keluar. Contoh ini berasal dari
versi Snipbox yang lebih belakangan, dengan akun, setelah escaping `%` di
pencarian dihapus:

```text
go test ./... fails:

--- FAIL: TestListSnippetsSearchEscapesWildcards (0.00s)
    store_test.go:75: got [{ID:2 OwnerID:1 Owner:ana Title:1000 done Body:x Public:true Created:2026-12-16 04:55:43 +0000 UTC} {ID:1 OwnerID:1 Owner:ana Title:100% done Body:x Public:true Created:2026-12-16 04:55:43 +0000 UTC}], want only "100% done"
FAIL
FAIL	example.com/snipbox	0.527s
```

Lebih baik lagi, biarkan Claude menjalankan perintahnya sendiri:

```text
Run go test ./... and fix the failing test. Do not change the test.
```

Kalimat terakhir itu adalah batasan yang layak sering ditulis. Tanpa
kalimat itu, cara tercepat membuat test lolos adalah mengubah apa yang
diharapkan test tersebut.

Kamu juga bisa menjalankan perintah di session-mu sendiri dengan `!` di
awal prompt. Perintahnya berjalan di shell-mu dan output-nya ditambahkan
ke percakapan, sehingga Claude melihatnya di giliran berikutnya:

```text
! go test ./...
```

## Menyebutkan apa yang tidak boleh disentuh

Claude cenderung memperbaiki hal-hal yang ia lihat di tengah jalan. Itu
sering berguna, kadang tidak. Kalau kamu mau perubahan yang fokus,
sebutkan apa yang terlarang:

- "Do not change the database schema."
- "Do not add dependencies."
- "Do not touch files outside `internal/store/`."
- "Do not reformat code you do not otherwise change."
- "If you find other problems, list them at the end; do not fix them."

Yang terakhir menjaga diff tetap kecil tanpa kehilangan temuan Claude.

## Meminta pilihan

Untuk keputusan yang belum kamu ambil, minta pilihan sebelum kode:

```text
Snipbox needs sessions for logged-in users. Give me three ways to store
them (for example cookie-only, server-side in SQLite, a library), with
what each costs in code, in security and in operations. Do not write
code yet.
```

Lalu pilih satu dan sebutkan pilihanmu di prompt berikutnya.
Perbandingannya tetap ada di percakapan, jadi Claude tahu kenapa kamu
memilihnya.

## Prompt yang mengundang nilai karangan

Beberapa prompt membuat Claude mengisi celah dengan nilai yang terdengar
masuk akal. Nomor port, path database, timeout, email admin, ukuran
halaman. Setiap tebakan masuk ke kode sebagai default yang tidak pernah
diputuskan siapa pun.

```text
Make the server configurable.
```

Claude kemungkinan menambahkan flag dengan default seperti `:8080` dan
`./data.db`. Mungkin itu yang kamu mau. Mungkin kamu mau program menolak
jalan tanpa keduanya. Katakan yang mana:

```text
Add -addr and -db flags. Both are required: if either is empty, print
the usage and exit with status 2. Do not add default values for them.
```

Hal yang sama berlaku untuk data contoh, nama user di script seed, dan
contoh konfigurasi. Kalau sebuah nilai tidak diberikan, aturannya: tanya,
atau biarkan kosong. Snipbox menaruh aturan ini di `CLAUDE.md`-nya
([Bab 12](12-claude-md-and-memory.html)), jadi kamu tidak perlu
mengulanginya di setiap prompt.

::: note
Balasan Claude di buku ini adalah contoh yang dipersingkat. Kata-katanya
berbeda di setiap run, dan detail tindakannya pun bisa berbeda. Yang tetap
sama adalah metodenya: prompt yang tepat, lalu memeriksa hasilnya.
:::

## Membaca balasan

Saat Claude selesai, pesan terakhirnya menyebutkan apa yang ia ubah.
Perlakukan itu sebagai klaim yang perlu diperiksa, bukan fakta:

- Apakah ia menjalankan perintah yang kamu sebutkan, dan apakah lolos?
  Perintah dan output-nya muncul di session.
- Lihat diff-nya (`/diff` di session, atau `git diff` di shell). Apakah
  hanya menyentuh yang kamu harapkan?
- Apakah ia menyebutkan sesuatu yang tidak bisa ia kerjakan, atau
  keputusan yang ia ambil untukmu?

Kalau ada yang salah, katakan apa tepatnya di prompt berikutnya:
"Pencariannya case-sensitive; seharusnya tidak", bukan "itu salah".

## File prompt

Prompt yang kamu pakai lebih dari sekali sebaiknya disimpan di file.
Snipbox menyimpannya di `prompts.txt`; contoh-contoh di bab ini ada di
`exercises/10/prompts.txt`. Di [Bab 33](33-extending-claude-code.html)
kamu mengubah yang paling berguna menjadi skill, yang kamu jalankan
dengan slash command.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [10a Pola prompt](10a-prompt-patterns.html)

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Cari bagian yang hilang

`exercises/10/homework/01-weak-prompts.txt` berisi lima prompt. Untuk
masing-masing, sebutkan bagian mana dari lima bagian (tujuan, context,
batasan, definisi selesai, cara memverifikasi) yang tidak ada.

### Soal 2 — Tulis ulang

Tulis ulang lima prompt dari Soal 1 untuk Snipbox v1 (dijelaskan di
[proyek spec Snipbox](project-02-snipbox-spec.html)). Setiap hasil tulis
ulang harus punya tujuan, minimal satu batasan, definisi selesai, dan
perintah verifikasi.

### Soal 3 — Tebakan

`exercises/10/homework/03-guesses.txt` berisi sebuah prompt dan kode yang
ditulis Claude untuknya. Daftar setiap nilai di kode yang tidak disebutkan
oleh prompt. Lalu tulis ulang prompt-nya supaya tidak ada satu pun yang
berupa tebakan.

### Tantangan — Bertanya dulu

Tulis prompt yang meminta Claude mewawancaraimu tentang satu fitur untuk
Snipbox: snippet yang kedaluwarsa. Daftar pertanyaan yang kamu perkirakan
akan ia ajukan, lalu bandingkan dengan daftar di halaman solusi.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](10-writing-prompts-solutions.html).
