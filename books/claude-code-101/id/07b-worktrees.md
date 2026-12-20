# 07b. Worktree

Branch memisahkan dua jalur pekerjaan, tapi hanya ada satu working tree: untuk
mengerjakan `fix-notes` kamu harus pindah dari `main`. Kalau pekerjaan di
branch saat ini baru setengah jadi, kamu harus meng-commit atau men-stash-nya
dulu.

**Worktree** adalah folder kerja kedua dari repository yang sama, dengan
branch lain yang di-checkout. Kamu meninggalkan folder pertama apa adanya dan
melanjutkan di folder kedua. Halaman ini tentang perintah Git-nya. Cara
memakai worktree untuk beberapa session Claude ada di
[Bab 13a](13a-working-in-parallel.html) dan
[Bab 13b](13b-several-terminals.html).

## Membuat worktree

```bash
git worktree add ../snipbox-fix -b fix-notes
git worktree list
```

    Preparing worktree (new branch 'fix-notes')
    HEAD is now at a886df6 Add search stub
    /home/ana/snipbox     a886df6 [main]
    /home/ana/snipbox-fix a886df6 [fix-notes]

Argumen pertama adalah folder yang akan dibuat. Taruh di samping repository,
bukan di dalamnya, kalau tidak ia muncul sebagai folder untracked di
`git status`. (Worktree buatan Claude Code ada di dalam, di
`.claude/worktrees/`, karena itu path tersebut ada di `.gitignore`.)

| Perintah | Branch di folder baru |
|---|---|
| `git worktree add ../fix -b fix-notes` | Branch baru `fix-notes`, dari tempatmu berada |
| `git worktree add ../fix -b fix-notes main` | Branch baru `fix-notes`, dari `main` |
| `git worktree add ../friendly friendly` | Branch `friendly` yang sudah ada |
| `git worktree add ../fix` | Branch baru dengan nama folder itu, `fix` |
| `git worktree add --detach ../old v1.0.0` | Tanpa branch: commit dari sebuah tag, untuk dilihat atau di-build |

## Bekerja di dalamnya

```bash
cd ../snipbox-fix
git status
```

Setiap perintah Git bekerja seperti biasa, untuk branch folder ini. File,
branch, dan staging area-nya terpisah. Commit-nya dipakai bersama: commit yang
dibuat di sini langsung terlihat dari folder utama, tanpa push atau fetch.
Begitu juga isi repository lainnya, termasuk branch, remote, dan daftar stash.

Penghubungnya kecil saja. Di folder utama, `.git` adalah direktori berisi
seluruh repository. Di worktree, `.git` adalah file berisi satu baris:

    gitdir: /home/ana/snipbox/.git/worktrees/snipbox-fix

Karena itu worktree berhenti berfungsi kalau kamu menghapus atau memindahkan
folder utama, dan karena itu worktree dipindahkan dengan `git worktree move`,
bukan `mv`.

### Yang tidak ada di dalamnya

Worktree baru hanya berisi file yang dilacak. `.env`, database lokal, dan
program hasil build tetap di folder utama. Salin yang kamu butuhkan, atau
biarkan program membuatnya. Project yang menyimpan dependency di foldernya,
seperti `node_modules`, perlu menjalankan perintah install lagi; Go menyimpan
module di luar repository, jadi Snipbox bisa langsung di-build.

## Satu branch, satu folder

Sebuah branch hanya bisa di-checkout di satu worktree. Kalau tidak, commit di
satu folder akan memajukan branch yang sedang dipakai folder lain:

```bash
git worktree add ../snipbox-2 main
```

    Preparing worktree (checking out 'main')
    fatal: 'main' is already used by worktree at '/home/ana/snipbox'

Hal yang sama berlaku untuk `git switch` dan untuk menghapus branch itu. Di
`git branch`, tanda `+` menandai branch yang di-checkout di worktree lain:

      c-fix
    + friendly
    * main

Untuk melihat file dari branch yang sedang dipakai di tempat lain, tambahkan
`--detach`.

## Menghapusnya

Setelah branch-nya di-merge, atau kamu tidak melanjutkannya:

```bash
git worktree remove ../snipbox-fix
git branch -d fix-notes
```

Perintah pertama menghapus folder, perintah kedua menghapus branch. Menghapus
folder tidak menghapus commit. Git menolak kalau ada perubahan yang belum
di-commit atau file untracked:

    fatal: '../c-fix' contains modified or untracked files, use --force to delete it

Lihat isinya dengan `git -C ../c-fix status` sebelum memikirkan `--force`.
File yang diabaikan tidak menghentikan penghapusan: database lokal di folder
itu terhapus tanpa pemberitahuan.

| Situasi | Perintah |
|---|---|
| Kamu menghapus foldernya secara manual | `git worktree prune` menghapus catatan yang tertinggal |
| Kamu ingin memindahkannya | `git worktree move ../old ../new` |
| Foldernya ada di disk USB yang tidak selalu terpasang | `git worktree lock <path>` melindunginya dari `prune` |

## Branch, stash, worktree, atau clone?

| Yang kamu inginkan | Pakai |
|---|---|
| Memulai tugas, tanpa pekerjaan setengah jadi di folder | Branch |
| Menyisihkan pekerjaan setengah jadi selama beberapa menit | `git stash`, atau commit WIP di branch-nya |
| Memperbaiki sesuatu yang mendesak di tengah perubahan besar | Worktree |
| Menjalankan versi lama dan baru berdampingan | Worktree |
| Membiarkan session Claude kedua mengedit | Worktree |
| Menguji bahwa salinan baru bisa di-build, tanpa file lokalmu | `git clone` ke folder lain |

Clone adalah repository terpisah dengan branch dan stash sendiri. Kamu
memindahkan commit antar-clone dengan push dan fetch; antar-worktree tidak ada
yang perlu dipindahkan.

## Dengan Claude Code

Claude Code bisa membuat worktree dan memulai session di dalamnya:

```bash
claude --worktree fix-notes
```

Perintah ini membuat `.claude/worktrees/fix-notes/` di branch baru bernama
`worktree-fix-notes`. `-w` adalah bentuk pendeknya, dan tanpa nama Claude Code
membuatkan satu. `git worktree list` menampilkan worktree ini seperti yang
lain, dan perintah Git di halaman ini berlaku untuknya.

::: note
Claude Code membaca file `.worktreeinclude` (dengan sintaks `.gitignore`) yang
berisi daftar file yang diabaikan Git untuk disalin ke worktree yang
dibuatnya. `git worktree add` biasa tidak membacanya.
:::

::: try-this
Buat repository dengan `bash exercises/07/make-conflict.sh` dan nama folder
baru. Tambahkan dua worktree, masing-masing dengan branch baru. Di
masing-masing, tambahkan file baru yang berbeda lalu commit. Kemudian, dari
folder utama, merge kedua branch ke `main`. Seharusnya tidak muncul conflict,
karena kedua branch menyentuh file yang berbeda.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Branch yang sudah ada

Jalankan `bash make-conflict.sh p1`. Checkout `friendly` di folder kedua
`../p1-friendly`. Tunjukkan dengan satu perintah folder mana punya branch
mana. Lalu coba hapus branch `friendly` dari folder utama, dan jelaskan
pesannya.

### Soal 2 — Pilih

Branch, stash, worktree, atau clone? Beri satu kalimat alasan untuk
masing-masing.

1. Claude sedang me-refactor store di foldermu. Rekan kerja memintamu
   memeriksa bug di `main`.
2. Foldermu bersih dan kamu memulai fitur baru.
3. Kamu ingin tahu apakah langkah instalasi di readme berhasil untuk orang
   yang baru mengunduh project-nya.
4. Kamu ingin membandingkan layout halaman sebelum dan sesudah perubahan di
   dua tab browser.

### Soal 3 — Bersihkan

Di repository dari Soal 1, tambahkan worktree `../p1-fix` dengan file baru
yang belum di-commit. Lalu hapus folder `../p1-friendly` dengan `rm -r`.
Sekarang bawa repository ke keadaan di mana `git worktree list` menampilkan
satu baris dan hanya branch `main` yang tersisa, tanpa kehilangan file baru
itu. Catat setiap perintahnya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07b-worktrees-solutions.html).
