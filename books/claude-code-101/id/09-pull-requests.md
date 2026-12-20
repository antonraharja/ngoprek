# 09. Pull request

**Pull request** (PR) adalah permintaan untuk me-merge satu branch ke branch
lain, dengan halaman di GitHub tempat perubahannya ditampilkan, didiskusikan,
di-test, dan akhirnya di-merge. Tim memakai pull request supaya tidak ada
perubahan yang sampai ke `main` tanpa dilihat seseorang. Saat kamu bekerja
sendirian dengan Claude, seseorang itu adalah kamu, dan pull request tetap
berguna: tempat yang tetap untuk membaca seluruh perubahan sekaligus,
menjalankan test-nya, dan, mulai Bab 32, membiarkan Claude me-review-nya di
GitHub Actions.

::: note
Langkah-langkah GitHub di bab ini (membuka, me-review, dan me-merge pull
request, issue, branch protection, output `gh`) tidak dijalankan untuk buku
ini. Semuanya dideskripsikan, dan output `gh` tidak ditampilkan. Perintah
`git` dan output-nya berasal dari run sungguhan terhadap remote latihan di
folder lokal, seperti di Bab 8.
:::

## Alurnya

1. Mulai dari `main` yang terbaru: `git switch main`, `git pull`.
2. Buat branch untuk satu perubahan: `git switch -c limit-name-length`.
3. Commit perubahannya, dalam satu atau beberapa commit.
4. Push branch-nya.
5. Buka pull request dari branch itu ke `main`.
6. Review: baca diff-nya, jalankan test, beri komentar, push commit tambahan.
7. Merge.
8. Hapus branch-nya, dan perbarui `main` lokalmu.

Langkah 1 sampai 4 adalah Git dari Bab 6 sampai 8. Push branch baru sama
dengan push `main`:

```bash
git push -u origin limit-name-length
```

    To ../remote.git
     * [new branch]      limit-name-length -> limit-name-length
    branch 'limit-name-length' set up to track 'origin/limit-name-length'.

Saat kamu push branch baru ke GitHub, balasannya biasanya menyertakan baris
`remote:` berisi link untuk membuka pull request untuk branch itu.

## Isi pull request

Pull request membandingkan branch dengan base-nya, `main`. Sebelum membukanya,
lihat apa yang akan ditampilkan:

```bash
git log --oneline main..limit-name-length
git diff --stat main...limit-name-length
```

    6076bd0 Test the name length limit
    1526040 Limit the name to 32 characters
     main.go      | 10 +++++++++-
     main_test.go | 18 ++++++++++++++++++
     2 files changed, 27 insertions(+), 1 deletion(-)

Dua titik dan tiga titik artinya berbeda:

- `main..branch` di `git log`: commit di `branch` yang tidak ada di `main`.
- `main...branch` di `git diff`: perubahan di `branch` sejak ia memisah dari
  `main`. Inilah yang ditampilkan GitHub sebagai diff pull request. Commit yang
  masuk ke `main` sementara itu tidak ikut, karena bukan bagian dari
  perubahanmu.

## Membuka pull request

Di GitHub, halaman repository menawarkan "Compare & pull request" untuk branch
yang baru di-push. Pilih base-nya (`main`) dan branch-nya, tulis judul dan
deskripsi, lalu buat.

Dengan `gh`:

```bash
gh pr create --base main --title "Limit the name argument to 32 characters" --body-file pr.md
```

Tanpa `--title` dan `--body` atau `--body-file`, `gh pr create` menanyakannya.
`--fill` mengambil judul dan body dari commit-commit. `--draft` membuka draft
pull request: terlihat, tapi ditandai belum siap di-review dan tidak bisa
di-merge sampai kamu menandainya siap.

### Deskripsinya

Judul adalah subjek commit untuk seluruh perubahan. Deskripsi ditujukan untuk
reviewer, yang tahu lebih sedikit daripada kamu tentang mengapa kamu
melakukannya. Sebuah template, juga ada di
`exercises/09/pull-request-template.md`:

```markdown
## What

One or two sentences: what this pull request changes.

## Why

The problem it solves, or the issue it closes (Fixes #NN).

## How it was tested

- Commands run, for example `go test ./...`
- Manual checks

## Notes for the reviewer

Anything risky, anything left for later, anything you are unsure about.
```

Kalau disimpan sebagai `.github/pull_request_template.md` di repository, GitHub
memasukkannya ke kolom deskripsi setiap pull request baru.

"How it was tested" adalah bagian yang paling penting untuk kode yang ditulis
agent. "Claude bilang test-nya lulus" bukanlah testing. Sebutkan perintah yang
*kamu* jalankan dan apa yang kamu periksa secara manual.

## Meminta Claude membuka pull request

Claude Code membuka pull request dengan `gh pr create`. Contoh prompt di
quickstart-nya sesingkat ini:

```text
create a pr
```

Claude lalu melihat branch, commit, dan diff-nya, mem-push branch kalau
perlu, menulis judul dan deskripsi, dan menjalankan `gh pr create`. Claude
Code menghubungkan session ke pull request yang dibuatnya, dan
`claude --from-pr <number or URL>` menemukan session itu lagi nanti, sehingga
kamu bisa melanjutkan dengan context yang sama saat komentar review datang.

Beri bahan yang lebih banyak:

```text
Push this branch and create a pr against main. Use the template in
.github/pull_request_template.md for the description. Under "How it
was tested", list only commands you actually ran in this session.
```

Lalu periksa apa yang ditulisnya, di GitHub atau dengan `gh pr view`.
Masalah yang biasa muncul:

- Deskripsinya berisi langkah-langkah percakapan, bukan perubahannya
  ("First I read handlers.go, then ...").
- Deskripsinya mengklaim test yang tidak dijalankan, atau dijalankan sebelum
  edit terakhir.
- Deskripsinya melewatkan sesuatu yang penting bagi reviewer, misalnya
  perubahan schema atau dependency baru, karena itu bukan topik utama
  session-nya.

Kalau kamu ingin membaca deskripsinya sebelum apa pun di-push:

```text
Show me the pull request title and description you would use. Do not
push and do not create the pull request yet.
```

## Me-review pull request

Di GitHub, tab "Files changed" menampilkan diff-nya. Kamu bisa berkomentar di
sebuah baris, menyarankan perubahan, dan menyelesaikan review dengan
"Comment", "Approve", atau "Request changes". Untuk menjawab review, commit di
branch yang sama lalu push; pull request-nya ikut ter-update.

Membaca diff di browser tidak sama dengan menjalankan kodenya. Checkout pull
request-nya secara lokal:

```bash
gh pr checkout 14
go test ./...
```

`gh pr checkout` mengambil branch pull request itu dan pindah ke sana;
`gh pr diff 14` mencetak diff-nya.

Claude juga bisa me-review pull request. Bagian 5 membahasnya dengan benar;
versi singkatnya, `/code-review` (alias `/review`) menerima nomor pull
request:

```text
/code-review 14
```

dan melaporkan kemungkinan bug di perubahan itu. Bab 20 menjelaskan
level-levelnya dan cara membaca temuannya.

## Merge

GitHub menawarkan tiga cara me-merge pull request, dan pengaturan repository
menentukan mana yang diizinkan:

| Cara | Yang masuk ke `main` | Cocok untuk |
|---|---|---|
| Merge commit | Semua commit branch, plus satu merge commit | Mempertahankan setiap commit apa adanya |
| Squash and merge | Satu commit baru berisi semua perubahan | Branch dengan commit "WIP" dan "fix typo" |
| Rebase and merge | Commit-commit branch, diputar ulang di atas `main`, tanpa merge commit | Branch yang commit-nya sudah rapi |

Squash and merge adalah pilihan yang umum saat agent yang mengerjakan: branch
bisa berisi banyak commit kecil, dan `main` mendapat satu commit per pull
request, dengan judul pull request sebagai subjeknya.

Setelah merge, bersihkan:

```bash
git switch main
git pull
git branch -d limit-name-length
```

GitHub bisa menghapus branch di remote dengan tombol di pull request yang
sudah di-merge, atau otomatis kalau pengaturan repository-nya aktif. Dari
baris perintah:

```bash
git push origin --delete limit-name-length
```

    To ../remote.git
     - [deleted]         limit-name-length

::: note
Setelah squash merge, `git branch -d` bisa menolak menghapus branch lokal,
karena commit-commitnya tidak ada di `main` (commit hasil squash adalah commit
baru). Pastikan pull request-nya sudah di-merge, lalu pakai `git branch -D`.
:::

## Issue

**Issue** adalah catatan bernomor di repository: laporan bug, permintaan
fitur, sebuah tugas. Pull request berbagi penomoran yang sama.

```bash
gh issue create --title "Long names break the layout" --body "..."
gh issue list
gh issue view 12
```

Pesan commit atau deskripsi pull request yang berisi `Fixes #12` (atau
`Closes #12`, `Resolves #12`) menutup issue 12 saat di-merge ke default
branch, dan menghubungkan keduanya.

Issue adalah input yang berguna untuk Claude, karena berisi pernyataan
masalah secara tertulis:

```text
Read issue 12 with gh issue view 12 and propose a plan. Do not change
any files yet.
```

Teks di issue dan komentar pull request bisa ditulis oleh siapa pun yang bisa
membukanya; di repository public, itu berarti siapa saja. Claude membacanya
sebagai input, dan instruksi yang disembunyikan di sebuah issue tetaplah
teks dari orang asing. Baca issue-nya sendiri sebelum menyerahkannya ke
Claude, dan biarkan prompt permission tetap aktif untuk perintah yang
diusulkan session seperti itu.

## Konvensi pesan commit

Bab 6 memberi aturan dasarnya: subjek berbentuk perintah sekitar 50 karakter,
satu baris kosong, body yang menjelaskan mengapa. Sebagian project menambahkan
struktur di atasnya. Yang umum adalah **Conventional Commits**, yang memulai
subjek dengan sebuah tipe:

```text
feat: let owners delete their snippets
fix: return 404 for a snippet id that is not a number
docs: describe the -db flag in the readme
```

Alat-alat lalu bisa membuat changelog dan menentukan nomor versi dari riwayat
(Bab 31 membahas versi). Apakah kamu memakainya adalah keputusan project. Yang
penting, project punya satu konvensi dan Claude mengetahuinya: tulis di
`CLAUDE.md` project (Bab 12), dan Claude mengikutinya saat membuat commit.

## Melindungi main

Dengan adanya remote, `main` bisa diubah oleh push dari clone mana pun,
termasuk push oleh Claude di session tempat kamu menyetujui `git push` tanpa
membacanya. Branch protection GitHub (di repository yang lebih baru, sebuah
"ruleset") memungkinkan kamu mengatur aturan untuk `main` di pengaturan
repository. Yang berguna:

- **Require a pull request before merging**: tidak ada push langsung; setiap
  perubahan lewat pull request.
- **Require approvals**: sejumlah reviewer harus menyetujui. Untuk project
  pribadi ini tidak mungkin di pull request milikmu sendiri; biarkan mati.
- **Require status checks to pass**: test dari CI (Bab 32) harus hijau
  sebelum merge.
- **Block force pushes** dan **restrict deletions**: tidak ada yang bisa
  menulis ulang atau menghapus `main`. Aktifkan keduanya di setiap repository.

Untuk project pribadi, "block force pushes", "restrict deletions" dan, begitu
CI ada, "require status checks" sudah memberi sebagian besar perlindungan.
"Require a pull request" layak diaktifkan begitu Claude melakukan push
untukmu: dengan begitu push yang keliru hanya bisa membuat branch, tidak
mengubah `main`.

::: try-this
Di sebuah repository latihan di GitHub, buat branch, commit perubahan kecil,
push, dan buka pull request dengan `gh pr create`. Merge dengan "Squash and
merge". Lalu perbarui `main` lokalmu dan lihat `git log --oneline`: branch-nya
menjadi berapa commit?
:::

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [09a Pull request selama review](09a-a-pull-request-in-review.html)

## PR (pekerjaan rumah)

File-nya ada di `exercises/09/homework/`. Prompt untuk bab ini ada di
`exercises/09/prompts.txt`.

::: homework
### Soal 1 — Tulis deskripsinya

`exercises/09/homework/01-branch.txt` berisi commit dan diff sebuah branch.
Tulis judul dan deskripsi pull request-nya, memakai template dari bab ini.

### Soal 2 — Perbaiki pesannya

`exercises/09/homework/02-messages.txt` berisi tujuh subjek commit dari sebuah
branch. Tulis ulang semuanya.

### Soal 3 — Aturan untuk main

Pilih aturan branch protection untuk `main` di setiap kasus, dan jelaskan
alasannya:

1. Repository Snipbox milikmu sendiri. Hanya kamu yang push. Claude membuka
   pull request untukmu. Belum ada CI.
2. Tim berisi empat orang. CI menjalankan `go test` di setiap pull request.
   Claude di GitHub Actions berkomentar di pull request.

### Soal 4 — Seluruh alur

Di repository Snipbox-mu dari Bab 8: buat branch, tambahkan `readme.md` yang
menjelaskan apa itu Snipbox dan cara menjalankannya, push, buka pull request,
merge, lalu bersihkan branch lokal maupun branch di remote. Catat setiap
perintahnya.

### Tantangan — Deskripsi buatan Claude

Buat perubahan kecil di sebuah branch, lalu minta Claude menunjukkan judul dan
deskripsi pull request yang akan dipakainya, tanpa push. Bandingkan dengan
diff-nya (`git diff main...HEAD`). Catat setiap klaim di deskripsi itu, dan
tandai masing-masing sebagai sudah dicek terhadap diff, sudah dicek dengan
menjalankan sesuatu, atau belum dicek.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](09-pull-requests-solutions.html).
