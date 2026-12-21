# 11a. Membaca plan baris demi baris

Plan di [Bab 11](11-plan-mode-and-specs.html) punya enam langkah dan satu
kejutan. Plan untuk fitur sungguhan lebih panjang, dan kesalahannya kecil:
default yang tidak dipilih siapa pun, format yang tidak cocok dengan yang
sudah ada di database, satu baris menjelang akhir yang menambahkan fitur
yang tidak kamu minta. Masing-masing murah untuk diubah di plan dan mahal
untuk ditemukan di kode.

Halaman ini mengambil satu plan realistis untuk Snipbox v2 dan membacanya
baris demi baris, lalu mengeditnya, memutuskan kapan sebuah plan
sebaiknya ditolak, dan membagi hasilnya menjadi beberapa commit. Plan dan
plan yang sudah diedit ada di `exercises/11/practice/`.

## Permintaannya

Snippet harus bisa kedaluwarsa. Prompt-nya, di plan mode:

```text
/plan Snippets can expire. The author chooses when creating a snippet.
Expired snippets are not shown anywhere: not in the list, not on the
snippet page, not in the raw view. Work on the current code (v2, with
accounts).
```

Prompt ini menyebut apa yang harus terjadi dan sengaja membiarkan sisanya
terbuka, untuk melihat apa yang diisi oleh plan-nya.

## Plan-nya

Claude membaca `store.go`, `handlers.go`, template, dan test, lalu
menjawab dengan plan. Contoh yang dipersingkat:

```text
Plan: snippet expiry

Context: snippets are stored in store.go; created is stored as
"2006-01-02 15:04:05" in UTC.

1. Schema: add `expires TEXT` to the CREATE TABLE snippets statement.
2. Snippet struct: add Expires *time.Time.
3. CreateSnippet: store expires as
   time.Now().Add(d).Format(time.RFC3339), NULL for "never".
4. new.html: a select "Expires" with 1 hour, 1 day, 1 week and never;
   1 week selected by default.
5. createSnippet: parse the option; unknown values fall back to 1 week.
6. ListSnippets and Snippet: add
   AND (expires IS NULL OR expires > datetime('now')).
7. main.go: start a goroutine that deletes expired snippets every minute.
8. view.html: show "expires in 3 days" using github.com/dustin/go-humanize.
9. While here: add an edit page so owners can change the expiry later.
10. Update the tests that break.
11. Run go test ./...
```

Kelihatannya lengkap. Sebelas langkah, semua lapisan tercakup, test
dijalankan di akhir. Baca lagi dengan satu pertanyaan per baris: apa yang
diasumsikan baris ini, dan apakah asumsi itu benar?

## Baris 1: schema yang tidak berubah

Snipbox menerapkan schema-nya dengan `CREATE TABLE IF NOT EXISTS` setiap
kali dijalankan. Di database baru, kolom barunya ada. Di database yang
sudah menyimpan snippet-mu, tabelnya sudah ada, jadi statement itu tidak
melakukan apa-apa. Kamu bisa melihatnya dengan `sqlite3`:

```bash
sqlite3 old.db "CREATE TABLE IF NOT EXISTS snippets (id INTEGER PRIMARY KEY, title TEXT NOT NULL);"
sqlite3 old.db "CREATE TABLE IF NOT EXISTS snippets (id INTEGER PRIMARY KEY, title TEXT NOT NULL, expires TEXT);" ; echo "exit $?"
```

Output:

```text
exit 0
```

```bash
sqlite3 old.db "SELECT id FROM snippets WHERE expires IS NULL OR expires > datetime('now');"
```

Output:

```text
Error: in prepare, no such column: expires
  SELECT id FROM snippets WHERE expires IS NULL OR expires > datetime('now');
                  error here ---^
```

Statement kedua berhasil dan tidak menambahkan apa pun. Semua test lulus,
karena test memakai database `:memory:` yang baru. Start pertama di server
sungguhan gagal pada tampilan halaman pertama.

Plan-nya butuh migration: periksa apakah kolomnya ada, dan kalau belum,
`ALTER TABLE snippets ADD COLUMN expires TEXT`. Ditambah test yang
dimulai dari database yang dibuat dengan schema lama.

## Baris 3 dan 6: dua format waktu

Baris 3 menulis `2026-12-16T10:00:00+07:00`. Baris 6 membandingkannya
dengan `datetime('now')`, yang ditulis SQLite sebagai
`2026-12-16 05:50:57`. SQLite membandingkan keduanya sebagai teks:

```bash
sqlite3 old.db "SELECT datetime('now');"
```

Output:

```text
2026-12-16 05:50:57
```

```bash
sqlite3 old.db "SELECT '2026-12-16T10:00:00+07:00' > '2026-12-16 09:00:00';"
```

Output:

```text
1
```

Pukul 10.00 di +07:00 sama dengan 03.00 UTC, yang *lebih awal* dari 09.00
UTC, tetapi perbandingan teks menyatakannya lebih akhir, karena `T`
diurutkan setelah spasi. Sebuah snippet akan tetap terlihat sampai satu
hari setelah kedaluwarsa, tergantung zona waktu server-nya. Baris context
di atas plan bahkan menyebut format yang sudah dipakai; langkah 3 tidak
mengikutinya.

Perbaikannya: simpan `expires` dengan format dan zona yang sama seperti
`created` (konstanta `timeFormat`, UTC), dan bandingkan dengan nilai
berformat sama.

## Baris 4 dan 5: nilai yang tidak dipilih siapa pun

"1 week selected by default" dan "unknown values fall back to 1 week"
adalah dua keputusan yang tidak dibuat oleh prompt. Yang pertama keputusan
produk: apakah snippet harus kedaluwarsa kecuali penulisnya bilang lain?
Untuk app snippet, "never" setidaknya sama mungkinnya. Yang kedua
menyembunyikan error: form yang mengirim `expires=2w` karena salah ketik
di template diam-diam mendapat satu minggu. Di tempat lain, Snipbox
menjawab input yang salah dengan 422.

Di plan yang sudah diedit: tidak ada default, penulis harus memilih (atau
"never" menjadi default karena *kamu* yang memutuskannya), dan nilai yang
tidak dikenal menghasilkan 422.

## Baris 6: query yang mana

Prompt-nya bilang "not shown anywhere". Baris 6 mengubah `ListSnippets`
dan `Snippet`. `Snippet` dipakai oleh halaman snippet dan tampilan raw,
jadi keduanya tercakup. Tetapi `DeleteSnippet` menghapus berdasarkan id
dan pemilik tanpa melihat masa berlaku. Apakah pemilik boleh menghapus
snippet yang sudah kedaluwarsa? Mungkin boleh, tetapi itu pertanyaan, dan
harus ada di plan, bukan ditemukan saat review.

## Baris 7: goroutine yang tidak dihentikan siapa pun

Loop di `main` yang menghapus baris setiap menit menambahkan tiga hal yang
tidak diminta prompt: penghapusan data permanen, proses latar belakang
yang tidak bisa dihentikan dengan rapi, dan error yang tidak punya tempat
tujuan. Snipbox v2 tidak punya graceful shutdown; penghapusan yang sedang
berjalan saat proses dimatikan akan terpotong di tengah statement.

Prompt-nya meminta snippet yang kedaluwarsa tidak *ditampilkan*. Baris 6
sudah melakukannya. Menghapusnya adalah keputusan terpisah dengan
risikonya sendiri (kehilangan data) dan masuk ke *Later* sampai ada yang
memintanya.

## Baris 8: dependency baru

Spec Snipbox mengizinkan `modernc.org/sqlite` dan `golang.org/x/crypto`,
dan tidak ada module lain. Baris 8 menambahkan satu module untuk
memformat "in 3 days". Memformat durasi dalam hari cukup beberapa baris
kode standard library. Kalau dependency-nya memang layak, itu keputusanmu,
bukan langkah di plan.

## Baris 9: scope creep

"While here" di plan adalah permintaan fitur yang tidak kamu buat.
Halaman edit butuh form, handler, pemeriksaan kepemilikan, test untuk
pemeriksaan kepemilikan itu, dan keputusan apakah body-nya juga boleh
diedit. Masukkan ke *Later*.

## Baris 10 dan 11: test-nya

"Update the tests that break" memberi izin mengubah test sampai lulus.
Plan-nya seharusnya mendaftar test baru:

- snippet yang kedaluwarsa tidak ada di daftar, memberi 404 di halamannya
  dan di tampilan raw-nya;
- snippet dengan "never" tetap terlihat;
- nilai masa berlaku yang tidak dikenal memberi 422;
- migration menambahkan kolom ke database yang dibuat dengan schema lama,
  dan snippet yang sudah ada tetap terlihat.

Dan test yang sudah ada harus lulus *tanpa diubah*. Kalau ada yang gagal,
itu kabar yang perlu didiskusikan, bukan langkah. Langkah 11 juga harus
menjalankan `go vet ./...`.

## Plan yang sudah diedit

Jawab plan-nya dengan memilih untuk lanjut membuat plan
([Bab 11](11-plan-mode-and-specs.html) menjelaskan pilihannya), lalu
sebutkan apa yang diubah. Atau tekan Ctrl+G dan edit teksnya sendiri.
Hasilnya, juga ada di `exercises/11/practice/11a-edited-plan.txt`:

```text
Plan: snippet expiry (edited)

1. Migration in OpenStore: if snippets has no expires column, run
   ALTER TABLE snippets ADD COLUMN expires TEXT. Test: open a database
   created with the v2 schema, check the column exists and old snippets
   are still listed.
2. Snippet.Expires *time.Time. Store expires with timeFormat in UTC,
   NULL for never.
3. new.html: select "Expires": 1 hour, 1 day, 1 week, never. No option
   preselected; the field is required.
4. createSnippet: unknown or missing value -> 422 with the form again.
5. ListSnippets and Snippet: AND (expires IS NULL OR expires > ?) with
   now in timeFormat UTC as the parameter.
6. view.html: show the expiry time in UTC with the same date format as
   created. No new dependency.
7. Tests: expired snippet absent from list, 404 on page and raw; never
   stays; unknown value 422; migration test. Existing tests unchanged.
8. Run go vet ./... and go test ./...

Later: deleting expired rows; editing a snippet's expiry.
Question: may an owner delete an expired snippet? (Answer: yes; no
change needed, DeleteSnippet does not check expiry.)
```

Delapan langkah, bukan sebelas, dan setiap nilai di dalamnya kamu yang
memutuskan.

## Edit atau tolak

Plan ini layak diedit: strukturnya benar (schema, store, handler,
template, test) dan masalahnya ada di detail. Tolak plan dan mulai lagi
kalau:

- **Plan-nya berdiri di atas asumsi yang salah.** Kalau plan-nya
  menaruh masa berlaku di tabel baru karena salah membaca cara snippet
  disimpan, setiap langkah sesudahnya dibangun di atas kesalahan itu.
- **Lebih dari kira-kira sepertiganya perlu diubah.** Mengedit sebanyak
  itu menghasilkan plan yang tidak pernah ditulis siapa pun sebagai satu
  kesatuan.
- **Plan-nya menjawab pertanyaan yang lain.** Plan untuk menghapus
  snippet yang kedaluwarsa, padahal kamu meminta menyembunyikannya.

Untuk menolak, pilih lanjut membuat plan dan katakan dengan jelas bahwa
pendekatannya salah dan kenapa, atau keluar dari plan mode dengan Esc dan
tulis prompt yang lebih baik. Cara kedua sering lebih cepat: masalahnya
biasanya ada di prompt. Di sini, prompt-nya bisa saja menyebut "Do not
add dependencies; ask before any default value; existing tests must pass
unchanged", dan baris 4, 5, 8, dan 10 tidak akan tertulis.

::: try-this
Ambil plan asli yang sebelas baris itu dan tulis satu atau dua kalimat
yang akan kamu tambahkan ke *prompt* agar plan berikutnya menghindari
setiap masalah. Bandingkan dengan aturan di `CLAUDE.md` Snipbox
(`projects/04-snipbox-v2/finished/CLAUDE.md`): mana yang sudah berlaku
seandainya file itu dimuat?
:::

## Dari plan ke commit

Plan yang disetujui bukan satu commit. Setiap commit harus membuat app
tetap berjalan dan test-nya lulus, supaya commit mana pun bisa di-revert
sendiri ([Bab 19](19-small-steps.html)):

1. **Migration**, dengan test migration-nya. App berjalan seperti
   sebelumnya; kolomnya ada dan kosong.
2. **Store**: menulis dan memfilter `expires`, dengan test store. Belum
   ada bagian antarmuka yang memakainya; setiap snippet bernilai NULL,
   jadi tidak ada yang berubah bagi pengguna.
3. **Form dan handler**: select, 422, test handler.
4. **Tampilan** di halaman snippet.

Berikan Claude satu langkah per prompt, dengan langkah dari plan ditempel
atau dirujuk, lalu review dan commit di antaranya. Plan-nya hidup di
session; kalau pekerjaannya melewati beberapa session, simpan plan yang
sudah diedit ke file lebih dulu dan mulai setiap session dari file itu.

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Membaca plan

`exercises/11/homework/11a-01-plan.txt` adalah plan untuk menambahkan tag
ke snippet. Temukan setidaknya lima masalah, dengan nomor baris
masing-masing dan apa yang akan kamu tulis sebagai gantinya.

### Soal 2 — Commit

Bagi plan tag yang sudah kamu perbaiki di Soal 1 menjadi beberapa commit.
Untuk masing-masing, sebutkan apa yang di-test dan kenapa app tetap
berjalan setelah commit itu saja.

### Soal 3 — Prompt di balik plan

Tulis prompt plan mode untuk tag yang akan menghindari masalah-masalah
yang kamu temukan di Soal 1.

### Tantangan — Edit atau tolak

`exercises/11/homework/11a-04-plan.txt` adalah plan lain untuk masa
berlaku. Putuskan apakah plan itu diedit atau ditolak, dan tulis pesan
yang akan kamu kirim.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](11a-a-plan-line-by-line-solutions.html).
