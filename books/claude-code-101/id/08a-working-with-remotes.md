# 08a. Bekerja dengan remote

[Bab 08](08-github.html) menghubungkan sebuah repository ke GitHub dan memakai
`push`, `fetch`, dan `pull`. Halaman ini menunjukkan apa yang terjadi di balik
perintah-perintah itu saat dua orang, atau kamu dan agent, mengerjakan
repository yang sama: remote-tracking branch, rebase dengan conflict, branch
yang sudah dihapus di sisi lain, cara aman memaksa push, dan fork.

Script latihannya membuat sebuah remote dan dua clone di folder lokal, jadi
tidak ada yang butuh akun GitHub di sini:

```bash
bash exercises/08/practice/08a-two-clones.sh remotes
cd remotes/ana
```

Ana punya satu commit yang belum di-push. Budi sudah mem-push satu commit ke
`main` dan sebuah branch `search`. Nama dan tanggalnya tetap, jadi hash di
bawah juga hash milikmu, sampai kamu membuat commit sendiri.

## Tiga versi main

Ada tiga hal berbeda yang bernama `main`:

| Nama | Apa itu | Bergerak saat |
|---|---|---|
| `main` | Branch lokalmu | Kamu commit, merge, pull, atau reset |
| `origin/main` | Catatanmu tentang posisi `main` di remote | Kamu fetch, pull, atau push |
| `main` di remote | Yang sebenarnya, di GitHub | Siapa pun push atau me-merge pull request |

Ana, sebelum dan sesudah fetch:

```bash
git status -sb
git fetch
git status -sb
```

    ## main...origin/main [ahead 1]
    From ../remote
       53b3a16..efa83d8  main       -> origin/main
     * [new branch]      search     -> origin/search
    ## main...origin/main [ahead 1, behind 1]

`ahead 1` berarti ada satu commit untuk di-push. `behind 1` berarti ada satu
commit yang belum kamu punya. Keduanya sekaligus berarti kedua branch sudah
bercabang (diverged). Baris pertama tidak menyebut `behind`, karena catatan
Ana sudah lama.

```bash
git log --oneline --graph --all
```

    * 0ccca2e Say which version is in progress
    | * c1145b6 Describe the search
    | * efa83d8 Update the status
    |/
    * 53b3a16 Add readme

## Melihat sebelum pull

Setelah fetch, commit yang baru sudah ada di komputermu tapi belum di
branch-mu. Baca dulu:

```bash
git log --oneline main..origin/main     # what they have and you do not
git diff main...origin/main             # what they changed
```

```diff
-Status: planned
+Status: in development
```

Commit Ana sendiri mengubah baris yang sama. Sekarang ia tahu akan ada
conflict, sebelum itu terjadi.

## Rebase dengan conflict

```bash
git pull --rebase
```

    Auto-merging readme.md
    CONFLICT (content): Merge conflict in readme.md
    error: could not apply 0ccca2e... Say which version is in progress
    hint: Resolve all conflicts manually, mark them as resolved with
    hint: "git add/rm <conflicted_files>", then run "git rebase --continue".
    hint: You can instead skip this commit: run "git rebase --skip".
    hint: To abort and get back to the state before "git rebase", run "git rebase --abort".
    Could not apply 0ccca2e... # Say which version is in progress

File-nya berisi penanda dari [Bab 07](07-branches-and-undo.html), dengan satu
perbedaan:

    <<<<<<< HEAD
    Status: in development
    =======
    Status: version 1 in progress
    >>>>>>> 0ccca2e (Say which version is in progress)

Di merge, `HEAD` adalah sisimu. Di rebase sebaliknya: Git menempatkanmu di
commit remote dan memutar ulang commit-mu di atasnya. `HEAD` adalah versi
**mereka**, dan bagian bawah adalah commit-**mu**. Baca teksnya, bukan
posisinya.

Edit baris itu menjadi `Status: in development, version 1`, lalu:

```bash
git add readme.md
git rebase --continue
git push
```

    Successfully rebased and updated refs/heads/main.
    To ../remote.git
       efa83d8..0bc142c  main -> main

Rebase berhenti sekali untuk setiap commit yang conflict, jadi dengan lima
commit ia bisa berhenti lima kali. `git rebase --abort` mengembalikan keadaan
sebelum pull, kapan saja. Kalau conflict yang sama muncul berulang-ulang,
batalkan dan pakai `git pull --no-rebase`: merge hanya bertanya sekali.

::: warn
Jangan biarkan session berlanjut saat rebase sedang berhenti. `git status`
saat itu diawali "interactive rebase in progress", kamu tidak berada di branch
mana pun, dan commit baru masuk ke tengah-tengah rebase. Selesaikan atau
batalkan dulu, dan beri tahu Claude mana yang kamu mau.
:::

## Branch di remote

`git branch -r` menampilkan remote-tracking branch. Untuk mengerjakan branch
milik Budi, pindah ke namanya tanpa `origin/`:

```bash
git switch search
git branch -vv
```

    Switched to a new branch 'search'
    branch 'search' set up to track 'origin/search'.
      main   0bc142c [origin/main] Say which version is in progress
    * search c1145b6 [origin/search] Describe the search

`-vv` menunjukkan setiap branch lokal terhubung ke branch remote yang mana.
Hubungan ini disebut **upstream**. Itulah yang di-set oleh `git push -u`, dan
yang dipakai `git pull` tanpa argumen. Branch tanpa kurung siku belum pernah
di-push. Untuk men-set upstream branch yang sudah ada:
`git branch -u origin/search`.

### Dihapus di sisi lain

Pull request Budi sudah di-merge dan branch-nya dihapus di GitHub. Clone-mu
tidak menyadarinya, bahkan setelah fetch: `origin/search` tetap ada di daftar.
Mintalah secara eksplisit:

```bash
git fetch --prune
git branch -vv
```

    From ../remote
     - [deleted]         (none)     -> origin/search
      main   0bc142c [origin/main] Say which version is in progress
    * search c1145b6 [origin/search: gone] Describe the search

`gone` menandai branch lokal yang branch remote-nya sudah tidak ada. Itulah
calon untuk dihapus. Git tidak menghapusnya untukmu, karena mungkin berisi
commit yang tidak pernah di-push. Untuk melakukan prune di setiap fetch:

```bash
git config --global fetch.prune true
```

## Memaksa push, dengan aman

Setelah rebase atau `git commit --amend`, branch yang sudah kamu push tidak
lagi cocok dengan remote, dan push biasa ditolak. Di branch milikmu sendiri,
mengganti versi di remote memang yang kamu inginkan. `--force` melakukannya
tanpa melihat. `--force-with-lease` melihat dulu: ia hanya push kalau branch
remote masih berada di posisi yang tercatat di `origin/...` milikmu.

Budi meng-amend sebuah commit di branch `feat`. Sementara itu Ana sudah
mem-push commit lain ke sana:

```bash
git push --force-with-lease
```

    To ../remote.git
     ! [rejected]        feat -> feat (stale info)
    error: failed to push some refs to '../remote.git'

"Stale info" berarti remote punya sesuatu yang belum kamu lihat. `--force`
akan menghapus commit Ana.

Perlindungan ini punya celah. Budi menjalankan `git fetch`, tidak membaca apa
yang masuk, dan mencoba lagi:

```bash
git fetch
git push --force-with-lease
```

    From ../remote
       85c6f41..f504aa9  feat       -> origin/feat
    To ../remote.git
     + f504aa9...1527601 feat -> feat (forced update)

Catatannya sekarang sudah terbaru, jadi push-nya berhasil, dan commit Ana
`f504aa9` hilang dari branch. Setelah penolakan "stale info", lihat dulu
sebelum push lagi: `git log feat..origin/feat`.

Sebagian editor melakukan fetch di background, dan efeknya sama. Aturan yang
tidak bergantung pada tool: tulis ulang hanya branch yang tidak di-push orang
lain, dan jangan pernah `main`.

## Mengubah dan menambah remote

```bash
git remote -v                          # names and addresses
git remote show origin                 # branches and what pull and push do
git remote set-url origin <address>    # the repository moved, or HTTPS to SSH
git remote add <name> <address>        # a second remote
```

### Fork

Kamu ingin mengubah project yang tidak bisa kamu push. Di GitHub kamu membuat
**fork**, salinan repository milikmu sendiri, mem-push branch ke sana, lalu
membuka pull request dari fork-mu ke repository asalnya.

Lazimnya `origin` adalah fork-mu dan `upstream` adalah aslinya:

```bash
git clone git@github.com:ana/project.git
cd project
git remote add upstream https://github.com/someone/project.git
```

GitHub tidak memperbarui fork-mu dengan sendirinya. Sebelum mulai bekerja:

```bash
git fetch upstream
git switch main
git merge --ff-only upstream/main
git push origin main
```

`--ff-only` menolak kalau `main`-mu punya commit sendiri. Di fork seharusnya
tidak ada: bekerjalah di branch dan jadikan `main` salinan dari aslinya.
`gh repo fork --clone` melakukan fork, clone, dan kedua remote dalam satu
langkah.

::: note
Langkah-langkah fork tidak dijalankan terhadap GitHub untuk buku ini.
:::

## Yang perlu disampaikan ke Claude

Claude melihat `origin/main` lama yang sama denganmu, kecuali ia melakukan
fetch. Mulai session di repository bersama dengan:

```text
Run git fetch, then tell me how this branch compares with origin/main:
commits ahead, commits behind, and which files both sides changed. Do not
pull, merge or rebase.
```

Dan beri batasan untuk sisa session, atau taruh di `CLAUDE.md`
([Bab 12](12-claude-md-and-memory.html)):

```text
- Never push to main and never use git push --force.
- After a rebase of your own branch, stop and show me git status and the
  push command you want to run.
```

::: try-this
Buat folder latihannya lagi dengan nama baru, buka dua terminal, satu di `ana`
dan satu di `budi`, dan mainkan kedua orang itu: push dari yang satu, lihat
`git status` di yang lain sebelum dan sesudah `git fetch`.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Baca daftarnya

`exercises/08/homework/08a-01-branches.txt` berisi output `git branch -vv`.
Untuk setiap branch, sebutkan keadaannya dan apa yang kamu lakukan
berikutnya.

### Soal 2 — Conflict yang sama, dengan merge

Buat folder latihan dengan nama baru. Kali ini gabungkan commit Ana dan Budi
dengan `git pull --no-rebase`. Selesaikan conflict-nya dan push. Bandingkan
graph-nya dengan yang setelah rebase. Sisi mana yang menjadi `HEAD` di
penandanya?

### Soal 3 — Dipaksa atau tidak?

Untuk masing-masing, sebutkan push mana yang kamu pakai, atau apa yang kamu
lakukan sebagai gantinya:

1. Kamu me-rebase branch-mu sendiri `limit-name`. Tidak ada orang lain yang
   memakainya.
2. Kamu meng-amend commit terakhir di `main`, yang sudah di-push.
3. Push branch-mu sendiri gagal dengan "stale info".
4. Push `main` gagal dengan "fetch first".

### Tantangan — Menjaga fork tetap terbaru

Tanpa GitHub: pakai `remote.git` dari folder latihan sebagai "repository
asal", buat bare clone-nya sebagai "fork-mu", lalu clone fork itu. Tambahkan
repository asal sebagai `upstream`, push commit baru ke asal dari `budi`, dan
bawa commit itu ke fork-mu.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](08a-working-with-remotes-solutions.html).
