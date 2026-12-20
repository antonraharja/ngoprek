# 06. Dasar-dasar Git

Bab ini membahas perintah Git yang kamu pakai setiap hari: membuat
repository, menyimpan perubahan sebagai commit, dan membaca apa yang berubah.
Di akhir bab kamu bisa mengerjakan sendiri semua yang dilakukan Claude saat
kamu memintanya membuat commit, dan memeriksa apakah ia melakukannya dengan
benar.

Output di bab ini berasal dari repository sungguhan. Hash commit, tanggal,
dan path milikmu akan berbeda.

## Pengaturan sekali saja

Setiap commit mencatat nama dan email. Atur keduanya sekali per komputer:

```bash
git config --global user.name "Ana"
git config --global user.email "ana@example.com"
git config --global init.defaultBranch main
```

Baris ketiga membuat repository baru dimulai di branch bernama `main`. Tanpa
itu, versi Git yang lebih lama menamai branch pertama `master`. Keduanya
bisa; buku ini memakai `main`, yang juga dipakai GitHub untuk repository
baru.

Kalau kamu akan push ke GitHub (Bab 8), pakai alamat email akun GitHub-mu,
atau alamat `noreply` privat yang disediakan GitHub di pengaturan email-nya.
GitHub menghubungkan commit ke akunmu melalui alamat itu.

## Tiga tempat sebuah perubahan bisa berada

Git punya tiga tempat di mana satu versi sebuah file bisa berada:

1. **Working tree**: file-file di folder, seperti yang kamu dan Claude edit.
2. **Staging area** (disebut juga index): perubahan yang kamu pilih untuk
   commit berikutnya.
3. **Repository**: commit-commit.

Sebuah perubahan pindah dari working tree ke staging area dengan `git add`,
dan dari staging area ke sebuah commit dengan `git commit`. Staging area
memungkinkan kamu meng-commit sebagian dari yang berubah. Kalau Claude
memperbaiki sebuah bug dan sekaligus memformat ulang tiga file yang tidak
berhubungan, kamu bisa men-stage perbaikannya saja, meng-commit-nya, lalu
mengurus sisanya terpisah.

## Membuat repository

Buat folder untuk Snipbox, jadikan Go module dan repository Git:

```bash
mkdir snipbox
cd snipbox
git init
go mod init example.com/snipbox
```

Output:

    Initialized empty Git repository in /home/ana/snipbox/.git/
    go: creating new go.mod: module example.com/snipbox

`git init` membuat folder tersembunyi `.git`. Folder itu *adalah*
repository-nya: setiap commit dan branch tinggal di sana. Hapus folder itu dan
riwayatnya hilang, walaupun file di working tree tetap ada.

## git status

`git status` adalah perintah yang paling sering kamu jalankan. Perintah ini
menyebutkan kamu sedang di branch mana dan dalam keadaan apa setiap file
yang berubah:

```bash
git status
```

    On branch main

    No commits yet

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	go.mod

    nothing added to commit but untracked files present (use "git add" to track)

**Untracked** berarti Git melihat file itu tapi belum pernah menyimpannya.
Baca baris-baris di dalam tanda kurung: Git memberi tahu perintah
berikutnya.

Sekarang tambahkan `main.go`, build programnya, dan bayangkan app ini punya
database dan sebuah file berisi token rahasia, seperti yang nanti dimiliki
Snipbox:

```go
package main

import "fmt"

func main() {
	fmt.Println("snipbox")
}
```

```bash
go build -o snipbox .
```

Dengan `snipbox.db` kosong dan file `.env` juga di folder itu, `git status`
menampilkan:

    On branch main

    No commits yet

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	.env
    	go.mod
    	main.go
    	snipbox
    	snipbox.db

    nothing added to commit but untracked files present (use "git add" to track)

Tiga dari lima file ini tidak boleh pernah di-commit.

## .gitignore

`snipbox` adalah program hasil build. Program itu bisa di-build ulang dari
source kapan saja, ukurannya besar, dan berbeda di setiap sistem operasi.
`snipbox.db` adalah data lokalmu. `.env` berisi rahasia. File bernama
`.gitignore` menyuruh Git bertindak seolah file-file seperti itu tidak ada.

Buat `.gitignore` di root repository. File `exercises/06/dot-gitignore` berisi
versi yang dipakai buku ini; salin sebagai `.gitignore`:

```text
# Built program
/snipbox
/snipbox.exe

# Local databases, with SQLite's write-ahead log files
*.db
*.db-shm
*.db-wal

# Secrets and local settings. Keep an example file with fake values.
.env
.env.*
!.env.example

# Personal Claude Code files
CLAUDE.local.md
.claude/settings.local.json
.claude/worktrees/

# Test and coverage output
*.out
*.test
```

Aturannya:

- Satu baris adalah satu pola. `*.db` cocok dengan setiap file yang berakhiran
  `.db`, di folder mana pun.
- `/` di depan mengikat pola ke folder tempat `.gitignore` berada. `/snipbox`
  mengabaikan program di root, tapi tidak folder bernama `snipbox` yang lebih
  dalam.
- `!` di depan membuat pengecualian. `.env.*` mengabaikan `.env.production`,
  dan `!.env.example` tetap menyimpan `.env.example`, yang berisi nama-nama
  variabel dengan nilai palsu supaya orang lain tahu apa yang harus diisi.
- `#` memulai komentar.

Baris-baris Claude Code adalah file pribadi. `CLAUDE.local.md` berisi
catatanmu sendiri untuk Claude tentang project ini,
`.claude/settings.local.json` berisi permission yang kamu setujui untuk
dirimu sendiri (Bab 14), dan `.claude/worktrees/` adalah tempat
`claude --worktree` menaruh salinan kerja tambahan (Bab 07b). `CLAUDE.md` dan
`.claude/settings.json` yang dipakai bersama di-commit; Bab 12 dan Bab 14
menjelaskannya.

Setelah `.gitignore` disimpan, `git status` menampilkan:

    On branch main

    No commits yet

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	.gitignore
    	go.mod
    	main.go

    nothing added to commit but untracked files present (use "git add" to track)

::: warn
`.gitignore` hanya berpengaruh pada file yang belum dilacak Git. Kalau
sebuah file sudah pernah di-commit, menambahkannya ke `.gitignore` tidak
menghapusnya dari repository maupun dari riwayat. Bab 8 menunjukkan apa yang
harus dilakukan kalau file itu berisi rahasia.
:::

## git add dan git commit

Stage semua yang tidak diabaikan:

```bash
git add .
git status
```

    On branch main

    No commits yet

    Changes to be committed:
      (use "git rm --cached <file>..." to unstage)
    	new file:   .gitignore
    	new file:   go.mod
    	new file:   main.go

Lalu commit:

```bash
git commit -m "Start the snipbox module"
```

    [main (root-commit) 8f0b3c3] Start the snipbox module
     3 files changed, 23 insertions(+)
     create mode 100644 .gitignore
     create mode 100644 go.mod
     create mode 100644 main.go

`8f0b3c3` adalah awal dari **hash** commit itu, ID 40 karakter yang dibuat dari
isinya. Awalan mana pun yang unik, biasanya tujuh karakter, bisa dipakai
untuk menyebut commit tersebut.

`git add .` men-stage semua yang ada di folder saat ini. Untuk men-stage satu
file, sebutkan namanya: `git add main.go`. Sebelum `git add .`, jalankan
`git status` dan baca daftarnya. Itu kesempatan terakhirmu melihat sebelum
sesuatu masuk ke riwayat.

## git diff

Ubah `main.go` supaya program butuh sebuah argumen:

```go
package main

import (
	"fmt"
	"os"
)

func main() {
	if len(os.Args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: snipbox <name>")
		os.Exit(2)
	}
	fmt.Println("snipbox:", os.Args[1])
}
```

`git status` sekarang menulis `modified:   main.go` di bawah "Changes not
staged for commit". `git diff` menampilkan baris-barisnya:

```bash
git diff
```

```diff
diff --git a/main.go b/main.go
index 93f5307..58571e5 100644
--- a/main.go
+++ b/main.go
@@ -1,7 +1,14 @@
 package main
 
-import "fmt"
+import (
+	"fmt"
+	"os"
+)
 
 func main() {
-	fmt.Println("snipbox")
+	if len(os.Args) < 2 {
+		fmt.Fprintln(os.Stderr, "usage: snipbox <name>")
+		os.Exit(2)
+	}
+	fmt.Println("snipbox:", os.Args[1])
 }
```

Cara membacanya:

- `--- a/main.go` adalah versi lama, `+++ b/main.go` versi baru.
- `@@ -1,7 +1,14 @@` memulai sebuah **hunk**: baris lama 1 sampai 7 menjadi
  baris baru 1 sampai 14.
- Baris yang diawali `-` dihapus, baris dengan `+` ditambahkan, baris yang
  diawali spasi adalah konteks yang tidak berubah.

Setelah `git add main.go`, `git diff` biasa tidak mencetak apa-apa, karena
perintah itu membandingkan working tree dengan staging area, dan keduanya
sekarang sama. Untuk melihat apa yang sudah di-stage, pakai `--staged`:

```bash
git diff --staged --stat
```

     main.go | 11 +++++++++--
     1 file changed, 9 insertions(+), 2 deletions(-)

`--stat` memberi ringkasan per file. Hilangkan untuk melihat baris-barisnya.

| Perintah | Membandingkan |
|---|---|
| `git diff` | working tree dengan staging area: yang belum kamu stage |
| `git diff --staged` | staging area dengan commit terakhir: yang akan di-commit |
| `git diff HEAD` | working tree dengan commit terakhir: semua sejak commit terakhir |

`HEAD` berarti commit tempat kamu berada. `HEAD~1` adalah commit sebelumnya,
`HEAD~2` sebelumnya lagi.

::: try-this
Setelah perubahan berikutnya dari Claude di project mana pun, jalankan
`git diff --stat` dulu. Kalau daftar file-nya mengejutkan, tanyakan ke Claude
mengapa setiap file berubah sebelum kamu membaca baris-barisnya.
:::

## Pesan commit

Pesan commit punya **baris subjek**, satu baris kosong, dan **body** yang
opsional:

```text
Require a name argument

Print a usage line to stderr and exit with status 2 when no argument
is given, instead of printing an empty name.
```

Untuk menulis pesan dengan body, jalankan `git commit` tanpa `-m`. Git
membuka editor-mu; simpan dan tutup untuk meng-commit. (Atur editor dengan
`git config --global core.editor "code --wait"` untuk VS Code, atau `nano`,
`vim`, dan sebagainya.)

Konvensi yang diikuti kebanyakan project:

- Subjek menyebutkan apa yang dilakukan commit itu, dalam bentuk perintah:
  "Add", "Fix", "Remove", seolah melengkapi kalimat "This commit will ...".
- Subjeknya pendek: sekitar 50 karakter, tidak pernah lebih dari sekitar 72,
  karena banyak alat memotongnya.
- Body menjelaskan *mengapa*, dan apa pun yang tidak bisa dilihat reviewer
  dari diff: bug yang diperbaiki, trade-off yang dipilih, apa yang sudah
  di-test.
- Satu commit, satu perubahan. Kalau subjeknya butuh kata "and", mungkin itu
  dua commit.

Pesan commit di buku ini ditulis dalam bahasa Inggris, seperti kebanyakan
project. Bab 9 menambahkan konvensi untuk pull request.

## Membaca riwayat

`git log` menampilkan daftar commit, yang terbaru lebih dulu:

```bash
git log
```

    commit 15cc46c05fff534d08bd9f0e1d64e7360dd9de66
    Author: Ana <ana@example.com>
    Date:   Tue Dec 1 09:20:00 2026 +0700

        Require a name argument

        Print a usage line to stderr and exit with status 2 when no argument
        is given, instead of printing an empty name.

    commit 8f0b3c37356e848eda7e89a4efcd8bcccaf7b86a
    Author: Ana <ana@example.com>
    Date:   Tue Dec 1 09:00:00 2026 +0700

        Start the snipbox module

Lebih ringkas, satu baris per commit:

```bash
git log --oneline
```

    15cc46c Require a name argument
    8f0b3c3 Start the snipbox module

`git show` menampilkan satu commit: pesannya dan diff-nya. `--stat` menampilkan
daftar file, bukan baris-barisnya:

```bash
git show --stat HEAD
```

    commit 15cc46c05fff534d08bd9f0e1d64e7360dd9de66
    Author: Ana <ana@example.com>
    Date:   Tue Dec 1 09:20:00 2026 +0700

        Require a name argument

        Print a usage line to stderr and exit with status 2 when no argument
        is given, instead of printing an empty name.

     main.go | 11 +++++++++--
     1 file changed, 9 insertions(+), 2 deletions(-)

`git show <commit>:<file>` mencetak sebuah file seperti di commit itu, tanpa
mengubah apa pun di folder:

```bash
git show HEAD~1:main.go
```

```go
package main

import "fmt"

func main() {
	fmt.Println("snipbox")
}
```

Dua perintah lagi menjawab "baris ini datang dari mana?":

```bash
git log -S "os.Exit(2)" --oneline
```

    15cc46c Require a name argument

`-S` mencari commit yang menambahkan atau menghapus teks yang diberikan.

```bash
git blame -L 9,12 main.go
```

    15cc46c0 (Ana 2026-12-01 09:20:00 +0700  9) 	if len(os.Args) < 2 {
    15cc46c0 (Ana 2026-12-01 09:20:00 +0700 10) 		fmt.Fprintln(os.Stderr, "usage: snipbox <name>")
    15cc46c0 (Ana 2026-12-01 09:20:00 +0700 11) 		os.Exit(2)
    15cc46c0 (Ana 2026-12-01 09:20:00 +0700 12) 	}

`blame` menunjukkan, untuk setiap baris, commit terakhir yang mengubahnya.

## Yang tidak boleh di-commit

Selain yang sudah dicakup `.gitignore`:

- **Rahasia**: password, API key, token, private key, connection string yang
  berisi password. Begitu di-push, anggap semuanya sudah publik (Bab 8).
- **File hasil generate** yang bisa dibuat ulang oleh build: binary, laporan
  coverage. Pengecualian: `go.sum` dihasilkan otomatis, tapi tetap di-commit,
  karena file itu mengunci versi dependency yang persis.
- **File binary besar**: video, dataset, dump database. Git menyimpan setiap
  versi selamanya, dan repository membesar dengan setiap versi.
- **Pengaturan pribadi**: folder editor seperti `.idea/` atau
  `.vscode/settings.json` pribadi, dan file Claude Code pribadi di atas.
  Pengaturan editor bersama yang disepakati seluruh tim boleh di-commit.

## Meminta Claude membuat commit

Claude Code menjalankan Git sendiri. Quickstart Claude Code memakai prompt
seperti ini:

```text
Commit my changes with a descriptive message.
```

Claude biasanya lalu menjalankan `git status` dan `git diff` untuk melihat apa
yang berubah, men-stage file, menulis pesan dari apa yang dibacanya, dan
menjalankan `git commit`. Di permission mode default, Claude bertanya sebelum
menjalankan setiap perintah, jadi kamu melihat setiap `git add` dan
`git commit` sebelum dijalankan. Bab 14 menunjukkan cara mengizinkan beberapa
perintah tanpa bertanya.

Commit yang dibuat Claude adalah commit biasa. Periksa dengan cara yang sama
seperti commit-mu sendiri:

```bash
git show --stat HEAD
```

Perhatikan:

1. **File yang tepat.** Apakah ada sesuatu yang tidak kamu harapkan: database,
   binary hasil build, `.env`, file test yang ditulis Claude untuk dirinya
   sendiri lalu lupa dihapus? Apakah ada yang hilang?
2. **Pesan yang akurat.** Claude menulis pesan dari diff dan dari percakapan.
   Pesan itu bisa menggambarkan apa yang kamu *minta*, bukan apa yang
   *dilakukan* diff, terutama setelah session yang panjang. Bandingkan
   subjeknya dengan diff.
3. **Satu perubahan.** Kalau session-nya melantur ke tiga topik, satu commit
   besar sulit di-review dan sulit di-revert. Minta commit terpisah.

Claude Code bisa menambahkan baris trailer ke pesan yang menyebut Claude
sebagai co-author. Setting `attribution` mengubah atau menyembunyikannya
(Bab 14 menunjukkan tempat setting disimpan). Apakah kamu mempertahankannya
adalah keputusan project; sebagian tim ingin melihat commit mana yang ditulis
oleh agent.

Prompt yang lebih tepat memberimu kontrol lebih. File
`exercises/06/prompts.txt` mengumpulkan prompt-prompt ini:

```text
Commit only main.go and go.mod. Leave the other changes unstaged.
```

```text
Stage the changes and show me the commit message you would use.
Do not commit until I say yes.
```

Kalau sebuah commit salah dan belum kamu push, Bab 07a menunjukkan cara
memperbaikinya.

::: try-this
Buat perubahan kecil di `main.go`, lalu minta Claude meng-commit-nya. Sebelum
kamu menyetujui perintah `git commit`, baca pesannya di prompt persetujuan.
Setelah commit, jalankan `git show --stat HEAD` dan bandingkan.
:::

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [06a Membaca riwayat dan staging per bagian](06a-reading-history.html)

## PR (pekerjaan rumah)

File-nya ada di `exercises/06/homework/`.

::: homework
### Soal 1 — Baca status-nya

`exercises/06/homework/01-status.txt` berisi output `git status`. Untuk setiap
file, tulis keadaannya: untracked, diubah tapi belum di-stage, sudah
di-stage, atau diabaikan. Satu file berada di dua keadaan sekaligus;
jelaskan bagaimana bisa. Lalu tulis perintah yang akan memasukkan semua
perubahan ke commit berikutnya.

### Soal 2 — Tulis sebuah .gitignore

`exercises/06/homework/02-files.txt` berisi daftar file di sebuah project Go.
Tulis `.gitignore` yang menyingkirkan setiap file yang tidak boleh di-commit,
dan tidak lebih dari itu.

### Soal 3 — Tulis pesannya

`exercises/06/homework/03-change.diff.txt` berisi sebuah diff. Tulis pesan
commit untuknya: subjek dan body.

### Soal 4 — Periksa commit buatan Claude

Di sebuah repository latihan, buat dua perubahan yang tidak berhubungan
(misalnya, ubah teks yang dicetak `main.go`, dan tambahkan satu baris ke
`readme.md`). Minta Claude meng-commit-nya. Lalu jawab dengan perintah Git,
bukan dengan bertanya ke Claude: berapa commit yang dibuat, file apa saja di
masing-masing, dan apakah setiap subjek cocok dengan diff-nya?

### Tantangan — Siapa yang mengubahnya

Di repository mana pun yang punya riwayat (milikmu sendiri, atau project yang
kamu clone), pilih sebuah baris dan temukan commit yang memasukkannya, dengan
`git blame` dan `git log -S`. Apakah keduanya sepakat? Kapan tidak?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](06-git-basics-solutions.html).
