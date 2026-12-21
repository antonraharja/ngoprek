# 13b. Beberapa terminal, satu repository

[Bab 13a](13a-working-in-parallel.html) menjelaskan kenapa dua session
yang mengedit butuh dua worktree. Halaman ini tentang rutinitas
sehari-harinya: terminal mana mengerjakan apa, apa yang dipakai bersama
oleh semua terminal, cara membuka satu tab per tugas, dan cara menemukan
kembali setiap session.

"Terminal" di sini berarti salah satu dari ini: tab atau jendela di
program terminalmu, pane di tmux, atau panel terminal di editor. Git dan
Claude Code tidak membedakannya. Yang penting adalah folder tempat
masing-masing berada.

Detail Claude Code di halaman ini diperiksa dengan versi 2.1.353 dan
dokumentasi di `https://code.claude.com/docs/en/worktrees` dan
`https://code.claude.com/docs/en/sessions`.

## Satu session, beberapa terminal

Mulai dari susunan yang paling sederhana. Satu session Claude, satu
folder, dan beberapa terminal lagi untukmu sendiri:

| Terminal | Menjalankan | Kenapa terpisah |
|---|---|---|
| 1 | `claude` | Session-nya |
| 2 | `go run . -addr localhost:4000 -db snipbox.db` | Server membuat terminalnya sibuk, dan kamu ingin melihat log-nya |
| 3 | Shell-mu: `git diff`, `git status`, `curl`, `sqlite3` | Kamu memeriksa hasilnya sementara Claude lanjut bekerja |

Ketiganya ada di folder yang sama:

```bash
cd ~/snipbox
```

Ini tidak butuh worktree, karena hanya satu session yang mengedit.
Setelah Claude mengubah kode Go, jalankan ulang server di terminal 2;
`go run` tidak memuat ulang kodenya sendiri.

### Yang dipakai bersama oleh semua terminal

| Dipakai bersama oleh setiap terminal di folder itu | Terpisah di setiap terminal |
|---|---|
| File, yang sudah jadi maupun setengah jadi | Direktori saat ini |
| Branch yang sedang di-checkout | Environment variable yang di-set dengan `export` |
| Staging area | History shell di memori |
| Commit, stash, `.git/config` | Percakapan Claude dan context-nya |

Dua baris di tabel ini menjadi sebab sebagian besar kejutan.

**Branch itu milik folder, bukan milik terminal.** Pindah branch di satu
terminal, dan semua terminal lain di folder itu ikut pindah:

```text
(terminal 3) $ git switch -c header
Switched to a new branch 'header'

(terminal 1) $ git branch --show-current
header
```

Kalau Claude sedang bekerja di terminal 1, editan dan commit berikutnya
masuk ke `header`, dan tidak ada yang memberitahunya. Jangan pindah
branch di folder tempat sebuah session sedang bekerja.

**Variable yang di-set di satu terminal tidak ada di terminal lain.**
Kalau kamu menjalankan `export SOME_KEY=...` di terminal 3, session di
terminal 1 tidak memilikinya. Set sebelum menjalankan `claude`, di
terminal yang sama.

## Dua session di satu folder

Session kedua di folder yang sama tidak masalah selama ia hanya membaca.
Plan mode memastikan itu untuk edit file:

```bash
claude --permission-mode plan -n review
```

```text
Read the uncommitted changes with git diff. List problems by file and
line, most serious first. Do not change anything.
```

Ini reviewer baru dari [Bab 10a](10a-prompt-patterns.html): ia belum
melihat percakapan yang menghasilkan kodenya. Tunggu sampai session
pertama selesai dengan gilirannya, kalau tidak reviewer membaca perubahan
yang baru setengah ditulis.

Kalau kedua session mengedit, perubahannya bercampur di satu working
tree. Di sini satu session mengubah judul halaman dan session lain
mengubah footer. Session pertama melakukan commit:

```bash
git commit -am "Change the heading"
```

Output:

```text
[main 642b823] Change the heading
 1 file changed, 2 insertions(+), 2 deletions(-)
```

```bash
git show --format= HEAD
```

Output:

```text
-<h1>Snippets</h1>
+<h1>Your snippets</h1>
 <p>No snippets.</p>
-<footer>Practice app</footer>
+<footer>Practice app, v2</footer>
```

(Header diff dan baris yang tidak berubah dihilangkan.) Pesan commit-nya
menyebut judul, tetapi isinya juga footer. Git tidak salah: `-a` berarti
semua file terlacak yang berubah.

Dua perintah Git pada saat yang sama di satu folder juga bisa
bertabrakan:

```bash
git add page.html
```

Output:

```text
fatal: Unable to create '/home/ana/practice/app/.git/index.lock': File exists.

Another git process seems to be running in this repository, e.g.
an editor opened by 'git commit'. Please make sure all processes
are terminated then try again. If it still fails, a git process
may have crashed in this repository earlier:
remove the file manually to continue.
```

Biasanya perintah yang lain selesai dan percobaan kedua berhasil. Hapus
file lock-nya hanya kalau kamu yakin tidak ada perintah Git yang berjalan
di terminal mana pun, dan jangan biarkan Claude menghapusnya tanpa
bertanya kepadamu.

Aturannya: **satu folder, satu session yang mengedit.** Untuk session
kedua, buat folder kedua.

## Satu tab per tugas

Dua tugas dari Snipbox v2, masing-masing di tab sendiri. Keduanya dimulai
dari folder utama repository:

```bash
# tab 1
cd ~/snipbox
claude -w utc-note -n utc-note
```

```bash
# tab 2
cd ~/snipbox
claude -w password-bytes -n password-bytes
```

`-w` membuat worktree dan memulai session di dalamnya. `-n` memberi nama
session; nama itu muncul di kotak prompt, di judul terminal, dan di
daftar `/resume`, sehingga kamu bisa membedakan tab-tabnya. Pakai nama
yang sama untuk keduanya.

Tab ketiga tetap di folder utama, di `main`, tanpa session yang mengedit.
Di situlah kamu melakukan merge:

```text
~/snipbox                                      main                      tab 3: you
~/snipbox/.claude/worktrees/utc-note           worktree-utc-note         tab 1: Claude
~/snipbox/.claude/worktrees/password-bytes     worktree-password-bytes   tab 2: Claude
```

### Sebelum yang pertama

- **Terima dialog trust.** Jalankan `claude` sekali di repository itu. Di
  folder yang belum kamu percayai, `claude -w` berhenti dengan error.
- **Abaikan foldernya.** `.claude/worktrees/` harus ada di `.gitignore`
  ([Bab 06](06-git-basics.html)).
- **Push, atau atur titik awalnya.** Secara default worktree baru dimulai
  dari branch default *di remote*. Commit di `main` lokal yang belum
  kamu push tidak ada di dalamnya. Push dulu, atau set ini di
  `.claude/settings.json` untuk mulai dari commit lokalmu saat ini:

  ```json
  {
    "worktree": {
      "baseRef": "head"
    }
  }
  ```

  Perubahan yang belum di-commit tidak ikut ke worktree baru, dengan
  setting mana pun.

### Saya ada di mana?

Dengan beberapa tab terbuka, periksa dulu sebelum mengetik perintah yang
mengubah sesuatu:

```bash
git rev-parse --show-toplevel
git branch --show-current
git worktree list
```

```text
/home/ana/snipbox/.claude/worktrees/utc-note
worktree-utc-note
/home/ana/snipbox                                  b602fae [main]
/home/ana/snipbox/.claude/worktrees/password-bytes b602fae [worktree-password-bytes]
/home/ana/snipbox/.claude/worktrees/utc-note       b602fae [worktree-utc-note]
```

Di dalam session, awali baris dengan `!` untuk menjalankan perintah
seperti itu sendiri: `! git branch --show-current`.

### Shell-mu sendiri di sebuah worktree

Worktree adalah folder biasa. Untuk membaca diff atau menjalankan server
satu tugas, buka tab lain dan masuk ke sana:

```bash
cd ~/snipbox/.claude/worktrees/utc-note
git diff
go run . -addr localhost:4001 -db utc.db
```

Beri setiap server port dan file database sendiri. Dengan port yang sama,
server kedua berhenti:

```text
listen tcp 127.0.0.1:4000: bind: address already in use
```

Catat tab mana memakai port mana. Menguji kode lama di port 4000 sambil
mengira sedang melihat 4001 adalah kesalahan yang mudah terjadi.

### Memindahkan session yang sudah berjalan

Kamu memulai session di folder utama dan sekarang ingin mengerjakan tugas
kedua di sampingnya. Mulai tugas kedua dengan `claude -w`, atau minta
session yang berjalan untuk pindah:

```text
Work in a worktree called search-fix from now on.
```

Claude membuat worktree-nya dan lanjut di sana dengan percakapan yang
sama. Lakukan ini sebelum ia mengedit apa pun: perubahan yang belum
di-commit tidak ikut pindah.

## Yang tetap dipakai bersama oleh worktree

Foldernya terpisah, tetapi repository-nya satu. Hal-hal berikut berlaku
untuk semua worktree:

| Dipakai bersama | Yang perlu diperhatikan |
|---|---|
| Commit dan branch | Commit di satu tab langsung terlihat di tab lain. Sebuah branch hanya bisa di-checkout di salah satunya |
| Stash | Ada satu daftar untuk semua worktree |
| Aturan permission yang disimpan dengan "don't ask again" | Disimpan di `.claude/settings.local.json` folder utama dan berlaku di setiap worktree |
| Auto memory | Satu per repository. Yang disimpan Claude di satu tab dimuat oleh session berikutnya di tab lain |

`CLAUDE.md` adalah file terlacak, jadi setiap worktree punya versi dari
branch-nya sendiri. `CLAUDE.local.md` biasanya diabaikan Git, jadi hanya
ada di folder tempat kamu membuatnya.

Daftar stash adalah yang bisa menghilangkan pekerjaan. Buat stash di satu
worktree, dan entrinya muncul di worktree lain:

```text
(app-title)  $ git stash push -m "empty text"
Saved working directory and index state On title: empty text

(app-footer) $ git stash list
stash@{0}: On title: empty text
```

`git stash pop` di `app-footer` akan menerapkan perubahan yang
seharusnya untuk `title`. Dengan beberapa worktree kamu jarang butuh
stash: biarkan perubahannya di tempatnya dan bekerja di folder lain.
Kalau tetap memakainya, selalu sertakan `-m`, dan baca `git stash list`
sebelum `pop`.

## Mengambil perubahan dari main

Sementara tab 1 bekerja, kamu me-merge hasil tab 2 ke `main`. Branch di
tab 1 tidak berubah dengan sendirinya. Masukkan `main` yang baru saat
session-nya sudah melakukan commit dan sedang menunggu:

```bash
git merge main
```

Output:

```text
Updating c76f8d3..642b823
Fast-forward
 page.html | 4 ++--
 1 file changed, 2 insertions(+), 2 deletions(-)
```

`git pull` atau `fetch` tidak diperlukan, karena `main` lokal ada di
repository yang sama. Kalau kamu sendiri yang menjalankan merge, beri
tahu Claude: "I merged main into this branch. Read the files again before
you edit them." Context-nya masih berisi versi lama.

## Menemukan session kembali

Kamu menutup sebuah tab, atau komputernya restart. File-nya masih ada di
worktree, dan percakapannya tersimpan di disk.

| Yang kamu inginkan | Perintah |
|---|---|
| Session terakhir di folder ini | `claude -c`, dijalankan di folder itu |
| Session berdasarkan nama, dari worktree mana pun di repository itu | `claude --resume utc-note` |
| Daftar untuk dipilih | `claude --resume`, lalu **Ctrl+W** untuk menyertakan semua worktree di repository itu |
| Memberi nama session yang sudah terbuka | `/rename utc-note` |

`claude -c` melihat folder tempat kamu berada. Di folder utama ia tidak
menemukan session yang berjalan di tab worktree, sehingga percakapannya
tampak seperti hilang. Pakai namanya.

Jangan membuka session yang sama di dua terminal. Keduanya menulis ke
catatan percakapan yang sama, dan pesan dari salah satunya bisa hilang
nanti. Untuk mencoba arah kedua dari titik awal yang sama, buat salinan:

```bash
claude --resume utc-note --fork-session
```

Perintah itu menyalin percakapannya, bukan file-nya. Kalau kedua salinan
akan mengedit, salinannya butuh worktree sendiri.

## tmux: terminal yang tetap hidup

Dengan tmux, beberapa terminal ada di dalam satu jendela, dan semuanya
tetap berjalan saat kamu menutup jendelanya atau koneksi SSH terputus.
tmux berjalan di macOS, Linux, dan WSL, dan di-install terpisah.

```bash
tmux new-session -s snipbox          # start, with the name "snipbox"
tmux attach -t snipbox               # come back later
```

Setiap shortcut tmux dimulai dengan **Ctrl+B**, lalu satu tombol:

| Tombol | Aksi |
|---|---|
| Ctrl+B, `c` | Window baru (seperti tab) |
| Ctrl+B, `n` / `p` | Window berikutnya / sebelumnya |
| Ctrl+B, `0` sampai `9` | Window berdasarkan nomor |
| Ctrl+B, `,` | Ganti nama window |
| Ctrl+B, `%` | Bagi kiri dan kanan |
| Ctrl+B, `"` | Bagi atas dan bawah |
| Ctrl+B, tombol panah | Pindah ke pane lain |
| Ctrl+B, `d` | Detach: keluar dan biarkan semuanya berjalan |

Claude Code juga memakai Ctrl+B, untuk memindahkan perintah ke
background. Di dalam tmux, tekan dua kali.

`claude -w utc-note --tmux` membuat worktree dan session tmux untuknya
dalam satu langkah. Ada satu perbedaan menurut dokumentasi: di session
yang dimulai dengan `-w` saja, Claude Code memblokir edit file dan
perintah Git yang mengarah ke folder utama. Dengan `--tmux`, pemeriksaan
itu tidak aktif.

`exercises/13/practice/13b-tmux-worktrees.sh` membuka session tmux dengan
satu window untuk setiap worktree yang sudah ada di sebuah repository:

```bash
bash exercises/13/practice/13b-tmux-worktrees.sh ~/snipbox snipbox
```

## Session tanpa terminal

Session background tidak butuh tab sama sekali:

```bash
claude --bg --name utc-note "Show UTC after every time in app.go. Run the tests. Do not commit."
claude agents             # list them and open one
claude logs utc-note      # recent output
claude attach utc-note    # open it in this terminal
```

Tinggalkan session yang sedang dibuka dengan Ctrl+Z; ia tetap berjalan.
`claude stop <id>` menghentikannya. Sebelum mengedit, session background
biasanya pindah ke worktree-nya sendiri di `.claude/worktrees/`. Menutup
terminal tidak menghentikannya; mematikan komputer menghentikannya.

Pakai ini setelah kamu terbiasa dengan tab terpisah. Session yang tidak
terlihat juga berarti pertanyaan dan permintaan permission-nya tidak
terlihat sampai kamu membuka `claude agents`.

## Menutup pekerjaan

Di akhir hari, sebelum menutup tab:

1. Di setiap tab: apakah pekerjaannya sudah di-commit, atau ada alasan
   kenapa belum?
2. Merge yang sudah di-review, satu branch per satu waktu, dari folder
   utama, dengan test setelah setiap merge
   ([Bab 13a](13a-working-in-parallel.html)).
3. Keluar dari session dengan `/exit`. Untuk worktree buatan Claude Code,
   ia bertanya apakah worktree-nya disimpan atau dihapus kalau ada
   pekerjaan di dalamnya atau session-nya punya nama. **Pilihan hapus
   menghapus folder, branch-nya, dan semua pekerjaan yang belum
   di-commit atau di-merge.** File yang diabaikan Git, seperti database
   lokal, ikut terhapus dan tidak dihitung sebagai pekerjaan, jadi tidak
   ada peringatan untuknya.
4. `git worktree list` menunjukkan apa yang tersisa.

Kalau kamu menghapus folder worktree secara manual, Git masih menyimpan
catatannya, dan branch-nya tetap terkunci:

```bash
git worktree list
```

Output:

```text
/home/ana/practice/app        642b823 [main]
/home/ana/practice/app-footer c76f8d3 [footer] prunable
/home/ana/practice/app-title  642b823 [title]
```

```bash
git branch -d footer
```

Output:

```text
error: cannot delete branch 'footer' used by worktree at '/home/ana/practice/app-footer'
```

```bash
git worktree prune -v
```

Output:

```text
Removing worktrees/app-footer: gitdir file points to non-existent location
```

```bash
git branch -d footer
```

Output:

```text
Deleted branch footer (was c76f8d3).
```

`git worktree remove` melakukan kedua langkah itu sekaligus.

::: try-this
Bangun repository latihan dari Bab 13a dengan nama folder baru:
`bash exercises/13/practice/13a-worktrees.sh ~/practice-tabs`. Buka tiga
terminal, masing-masing di `app`, `app-title`, dan `app-footer`.

1. Di `app-title`, ubah judulnya dan commit. Di `app`, jalankan
   `git log --oneline --all` dan temukan commit itu.
2. Di `app-footer`, ubah footer-nya dan masukkan ke stash. Jalankan
   `git stash list` di `app-title`.
3. Di `app`, merge `title`. Di `app-footer`, jalankan `git stash pop`,
   commit, lalu `git merge main`.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Terminal mana, folder mana?

`exercises/13/homework/13b-01-situations.txt` berisi enam situasi. Untuk
masing-masing, sebutkan apakah folder yang sama cukup atau butuh
worktree, dan bagaimana kamu memulai session-nya.

### Soal 2 — Apa yang terjadi?

`exercises/13/homework/13b-02-outputs.txt` menunjukkan empat output
terminal dari satu sore dengan beberapa tab. Jelaskan masing-masing dan
berikan perintah untuk membereskannya.

### Soal 3 — Rencanakan tab-nya

Kamu punya Snipbox v2, commit di `main` lokal yang belum di-push, dan dua
tugas: memperbaiki layout header dan menambah route download. Kamu ingin
melihat keduanya berjalan di browser. Tulis setiap tab: folder, perintah,
port, file database. Sertakan apa yang kamu lakukan sebelum `claude -w`
yang pertama.

### Tantangan — Dua tab

Kerjakan Soal 3 sungguhan pada salinan Snipbox v2. Tutup satu tab di
tengah pekerjaan tanpa `/exit`, lalu temukan session-nya kembali dengan
namanya. Merge kedua branch dan hapus worktree-nya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13b-several-terminals-solutions.html).
