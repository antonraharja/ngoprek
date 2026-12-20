# 13b. Beberapa terminal, satu repository — Solusi PR

File solusinya ada di `exercises/13/homework/solutions/`.

## Soal 1 — Terminal mana, folder mana?

**Cara berpikir.** Ajukan satu pertanyaan: apakah session kedua akan
mengedit file sementara session pertama juga mengedit? Kalau ya, ia butuh
worktree. Server, test, membaca, dan `git diff`-mu sendiri tidak butuh.

**Solusi yang dikerjakan.** `exercises/13/homework/solutions/13b-01-situations.txt`:

| Situasi | Folder | Cara memulai |
|---|---|---|
| A melihat log server | Sama | Tanpa session; `go run` di terminal kedua |
| B pendapat kedua tentang sebuah diff | Sama, setelah giliran session pertama selesai | `claude --permission-mode plan -n review` |
| C perbaikan mendesak di tengah refactoring | Worktree | `claude -w login-fix -n login-fix` |
| D pertanyaan tentang kode | Sama | `/btw` di session yang berjalan, atau session kedua di plan mode |
| E mencoba desain lain dari percakapan yang sama | Worktree | Fork session-nya, lalu minta ia bekerja di worktree |
| F melihat pull request rekan kerja | Worktree | `claude -w "#1234"` |

**Kesalahan umum.**

- C di folder yang sama setelah `git stash`. Session refactoring-nya
  masih berjalan, dan file-nya berubah tanpa ia ketahui.
- E dengan `--fork-session` saja. Percakapannya disalin; file-nya tidak,
  jadi kedua session mengedit file yang sama.

## Soal 2 — Apa yang terjadi?

**Solusi yang dikerjakan.** `exercises/13/homework/solutions/13b-02-outputs.txt`:

1. Branch itu sedang di-checkout di sebuah worktree. Bekerja di folder
   itu, atau merge branch-nya ke `main` tanpa pindah ke sana.
2. Folder worktree-nya dihapus secara manual. `git worktree prune`, lalu
   `git branch -d footer`.
3. Server lain sudah memakai port 4000, mungkin dari tab lain. Jalankan
   yang ini dengan alamat lain, misalnya `-addr localhost:4001`, dan file
   `-db` sendiri.
4. Stash itu milik branch `title`, dibuat di worktree lain. Jangan `pop`
   di sini. Pindah ke worktree `title` dan jalankan `git stash pop` di
   sana.

**Kesalahan umum.**

- Menyelesaikan nomor 3 dengan menghentikan apa pun yang berjalan di port
  itu. Bisa jadi itu server yang sedang dipakai session lain untuk
  pengujian.
- Memakai `git branch -D` untuk nomor 2. Itu juga ditolak: masalahnya
  catatan worktree, bukan branch yang belum di-merge.

## Soal 3 — Rencanakan tab-nya

**Cara berpikir.** Dua session mengedit, jadi ada dua worktree. Dua
server berjalan, jadi ada dua port dan dua file database. Merge butuh
folder sendiri, di `main`.

**Solusi yang dikerjakan.** Sebelum `claude -w` yang pertama: jalankan
`claude` sekali di repository itu untuk menerima dialog trust, periksa
bahwa `.claude/worktrees/` ada di `.gitignore`, dan push `main` atau set
`worktree.baseRef` ke `"head"`. Tanpa langkah terakhir, worktree dimulai
dari `main` di remote dan tidak punya commit terbarumu.

| Tab | Folder | Perintah | Port | Database |
|---|---|---|---|---|
| 1 | `~/snipbox` | `claude -w header -n header` | | |
| 2 | `~/snipbox` | `claude -w download -n download` | | |
| 3 | `.claude/worktrees/header` | `go run . -addr localhost:4001 -db header.db` | 4001 | `header.db` |
| 4 | `.claude/worktrees/download` | `go run . -addr localhost:4002 -db download.db` | 4002 | `download.db` |
| 5 | `~/snipbox` | `git merge`, `go test ./...` | | |

Tab 3 dan 4 dibuka setelah tab 1 dan 2 membuat foldernya.

**Kesalahan umum.**

- Menjalankan server di `~/snipbox`. Server itu menjalankan kode `main`,
  dan kedua perubahan tidak terlihat di browser.
- Satu database untuk keduanya. Snippet percobaan untuk satu tugas
  membingungkan tugas lain, dan perubahan skema di satu branch merusak
  yang lain.

## Tantangan — Dua tab

Tidak ada satu jawaban yang benar. Untuk menemukan session yang tertutup:
`claude --resume header`, dari folder mana pun di repository itu.
`claude -c` hanya menemukannya dari folder worktree-nya sendiri. Editan
yang belum di-commit masih ada di worktree, karena menutup terminal tidak
menghapusnya.

Setelah merge, `git worktree list` seharusnya menampilkan satu baris.
Kalau ada worktree yang tersisa, lihat isinya dengan `git status` sebelum
`git worktree remove`.
