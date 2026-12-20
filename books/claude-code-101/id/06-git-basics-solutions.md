# 06. Dasar-dasar Git — Solusi PR

File solusi ada di `exercises/06/homework/solutions/`.

## Soal 1 — Baca status-nya

**Cara memikirkannya.** `git status` punya paling banyak tiga bagian. Setiap
bagian adalah satu keadaan. Sebuah file bisa muncul di dua bagian kalau
sebagian perubahannya sudah di-stage dan sebagian belum. File yang tidak
muncul di bagian mana pun berarti tidak berubah sejak commit terakhir, atau
diabaikan.

**Solusi.**

| File | Keadaan |
|---|---|
| `store.go` | sudah di-stage (file baru) |
| `handlers.go` | sudah di-stage **dan** diubah tapi belum di-stage |
| `main.go` | diubah tapi belum di-stage |
| `store_test.go` | untracked |
| `snipbox`, `snipbox.db`, `.env` | diabaikan (tidak tercantum, dan harus ada di `.gitignore`) |
| `go.mod`, `.gitignore` | tidak berubah sejak commit terakhir |

`handlers.go` berada di dua keadaan karena file itu diubah, di-stage dengan
`git add`, lalu diubah lagi. Staging area menyimpan perubahan pertama.
Perubahan kedua hanya ada di working tree. Commit yang dibuat sekarang akan
berisi perubahan pertama, tidak yang kedua.

Untuk memasukkan semuanya ke commit berikutnya:

```bash
git add handlers.go main.go store_test.go
git commit
```

`git add .` juga bisa di sini, *asalkan* `.gitignore` benar-benar mencakup
binary, database, dan `.env`. "Asalkan" itulah alasan menyebutkan nama file
adalah kebiasaan yang lebih aman kalau kamu tidak yakin.

**Kesalahan yang sering terjadi.**

- Membaca "Changes to be committed" untuk `handlers.go` lalu mengira seluruh
  file sudah di-stage. Jalankan `git diff --staged handlers.go` dan
  `git diff handlers.go` untuk melihat kedua bagiannya.
- Menganggap file yang diabaikan sebagai untracked. File untracked tercantum;
  file yang diabaikan tidak.

## Soal 2 — Tulis sebuah .gitignore

**Cara memikirkannya.** Untuk setiap file, ajukan dua pertanyaan. Bisakah file
ini dibuat ulang dari file lain? Apakah file ini berisi sesuatu yang pribadi?
Kalau salah satu jawabannya ya, abaikan. File source, template, style,
`go.mod`, `go.sum`, `CLAUDE.md`, dan `.env.example` tetap ada.

**Solusi.** `exercises/06/homework/solutions/02-dot-gitignore`:

```text
# Built program
/snipbox
/snipbox.exe

# SQLite database and its side files
*.db
*.db-wal
*.db-shm

# Secrets; the example file with fake values is committed
.env
!.env.example

# Coverage output
*.out

# Personal Claude Code notes
CLAUDE.local.md
```

`!.env.example` sebenarnya tidak wajib di sini, karena `.env` saja tidak
cocok dengan `.env.example`. Baris itu jadi perlu begitu seseorang
menambahkan pola seperti `.env.*`, jadi tidak ada ruginya disimpan.

**Kesalahan yang sering terjadi.**

- Mengabaikan `go.sum`. File itu dihasilkan otomatis, tapi mencatat versi dan
  checksum dependency yang persis, jadi di-commit.
- Mengabaikan `CLAUDE.md`. Itu file instruksi project bersama dan tempatnya di
  repository. `CLAUDE.local.md` adalah yang pribadi.
- Menulis `snipbox` tanpa `/`. Itu juga mengabaikan folder atau file bernama
  `snipbox` di mana pun di dalam tree, misalnya folder `cmd/snipbox/` di masa
  depan yang berisi source code.

## Soal 3 — Tulis pesannya

**Cara memikirkannya.** Baca diff-nya untuk tahu *apa* yang dilakukan: menambah
import `strings`, memangkas spasi argumen, dan keluar dengan error kalau
hasilnya kosong. Lalu tanyakan *mengapa*: argumen yang isinya hanya spasi
dulu mencetak `snipbox: ` tanpa apa-apa sesudahnya.

**Solusi.** `exercises/06/homework/solutions/03-commit-message.txt`:

```text
Reject a blank name argument

Trim spaces from the argument and exit with status 2 and a message on
stderr when nothing is left, so that "snipbox ' '" no longer prints
"snipbox: " with an empty name.
```

**Kesalahan yang sering terjadi.**

- "Update main.go". Nama file sudah ada di diff; subjek harus menyebutkan
  perubahan perilakunya.
- "Added validation and trimming and an import". Bentuk lampau, dan berupa
  daftar edit, bukan satu tujuan.
- Body yang mengulang kode. "Call strings.TrimSpace on os.Args[1]" tidak
  memberi tahu pembaca apa pun yang tidak sudah ada di diff.

## Soal 4 — Periksa commit buatan Claude

**Cara memikirkannya.** Jawab dari Git, karena Git adalah catatannya.
Ringkasan Claude tentang apa yang dilakukannya adalah pendapat kedua, bukan
sumbernya.

**Solusi.** Perintah yang menjawab ketiga pertanyaan:

```bash
git log --oneline -3        # how many new commits, and their subjects
git show --stat HEAD        # files in the newest commit
git show --stat HEAD~1      # files in the one before, if there are two
git show HEAD               # the lines, to compare with the subject
```

Kemungkinan hasil, dan apa yang harus dilakukan:

- **Satu commit berisi kedua perubahan.** Claude menggabungkannya. Itu tidak
  salah, tapi keduanya tidak berhubungan, jadi dua commit lebih baik. Minta:
  "Split the last commit into two commits, one per change." Bab 07a
  menjelaskan `git reset` yang akan dipakainya.
- **Dua commit, masing-masing satu file, subjeknya cocok.** Selesai.
- **Ada file tambahan di sebuah commit**, misalnya binary hasil build.
  `.gitignore`-mu kurang satu baris. Perbaiki `.gitignore` dulu, lalu
  keluarkan file itu dari commit (Bab 07a).

## Tantangan — Siapa yang mengubahnya

**Solusi.** Untuk baris yang berisi `os.Exit(2)`:

```bash
git blame -L 9,12 main.go
git log -S "os.Exit(2)" --oneline
```

Keduanya sepakat kalau baris itu ditulis sekali dan tidak pernah disentuh
lagi. Keduanya berbeda kalau baris itu diubah kemudian: `blame` menunjukkan
commit *terakhir* yang menyentuh setiap baris (misalnya format ulang yang
datang belakangan), sedangkan `log -S` menampilkan setiap commit yang
mengubah berapa kali teks itu muncul, jadi termasuk commit yang pertama kali
menambahkannya. Kalau teks itu dipindahkan tanpa diubah, `log -S` tidak
menampilkan perpindahan maupun format ulangnya, sedangkan `blame` menunjukkan
perpindahannya. Pakai `blame` untuk menemukan perubahan terbaru, dan `log -S`
untuk menemukan asalnya.
