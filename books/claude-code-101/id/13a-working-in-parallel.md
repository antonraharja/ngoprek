# 13a. Bekerja paralel

Bab 13 menjaga context satu session tetap kecil. Halaman ini tentang
menjalankan lebih dari satu hal sekaligus: dua session di dua branch,
perintah panjang di background, subagent yang mencari sementara session
utama menunggu, dan pertanyaan sampingan saat Claude bekerja.

Kerja paralel menghemat waktu menunggu. Ia tidak menghemat waktu review:
setiap pekerjaan paralel berakhir sebagai diff yang kamu baca. Dan ia
memakan lebih banyak token, karena setiap session dan setiap subagent
punya context sendiri. Pakai untuk tugas yang benar-benar terpisah.

## Dua session di satu folder

Dua terminal, dua session `claude`, satu folder kerja: ini tidak berjalan
baik. Kedua session mengedit file yang sama. Test yang dijalankan satu
session melihat editan setengah jadi dari session lain. `git status` dan
`git diff` mencampur kedua perubahan, sehingga kamu tidak bisa me-review
atau meng-commit-nya secara terpisah.

Setiap session butuh salinan file-nya sendiri. Git sudah menyediakannya.

## Git worktree

**Worktree** adalah folder kerja kedua untuk repository yang sama,
dengan branch-nya sendiri yang di-checkout. History-nya sama: commit
yang dibuat di satu worktree langsung terlihat dari worktree lain, tanpa
push.

Di repository Snipbox (v2), dua perbaikan kecil dari
[Bab 23](23-the-interface.html), masing-masing satu worktree:

```bash
git worktree add ../snipbox-utc -b utc-note
git worktree add ../snipbox-password -b password-bytes
git worktree list
```

```text
Preparing worktree (new branch 'utc-note')
HEAD is now at b602fae Snipbox v2
Preparing worktree (new branch 'password-bytes')
HEAD is now at b602fae Snipbox v2
/home/ana/snipbox          b602fae [main]
/home/ana/snipbox-password b602fae [password-bytes]
/home/ana/snipbox-utc      b602fae [utc-note]
```

Sekarang buka satu terminal di `../snipbox-utc` dan satu lagi di
`../snipbox-password`, lalu jalankan `claude` di masing-masing. Setiap
session hanya melihat folder dan branch-nya sendiri.
[Bab 13b](13b-several-terminals.html) membahas susunan ini, tab demi tab.

Sebuah branch hanya bisa di-checkout di satu worktree pada satu waktu.
Di folder utama:

```bash
git switch utc-note
```

Output:

```text
fatal: 'utc-note' is already used by worktree at '/home/ana/snipbox-utc'
```

### Yang tidak dimiliki worktree baru

Worktree mendapat file yang sudah di-commit di branch-nya, tidak lebih.
File yang dikecualikan `.gitignore` tetap di tempat semula:

```bash
git status --short --ignored
```

Output:

```text
!! .env
!! snipbox.db
```

```bash
git worktree add ../snipbox-feature -b feature
```

Output:

```text
Preparing worktree (new branch 'feature')
HEAD is now at 0612eea Merge branch 'password-bytes'
```

```bash
ls -a ../snipbox-feature
```

Output:

```text
. .. .git .gitignore app.go auth.go go.mod go.sum handlers.go handlers_test.go main.go static store.go store_test.go templates
```

Tidak ada `.env`, tidak ada database. Untuk Snipbox itu bagus: setiap
worktree berjalan dengan file `-db`-nya sendiri, sehingga dua server
tidak berbagi satu database. Keduanya juga tidak bisa berbagi port.
Jalankan dengan alamat berbeda, misalnya `-addr localhost:4001` di
worktree kedua.

## Opsi worktree di Claude Code

Claude Code bisa membuatkan worktree-nya:

```bash
claude -w utc-note          # or: claude --worktree utc-note
```

Perintah ini membuat `.claude/worktrees/utc-note/` di branch baru
`worktree-utc-note` dan memulai session di sana. Namanya opsional; tanpa
nama, Claude Code membuatkan satu. Detail dari dokumentasi:

- Tambahkan `.claude/worktrees/` ke `.gitignore`, kalau tidak worktree-nya
  muncul sebagai file untracked di folder utama.
- Secara default worktree baru dimulai dari branch default repository
  (`worktree.baseRef` bernilai `"fresh"`). Set ke `"head"` untuk mulai
  dari branch tempat kamu berada.
- File `.worktreeinclude` di root repository, dengan sintaks
  `.gitignore`, mendaftar file yang disalin ke setiap worktree baru.
  Hanya file yang juga dikecualikan `.gitignore` yang disalin.
- Saat kamu keluar dari session dengan normal, worktree yang dibuat tanpa
  nama dihapus; untuk yang bernama, Claude Code bertanya.
- `claude --worktree "#1234"` memulai worktree dari pull request 1234.

`exercises/13/practice/13a-dot-worktreeinclude` adalah contoh untuk
Snipbox. Ia menyalin database pengembangan yang kecil dan sengaja tidak
menyalin `.env`: worktree dibuat dan dihapus tanpa ada yang melihat
isinya, tempat yang buruk untuk secret.

`exercises/13/practice/13a-worktrees.sh` membangun repository latihan
kecil dengan dua worktree, kalau kamu ingin mencoba perintahnya tanpa
menyentuh Snipbox:

```bash
bash exercises/13/practice/13a-worktrees.sh ~/practice-worktrees
```

## Perintah di background

Beberapa perintah butuh waktu: `go test -race -count=3 ./...`, benchmark,
server-nya sendiri. Selama perintah itu berjalan, session menunggu.

Tekan **Ctrl+B** saat Claude menjalankan perintah shell atau subagent
untuk memindahkannya ke background. (Di tmux, tekan dua kali.) Session
bebas lagi; perintahnya tetap berjalan. `/tasks` menampilkan perintah
dan subagent di background, menunjukkan output-nya, dan menghentikannya.

Tugas background berhenti saat Claude Code keluar. Server yang harus
tetap berjalan setelah session selesai tempatnya di terminalmu sendiri,
atau di sebuah service ([Bab 30](30-building-and-deploying.html)).

Pemakaian yang umum di Snipbox: jalankan server-nya, pindahkan ke
background, lalu biarkan Claude menguji perubahan dengan `curl` di
session yang sama.

## Subagent

Bab 13 memakai subagent untuk mencari tanpa mengisi context utama.
Subagent bawaan antara lain:

| Subagent | Fungsinya |
|---|---|
| Explore | Pencarian read-only di codebase. Kamu bisa meminta pencarian quick, medium, atau very thorough |
| Plan | Riset read-only untuk plan mode |
| general-purpose | Tugas apa pun, dengan tool |

Claude memilih subagent dengan membandingkan permintaan dengan deskripsi
setiap subagent. Kamu juga bisa menyebut namanya: "Use the Explore
subagent to ...". Subagent buatanmu sendiri
([Bab 33](33-extending-claude-code.html)) dipilih dengan cara yang sama,
karena itu deskripsinya lebih penting daripada namanya. Dokumentasi
menyarankan frasa seperti "use proactively" di deskripsi subagent yang
sebaiknya dipilih Claude tanpa diminta.

Dua pertanyaan yang tidak saling bergantung bisa diberikan ke dua
subagent:

```text
Use one subagent to find every place that writes a log line with
"security" as the message, and another to find every place that sets a
cookie. Each returns a list of file:line and the event or cookie name.
Do not read the files into this conversation.
```

Setiap subagent punya context sendiri dan mengembalikan ringkasan.
Session utama menerima dua daftar pendek, bukan selusin file.

Subagent yang hanya membaca aman dijalankan berdampingan. Subagent yang
*mengedit* punya masalah yang sama dengan dua session di satu folder.
Subagent yang didefinisikan dengan `isolation: worktree` di front
matter-nya bekerja di worktree-nya sendiri.

Untuk menjalankan seluruh session sebagai salah satu subagent buatanmu,
mulai dengan `claude --agent <name>`.

## Pertanyaan sampingan saat Claude bekerja

`/btw` (Bab 13) juga bisa dipakai saat Claude sedang sibuk. Jawabannya
berasal dari percakapan sejauh ini, tanpa tool, dan tidak ditambahkan ke
history:

```text
/btw what is the difference between git worktree remove and deleting the folder?
```

Kalau pertanyaannya butuh tool (membaca file, menjalankan perintah),
tekan **f** pada jawabannya untuk mem-fork-nya menjadi subagent
background yang punya tool.

## Kapan kerja paralel merugikan

- **Tugasnya menyentuh baris yang sama.** Dua session mengganti nama
  link yang sama. Hasil merge-nya:

  ```bash
  git merge raw-link-text
  ```

  Output:

  ```text
  Auto-merging templates/view.html
  CONFLICT (content): Merge conflict in templates/view.html
  Automatic merge failed; fix conflicts and then commit the result.
  ```

  Tidak ada session yang tahu tentang session lainnya. Menyelesaikannya
  adalah keputusan tentang produk, dan itu keputusanmu
  ([Bab 07](07-branches-and-undo.html)).
- **Satu tugas bergantung pada tugas lain.** Halaman pencarian butuh
  query pencarian di store. Kalau dimulai berdampingan, halamannya
  ditulis untuk fungsi yang belum ada.
- **Sebuah perubahan menyentuh semuanya.** Rename, upgrade dependency,
  format ulang. Setiap branch lain akan conflict dengannya. Kerjakan
  sendirian, merge, lalu mulai kerja paralel dari `main` yang baru.
- **Kamu yang jadi hambatan.** Tiga session selesai dalam sepuluh menit;
  membaca tiga diff dengan benar butuh lebih lama. Jalankan sebanyak yang
  bisa kamu review, bukan sebanyak yang bisa kamu mulai.
- **Biaya.** Setiap session dan subagent memakai token. Tiga session
  menghabiskan batas plan-mu kira-kira tiga kali lebih cepat. `/usage`
  menunjukkannya.
- **Sumber daya bersama.** Port, file database, akun test di layanan
  eksternal. Beri setiap worktree miliknya sendiri.

Sebelum memulai session paralel, tulis file yang akan diubah setiap
tugas. Kalau dua daftar beririsan, tugas-tugas itu sebenarnya satu
tugas, atau dua tugas berurutan.

Claude Code juga punya agent team, sekelompok session yang
dikoordinasikan. Fitur ini mati secara default; baca dokumentasinya
sebelum memakainya.

## Menggabungkan hasilnya kembali

Setiap worktree berakhir dengan sebuah commit di branch-nya sendiri:

```bash
git log --oneline --all --graph
```

Output:

```text
* b62ffb8 Say bytes in the password label
| * 8b724c6 Show UTC after snippet times
|/
* b602fae Snipbox v2
```

Merge satu branch per satu waktu, di folder utama, dan jalankan test
setelah setiap merge. Kedua perubahan itu masing-masing sudah di-test
sendiri; bersama-sama, keduanya belum pernah dijalankan:

```bash
git merge utc-note
```

Output:

```text
Updating b602fae..8b724c6
Fast-forward
 app.go | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
```

```bash
git merge password-bytes
```

Output:

```text
Merge made by the 'ort' strategy.
 templates/register.html | 2 +-
 1 file changed, 1 insertion(+), 1 deletion(-)
```

```bash
go test ./...
```

Output:

```text
ok  	example.com/snipbox	0.176s
```

Lalu bersihkan. `git worktree remove` menghapus folder dan catatan
worktree-nya; branch-nya tetap ada sampai kamu menghapusnya:

```bash
git worktree remove ../snipbox-utc
git branch -d utc-note
```

Output:

```text
Deleted branch utc-note (was 8b724c6).
```

Git menolak menghapus worktree yang punya perubahan belum di-commit, dan
itu melindungi pekerjaan yang kamu lupakan:

```bash
git worktree remove ../snipbox-password
```

Output:

```text
fatal: '../snipbox-password' contains modified or untracked files, use --force to delete it
```

Lihat isinya sebelum kamu memakai `--force`.

::: try-this
Jalankan `bash exercises/13/practice/13a-worktrees.sh` dengan nama
folder baru. Ubah judul di `app-title/page.html` dan footer di
`app-footer/page.html`, commit masing-masing, lalu merge keduanya ke
`main` di `app/`. Kemudian ubah baris yang sama di keduanya dan merge
lagi.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Tugas mana yang paralel?

`exercises/13/homework/13a-01-tasks.txt` berisi tujuh tugas Snipbox.
Kelompokkan menjadi tugas yang bisa berjalan di worktree paralel, tugas
yang harus berjalan sendirian, dan tugas yang harus menunggu, beserta
alasan masing-masing.

### Soal 2 — Conflict dari dua session

`exercises/13/homework/13a-02-conflict.txt` menunjukkan conflict dari
halaman ini. Tentukan versi mana yang benar, tulis baris hasil
penyelesaiannya, dan sebutkan apa yang seharusnya terjadi sebelum kedua
session dimulai.

### Soal 3 — Apa yang disalin

Sebuah proyek punya file untracked berikut: `.env` (API key), `dev.db`
(data test, 2 MB), `notes/handoff.md`, `snipbox` (binary hasil build),
dan `coverage.out`. Tulis `.worktreeinclude` dan jelaskan setiap
keputusannya.

### Tantangan — Dua session

Pada salinan Snipbox v2, jalankan dua session dengan `claude -w`, satu
untuk label UTC dan satu untuk label password dari Bab 23. Merge
keduanya, jalankan test-nya, dan hapus worktree-nya. Catat berapa lama
review-nya dibandingkan dengan session-nya sendiri.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13a-working-in-parallel-solutions.html).
