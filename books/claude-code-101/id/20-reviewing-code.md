# 20. Me-review kode Claude

Di akhir Bagian 4, Snipbox v1 sudah berjalan, test-nya lulus, dan setiap
langkah adalah sebuah commit. Bagian 5 banyak mengubah app: refactoring,
akun pengguna, tampilan yang lebih baik, query yang lebih cepat. Setiap
perubahan itu adalah diff yang ditulis Claude dan kamu terima. Bab ini
membahas cara membaca diff seperti itu sebelum menerimanya.

Aturan dari pendahuluan berlaku di sini: kamu bertanggung jawab atas setiap
baris. Test yang lulus hanya memberi tahu bahwa test yang kamu punya masih
lulus, tidak lebih. Itu tidak memberi tahu bahwa sebuah test dihapus, bahwa
ada error baru yang diabaikan, atau bahwa kode melakukan apa yang diklaim
komentarnya.

## Dari mana diff-nya datang

Review butuh titik awal yang bersih. Sebelum memberi Claude sebuah tugas,
commit atau stash apa yang kamu punya ([Bab 05](05-why-version-control.html)).
Dengan begitu semua yang diubah Claude muncul di Git:

```bash
git diff --stat           # which files changed, and how much
git diff                  # every changed line
git diff -- '*_test.go'   # only the test files
git status                # new files, which git diff does not show
```

Di dalam session, `/diff` menampilkan perubahan di working tree, termasuk
edit yang baru saja dibuat Claude. Ini berguna selagi Claude masih bekerja.
Untuk review-nya sendiri, terminal atau tampilan diff di editor di samping
session lebih mudah dibaca, dan itu tampilan yang sama yang kamu pakai untuk
perubahan yang ditulis orang.

File baru tidak masuk `git diff` sampai di-stage. Jalankan `git status` dan
baca setiap file baru secara utuh.

## Urutan membaca

Baca diff dengan urutan ini. Setiap langkah murah dan menemukan jenis
masalah yang berbeda.

1. **Daftar file.** `git diff --stat` dulu. Bandingkan dengan tugasnya.
   Tugas tentang form snippet yang mengubah `style.css` dan `main.go`
   sudah melebar. Tanyakan kenapa sebelum membaca lebih jauh.
2. **Test-nya.** `git diff --stat -- '*_test.go'`. File test yang berubah
   butuh alasan. Test case yang dihapus, assertion yang dilonggarkan, atau
   `t.Skip` baru adalah tanda bahaya: itu cara termudah membuat run yang
   gagal menjadi lulus.
3. **Setiap hunk, dibandingkan dengan klaimnya.** Baca komentar atau pesan
   commit-nya, lalu kodenya, dan periksa bahwa kode melakukan apa yang
   dikatakan teksnya. Agent menulis komentar dengan penuh keyakinan.
4. **Kasus tepi.** Untuk setiap input baru: apa yang terjadi kalau kosong,
   negatif, sangat besar, atau bukan angka? Untuk setiap error baru: apakah
   dikembalikan, di-log, atau dibuang?
5. **Data lama.** Perubahan pada schema atau format yang disimpan akan
   bertemu baris yang sudah ada. Apa yang terjadi pada baris-baris itu?
6. **Jalankan.** Build, test, lalu pakai fiturnya dengan tangan sekali,
   termasuk satu input yang salah.

## Apa yang salah di diff agent

Masalah di bawah ini tidak khas Claude: orang juga menulisnya. Masalah ini
lebih sering muncul di diff agent karena agent bekerja cepat, ingin tugasnya
selesai, dan mengisi celah alih-alih bertanya.

| Masalah | Seperti apa wujudnya |
|---|---|
| Scope melebar | Variabel diganti nama, file diformat ulang, warna diubah, perbaikan "sekalian lewat". Masing-masing mungkin tidak apa-apa; bersama-sama mereka menyembunyikan perubahan yang kamu minta |
| API atau perilaku yang dikarang | Panggilan ke fungsi yang tidak ada (compiler menangkap yang ini), atau komentar yang mengklaim sebuah library melakukan sesuatu yang tidak dilakukannya (tidak ada yang menangkap yang ini) |
| Test yang diubah diam-diam | Test case dihapus, nilai yang diharapkan diubah agar cocok dengan output baru, test di-skip |
| Error yang ditelan | `_ = f()`, `x, _ := strconv.Atoi(s)`, `db.Exec` yang hasilnya diabaikan |
| Default karangan | Input kosong menjadi 7, 30, `:8080` atau `localhost` tanpa ada yang memutuskannya |
| Kode mati | Helper yang tidak dipanggil siapa pun, sering sisa percobaan sebelumnya di session yang sama |
| Validasi yang hilang | Field form baru yang langsung diteruskan ke database atau ke perhitungan |
| Kompatibilitas data | Kolom baru yang `NULL` untuk setiap baris yang sudah ada, dan query yang membuang baris-baris itu |

Default karangan perlu catatan. Kalau prompt tidak mengatakan apa yang
harus terjadi untuk nilai kosong, model memilih sesuatu yang masuk akal.
Hasilnya terlihat seperti keputusan, padahal tidak ada yang memutuskannya.
`CLAUDE.md` Snipbox dari [Bab 12](12-claude-md-and-memory.html) melarang ini,
dan review tetap memeriksanya: `CLAUDE.md` adalah context, bukan penegakan
aturan.

## Diff untuk di-review

`exercises/20/expiry.patch.txt` adalah perubahan pada Snipbox v1 dari jenis
yang dihasilkan agent dari prompt pendek:

```text
Add expiry to snippets: the new-snippet form gets a number of days,
and expired snippets are not shown.
```

Terapkan di sebuah branch dari v1 dan lihat daftar file-nya:

```bash
cp -r projects/03-snipbox-v1/finished snipbox-review
cd snipbox-review
git init -q && git add -A && git commit -qm "Snipbox v1"
git switch -c expiry
git apply ../exercises/20/expiry.patch.txt
git diff --stat
```

Output:

     handlers.go        | 14 +++++++++-----
     handlers_test.go   |  1 -
     static/style.css   |  4 ++--
     store.go           | 24 +++++++++++++++++-------
     store_test.go      | 12 ++++++------
     templates/new.html |  2 ++
     6 files changed, 36 insertions(+), 21 deletions(-)

(Path di perintah-perintah itu bergantung pada tempat kamu mengekstrak file
buku ini.)

Build dan test-nya baik-baik saja:

```bash
go vet ./... && go test ./...
```

Output:

    ok  	example.com/snipbox	0.009s

Sekarang urutan membacanya. Langkah 1: `static/style.css` berubah, dan
tugasnya tidak menyebut apa pun soal styling. Hunk-nya mengubah warna link
dan lebar halaman. Itu scope yang melebar: tidak salah, tetapi tidak
diminta, dan membuat perubahan sebenarnya lebih sulit dilihat. Hunk itu
masuk ke commit sendiri atau dibuang.

Langkah 2, test-nya:

```bash
git diff -- handlers_test.go
```

Output:

```diff
@@ -89,7 +89,6 @@ func TestCreateValidation(t *testing.T) {
 	}{
 		{"empty title", "", "body"},
 		{"empty body", "title", "   "},
-		{"long title", strings.Repeat("a", maxTitle+1), "body"},
 	}
```

Batas judul tidak berubah, jadi tidak ada alasan menghapus case ini.
Perubahan di `store_test.go` berbeda: perubahan itu menambahkan argumen
`days` yang baru ke panggilan yang sudah ada, yang memang diharuskan oleh
signature baru. Perubahan mekanis seperti ini tidak apa-apa; periksa bahwa
memang hanya mekanis.

Langkah 3, sebuah komentar dibandingkan dengan kodenya. Di `store.go`:

```go
	// Add the expires column. SQLite removes rows automatically once
	// their expires time has passed.
	db.Exec(`ALTER TABLE snippets ADD COLUMN expires TEXT`)
```

SQLite tidak punya fitur seperti itu. Kolom bernama `expires` sama saja
dengan kolom lain. Komentar itu adalah perilaku yang dikarang, dan baris di
bawahnya membuang sebuah error. Jalankan statement itu untuk kedua kalinya,
seperti yang terjadi setiap kali app di-restart:

```bash
sqlite3 snipbox.db "ALTER TABLE snippets ADD COLUMN expires TEXT"
```

Output:

    Error: in prepare, duplicate column name: expires

Patch itu sengaja mengabaikan error tersebut, karena error itu muncul di
setiap start. Patch itu juga mengabaikan setiap error lain yang bisa
dikembalikan statement itu, jadi migrasi yang gagal karena alasan sungguhan
tidak akan ketahuan.

Itu tiga temuan dari tiga langkah, tanpa menjalankan fiturnya. Patch itu
punya lebih banyak lagi: PR meminta kamu menemukannya, beserta cara
membuktikan masing-masing.

::: try-this
Terapkan patch-nya dan jalankan `git diff -- handlers.go`. Baca hanya empat
baris yang membaca field `expires`. Tulis setiap input yang membuat baris-baris
itu melakukan sesuatu yang tidak kamu harapkan. Lalu baca
[bagian berikutnya](#review-dengan-claude) dan bandingkan daftarmu dengan apa
yang ditemukan perintah review.
:::

## Review dengan Claude

Claude Code punya review bawaan. Di versi yang dipakai buku ini (2.1.348):

- `/code-review` me-review diff saat ini untuk mencari bug kebenaran
  (correctness). Perintah ini tidak melihat gaya penulisan. `/review` adalah
  perintah yang sama.
- Tingkat effort bisa ditulis di depan: `low`, `medium`, `high`, `xhigh`
  atau `max`. Tingkat yang lebih tinggi mencari lebih keras dan melaporkan
  lebih banyak, termasuk temuan yang kurang pasti, dan biayanya lebih besar.
  `ultra` menjalankan review mendalam di cloud. Tanpa tingkat, perintah ini
  memakai ulang tingkat yang terakhir kamu berikan.
- Sebuah target bisa menyusul: nomor pull request, branch, atau path.
- `--fix` menerapkan temuan ke working tree setelah review. `--comment`
  mengirim temuan sebagai komentar di pull request.

```text
/code-review high
```

Di model Claude Opus 5.5 dan yang lebih baru, di setiap tingkat kecuali
`max`, temuan kecil (nitpick) dan bug yang sudah ada sebelum perubahan
tidak dilaporkan kecuali kamu memintanya dengan `--include-nits` atau
`--include-pre-existing`. Jalankan `/help` untuk melihat opsi di versimu.

Perintah review membaca diff tanpa percakapan yang menghasilkannya. Itu
kekuatannya: ia tidak terikat pada alasan-alasan penulisnya. Itu juga
batasnya: ia tidak tahu apa yang kamu minta, jadi ia tidak bisa melihat
bahwa sebuah requirement terlewat atau bahwa `style.css` bukan bagian dari
tugas. Scope adalah bagianmu dalam review.

Jangan mulai dengan `--fix`. Baca temuannya dulu, putuskan mana yang nyata,
dan baru setelah itu biarkan Claude memperbaiki yang itu saja. Temuan adalah
klaim, dan klaim bisa salah.

## Review di session baru

Session yang menulis kode adalah reviewer terburuk untuk kode itu. Session
itu ingat kenapa setiap baris ada dan membaca diff dengan cara pandang itu.
Untuk perubahan yang penting, review di session baru: `/clear`, atau
terminal kedua dengan `claude` baru. Berikan tugasnya, bukan percakapannya:

```text
Review the uncommitted changes in this repository (git diff, and new
files from git status). The task was: "Add expiry to snippets: the
new-snippet form gets a number of days, and expired snippets are not
shown."

Report:
- anything in the diff that the task did not ask for
- changes to test files, and whether each is justified
- errors that are ignored
- inputs that are not validated, with an example value
- behavior that differs from what a comment or name claims
- what happens to snippets that existed before this change

Do not change any files. For each finding give file:line and a way to
reproduce it.
```

Baris terakhir itu penting. Review yang mengedit file mencampur menemukan
dan memperbaiki, dan diff berikutnya lebih sulit dibaca daripada yang
pertama.

## Pendapat kedua dari subagent

Di dalam session yang sedang berjalan, kamu bisa meminta review yang tidak
berbagi penalaran session itu:

```text
Use a subagent to review the current diff for correctness problems.
Give it the task description and the diff, not my reasons for the
design. Report its findings without fixing anything.
```

Subagent mulai hanya dengan apa yang diberikan kepadanya, jadi ia membaca
diff lebih seperti orang asing. [Bab 13](13-the-context-window.html)
membahas subagent sebagai cara menjaga context utama tetap kecil;
[Bab 33](33-extending-claude-code.html) menunjukkan cara membuat subagent
reviewer milikmu sendiri.

## Kamu yang memutuskan

Review menghasilkan daftar. Setiap item mendapat salah satu dari tiga
jawaban:

- **Terima**: temuannya nyata. Perbaiki, sebaiknya dengan test yang gagal
  sebelum perbaikan ([Bab 18](18-tests.html)).
- **Tolak**: temuannya salah, atau perilakunya memang disengaja. Kalau itu
  pertanyaan yang wajar, tuliskan di komentar atau di `CLAUDE.md`, supaya
  review berikutnya tidak mengangkatnya lagi.
- **Tanya**: kamu tidak bisa memastikan. Reproduksi dulu sebelum
  memutuskan.

Kalau diff secara keseluruhan salah (terlalu besar, pendekatannya keliru,
tugasnya tercampur), jangan perbaiki baris per baris. Buang dan minta lagi
dengan prompt yang lebih baik:

```bash
git restore .          # drop changes to tracked files
git clean -n           # list new untracked files that would be removed
```

Lalu hapus file-file baru yang tidak kamu inginkan. Percobaan kedua dengan
apa yang kamu pelajari dari yang pertama biasanya lebih cepat daripada
memperbaiki yang pertama.

::: warn
`git restore .` tidak bisa dibatalkan. Perintah ini menghapus perubahan
yang belum di-commit di working tree, termasuk perubahanmu sendiri.
Jalankan `git status` dulu.
:::

## PR (pekerjaan rumah)

File untuk PR ada di `exercises/20/`.

::: homework
### Soal 1 — Sisa patch expiry

Terapkan `exercises/20/expiry.patch.txt` ke salinan Snipbox v1 seperti yang
ditunjukkan di bab ini. Bab ini menemukan tiga masalah (scope yang melebar
di `style.css`, test case yang dihapus, perilaku karangan dengan error yang
diabaikan). Temukan setidaknya lima lagi. Untuk masing-masing, tulis file
dan barisnya, kategorinya dari tabel di bab ini, dan input yang
menunjukkannya.

### Soal 2 — Buktikan

Untuk tiga temuanmu, buktikan dengan perintah: jalankan app dengan patch
itu, buat snippet dengan `curl`, dan tunjukkan output yang salah. Salah
satunya harus melibatkan database yang dibuat v1 *sebelum* patch
diterapkan.

### Soal 3 — Prompt review

Tulis prompt yang akan kamu berikan ke session baru untuk me-review patch
expiry, tanpa melihat prompt di bab ini. Lalu bandingkan. Apa yang kamu
lewatkan, dan apakah itu berpengaruh untuk patch ini?

### Tantangan — Terima, tolak, tanya

Ambil daftarmu dari Soal 1 dan putuskan untuk setiap item: terima, tolak,
atau tanya. Untuk dua item yang diterima, tulis test yang gagal sebelum
perbaikan.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](20-reviewing-code-solutions.html).
