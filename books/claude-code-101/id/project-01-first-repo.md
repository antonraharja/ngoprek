# Mini-proyek Bagian 2: Repository pertama

Snipbox, app yang kamu bangun di sisa buku ini, dimulai di sini sebagai Go
module kosong di sebuah repository Git, terhubung ke GitHub, dengan `main`
yang dilindungi dan satu pull request yang sudah di-merge. Belum ada yang
berjalan. Yang kamu siapkan sekarang adalah jaring pengaman untuk setiap
perubahan yang dibuat Claude nanti.

::: note
Seperti di Bab 8 dan 9, langkah-langkah GitHub tidak dijalankan untuk buku
ini.
:::

## Apa yang harus dibuat

1. Repository lokal `snipbox` dengan Go module `example.com/snipbox`,
   sebuah `.gitignore` dan sebuah `readme.md`, dalam satu commit pertama di
   `main`.
2. Repository GitHub private berisi commit itu, diatur sebagai `origin`.
3. Branch protection untuk `main`: block force pushes, restrict deletions,
   require a pull request before merging.
4. Branch `add-pr-template` yang menambahkan
   `.github/pull_request_template.md`, dibuka sebagai pull request oleh
   Claude, di-review olehmu, lalu di-merge.
5. Keadaan bersih di akhir: `main` lokal sama dengan `origin/main`, branch-nya
   terhapus di kedua tempat.

## File

Di `projects/01-first-repo/`:

- `projects/01-first-repo/dot-gitignore`: `.gitignore` dari Bab 6. Salin ke
  repository sebagai `.gitignore`.
- `projects/01-first-repo/readme.md`: readme untuk disesuaikan. Isi baris
  license-nya, atau biarkan untuk Bab 31.
- `projects/01-first-repo/pull-request-template.md`: template dari Bab 9,
  untuk langkah 4.
- `projects/01-first-repo/prompts.txt`: prompt untuk langkah-langkah yang
  memakai Claude.
- `projects/01-first-repo/checklist.md`: apa arti "selesai", baris demi
  baris.

## Langkah-langkah

### 1. Repository lokal (manual)

```bash
mkdir snipbox
cd snipbox
git init
go mod init example.com/snipbox
```

Salin `dot-gitignore` sebagai `.gitignore` dan `readme.md` sebagai
`readme.md`. Lalu periksa bahwa `.gitignore` bekerja sebelum commit pertama:
buat file-file yang seharusnya disembunyikannya, dan lihat `git status`.

```bash
touch snipbox.db .env
git status
```

Hanya `.gitignore`, `go.mod`, dan `readme.md` yang seharusnya tercantum. Hapus
kedua file uji itu, lalu commit:

```bash
rm snipbox.db .env
git add .gitignore go.mod readme.md
git commit -m "Start the snipbox module"
```

### 2. GitHub (manual)

Login dengan `gh auth login` (atau siapkan SSH key), lalu buat repository
private dan push:

```bash
gh repo create snipbox --private --source=. --remote=origin --push
```

Kerjakan langkah ini sendiri, bukan dengan Claude. Ini pertama kalinya kode
meninggalkan komputermu, dan kamu harus melihat setiap perintahnya.

### 3. Lindungi main (manual, di GitHub)

Di pengaturan repository, tambahkan branch protection rule atau ruleset untuk
`main`: block force pushes, restrict deletions, require a pull request before
merging. Biarkan "require approvals" mati; kamu tidak bisa menyetujui pull
request-mu sendiri.

### 4. Branch-nya (Claude)

Jalankan Claude Code di folder `snipbox` dan pakai prompt pertama dari
`prompts.txt`. Prompt itu meminta Claude membuat branch, menyalin template ke
`.github/pull_request_template.md`, lalu commit. Setujui setiap perintah hanya
setelah membacanya.

Periksa hasilnya sendiri:

```bash
git branch
git log --oneline main..add-pr-template
git show --stat HEAD
```

### 5. Pull request (Claude, lalu kamu)

Minta judul dan deskripsinya ke Claude lebih dulu, tanpa push (prompt kedua).
Baca. Lalu biarkan Claude push dan menjalankan `gh pr create`.

Di GitHub, buka pull request-nya dan baca tab "Files changed". Karena `main`
sekarang mewajibkan pull request, inilah satu-satunya jalan perubahan itu bisa
sampai ke `main`. Merge dengan "Squash and merge".

### 6. Bersih-bersih (manual, atau prompt terakhir)

```bash
git switch main
git pull
git branch -D add-pr-template
git fetch --prune
git branch -a
```

`git fetch --prune` menghapus `origin/add-pr-template` dari daftar lokalmu
begitu branch itu hilang di GitHub. Kalau GitHub tidak menghapusnya,
`git push origin --delete add-pr-template` yang melakukannya.

## Petunjuk

- Kalau `git status` mencantumkan database atau `.env` di langkah 1,
  `.gitignore`-nya tidak berada di root repository, atau masih bernama
  `dot-gitignore`.
- Kalau push pertama ditolak, repository GitHub-nya dibuat dengan README atau
  license. Lihat solusi Bab 8, Soal 1.
- Kalau Claude push langsung ke `main` dan push-nya ditolak, perlindungannya
  bekerja. Minta Claude push branch-nya saja.

## Yang belum bisa kamu pakai

Setting Claude Code (Bab 14) belum diatur, jadi Claude bertanya sebelum setiap
perintah. Itu memang disengaja untuk project ini: kamu melihat setiap perintah
Git dan `gh` yang dijalankannya. Belum ada `CLAUDE.md`; Bab 12 menambahkannya,
termasuk konvensi pesan commit dari readme.

## Selesai?

Telusuri `checklist.md`. Setiap baris dicek dengan sebuah perintah, bukan
dengan bertanya ke Claude apakah sudah selesai. Lanjut ke
[Bab 10](10-writing-prompts.html).
