# 07. Branch dan membatalkan perubahan

Bab 6 membuat deretan commit yang lurus. Bab ini menambahkan dua hal yang
membuat Git aman dipakai: branch, yang menjauhkan eksperimen dari `main`,
dan perintah-perintah yang membatalkan perubahan di masing-masing dari tiga
tempat di Bab 6.

Dua script membuat repository latihan, supaya kamu bisa merusak sesuatu
dengan sengaja:

- `exercises/07/make-conflict.sh` membuat repository dengan dua branch yang
  mengubah baris yang sama.
- `exercises/07/make-mess.sh` membuat repository dengan sebuah commit yang
  buruk, satu edit yang tidak diinginkan, dan satu file yang harus disimpan.

Jalankan dengan Bash (macOS, Linux, WSL, atau Git Bash di Windows), dan beri
masing-masing nama folder yang belum ada:

```bash
bash make-conflict.sh conflict-practice
```

## Branch

Branch adalah sebuah nama yang menunjuk ke sebuah commit. `main` adalah
branch. Saat kamu commit, branch tempat kamu berada maju ke commit baru;
branch lain tetap di tempatnya.

```bash
git switch -c search
```

    Switched to a new branch 'search'

`-c` membuat branch lalu pindah ke sana. Tanpa `-c`, `git switch` pindah ke
branch yang sudah ada. `git branch` menampilkan daftarnya; tanda `*` menandai
branch saat ini:

```bash
git branch
```

      main
    * search

Commit yang dibuat sekarang masuk ke `search`. `main` tidak melihatnya sampai
kamu merge.

Cara kerja yang umum dengan Claude:

1. Di `main`, dengan working tree yang bersih, buat branch untuk tugasnya:
   `git switch -c add-search`.
2. Biarkan Claude bekerja. Commit sambil jalan.
3. Setelah tugas selesai dan di-review, merge ke `main`.
4. Kalau tugasnya tidak menghasilkan apa-apa, kembali ke `main` dan hapus
   branch-nya.

Kamu juga bisa meminta Claude mengerjakan langkah 1: "Create a branch called
`add-search` and work there." Periksa dengan `git branch` bahwa ia
melakukannya.

::: note
Nama branch tidak boleh berisi spasi. Nama pendek dengan tanda hubung sudah
lazim: `add-search`, `fix-login-redirect`. Sebagian tim menambahkan awalan
seperti `feature/` atau nomor issue.
:::

## Merge

Pindah ke branch yang akan menerima perubahan, lalu merge branch lain ke
dalamnya:

```bash
git switch main
git merge search
```

    Updating 8e32779..a886df6
    Fast-forward
     limits.go | 1 +
     1 file changed, 1 insertion(+)

**Fast-forward** berarti `main` tidak punya commit baru sendiri sejak `search`
dimulai, jadi Git hanya memajukan label `main`. Tidak perlu commit baru.

Kalau kedua branch punya commit baru, Git membuat **merge commit** dengan dua
parent. Kalau kedua sisi mengubah baris yang berbeda, Git menggabungkannya
sendiri. Kalau keduanya mengubah baris yang sama, kamu mendapat conflict.

Hapus branch setelah di-merge:

```bash
git branch -d search
```

    Deleted branch search (was a886df6).

`-d` menolak menghapus branch yang belum di-merge. `-D` tetap menghapusnya;
pakai untuk membuang eksperimen yang gagal.

## Conflict

Buat repository latihan dan lihat isinya:

```bash
bash make-conflict.sh conflict-practice
cd conflict-practice
git log --oneline --all --graph
```

    * e4cd434 Make the greeting friendlier
    | * 7173a1d Say that the server is running
    |/
    * 6dfcc5b Add greeting

`--graph` menggambar branch-branch-nya. Keduanya dimulai dari "Add greeting";
masing-masing mengubah baris yang sama di `greeting.go`. Merge:

```bash
git merge friendly
```

    Auto-merging greeting.go
    CONFLICT (content): Merge conflict in greeting.go
    Automatic merge failed; fix conflicts and then commit the result.

```bash
git status
```

    On branch main
    You have unmerged paths.
      (fix conflicts and run "git commit")
      (use "git merge --abort" to abort the merge)

    Unmerged paths:
      (use "git add <file>..." to mark resolution)
    	both modified:   greeting.go

    no changes added to commit (use "git add" and/or "git commit -a")

Git menulis kedua versi ke dalam file, di antara penanda:

```go
func main() {
<<<<<<< HEAD
	fmt.Println("Snipbox is running")
=======
	fmt.Println("Hi there, welcome to snipbox")
>>>>>>> friendly
}
```

Di antara `<<<<<<< HEAD` dan `=======` adalah branch-mu (`main`). Di antara
`=======` dan `>>>>>>> friendly` adalah branch yang sedang di-merge.
Menyelesaikan conflict berarti mengedit file menjadi seperti yang seharusnya,
dan menghapus tiga baris penanda. Kamu bisa mempertahankan satu sisi, sisi
lainnya, atau menulis sesuatu yang memakai keduanya:

```go
func main() {
	fmt.Println("Snipbox is running. Welcome!")
}
```

Lalu tandai sebagai selesai dan tuntaskan merge-nya:

```bash
git add greeting.go
git commit --no-edit
```

    [main 52a42f8] Merge branch 'friendly'

`--no-edit` mempertahankan pesan yang diusulkan Git. Graph sekarang
menunjukkan kedua jalur bergabung:

    *   52a42f8 Merge branch 'friendly'
    |\
    | * e4cd434 Make the greeting friendlier
    * | 7173a1d Say that the server is running
    |/
    * 6dfcc5b Add greeting

Kalau kamu belum siap menyelesaikannya, `git merge --abort` mengembalikan
semuanya seperti sebelum merge.

### Menyelesaikan conflict dengan Claude

Claude bisa menyelesaikan conflict. Ia membaca penandanya seperti kamu, dan
ia juga bisa membaca commit di masing-masing sisi untuk memahami tujuan
setiap perubahan:

```text
git merge friendly stopped with a conflict in greeting.go. Read the
commits on both branches, explain what each side wanted, and propose a
resolution. Do not run git add or git commit; I will check first.
```

Kalimat terakhir itu penting. Penyelesaian conflict adalah keputusan tentang
perilaku mana yang menang. Baca versi file buatan Claude dan `git diff`
sebelum kamu men-stage-nya. Conflict di kode yang tidak kamu pahami adalah
alasan untuk bertanya, bukan untuk menerima.

::: warn
Setelah menyelesaikan conflict, cari sisa penanda di file sebelum commit:
`git diff --check` melaporkan baris yang masih berisinya. Sebelum di-stage,
perintah itu mencetak:

    greeting.go:6: leftover conflict marker
    greeting.go:8: leftover conflict marker
    greeting.go:10: leftover conflict marker

Baris `<<<<<<<` di file Go adalah error kompilasi, tapi di template, file
konfigurasi, atau file Markdown bisa lolos tanpa disadari.
:::

## Undo: perintah mana untuk tempat mana

Setiap perintah undo bekerja di salah satu dari tiga tempat di Bab 6. Pilih
perintahnya dengan bertanya di mana perubahan yang ingin kamu batalkan
berada.

| Yang ingin dibatalkan | Perintah | Mengubah riwayat? |
|---|---|---|
| Edit di working tree, belum di-stage | `git restore <file>` | Tidak |
| Perubahan yang sudah di-stage (edit-nya tetap) | `git restore --staged <file>` | Tidak |
| Commit yang mungkin sudah dimiliki orang lain | `git revert <commit>` | Menambah commit |
| Commit terakhir, belum di-push | `git reset <commit>` | Ya |
| Pekerjaan yang ingin disisihkan untuk nanti | `git stash` | Tidak |

Repository latihan dari `make-mess.sh` punya satu dari setiap masalah itu:

```bash
bash make-mess.sh mess
cd mess
git status
```

    On branch main
    Changes not staged for commit:
      (use "git add <file>..." to update what will be committed)
      (use "git restore <file>..." to discard changes in working directory)
    	modified:   notes.txt

    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	ideas.txt

    no changes added to commit (use "git add" and/or "git commit -a")

```bash
git log --oneline
```

    7ec2754 Tidy limits
    9fc222a Add notes
    5b2fdeb Add size limits

### git restore

Buang edit di `notes.txt`:

```bash
git restore notes.txt
```

File itu kembali ke versi di commit terakhir. Ini tidak bisa dibatalkan:
edit yang tidak pernah di-stage atau di-commit tidak tersimpan di mana pun di
Git.

Ini perintah untuk "Claude mengubah file yang tidak ingin aku ubah". Setelah
sebuah giliran, `git status` menampilkan daftar file-nya; `git restore` yang
kamu tolak. Dengan `git restore .` kamu menolak setiap perubahan yang belum
di-stage di folder itu.

### git revert

Commit "Tidy limits" punya bug: commit itu mengubah batas body dari 20000
menjadi 20.

```bash
git show HEAD
```

```diff
     Tidy limits

diff --git a/limits.go b/limits.go
index c08cf69..be52c59 100644
--- a/limits.go
+++ b/limits.go
@@ -2,5 +2,5 @@ package main
 
 const (
 	maxTitle = 100
-	maxBody  = 20000
+	maxBody  = 20
 )
```

`git revert` membuat commit baru yang melakukan kebalikannya:

```bash
git revert --no-edit HEAD
git log --oneline
```

    [main ea625be] Revert "Tidy limits"
     Date: Wed Dec 16 11:55:27 2026 +0700
     1 file changed, 1 insertion(+), 1 deletion(-)
    ea625be Revert "Tidy limits"
    7ec2754 Tidy limits
    9fc222a Add notes
    5b2fdeb Add size limits

Commit yang buruk masih ada di riwayat, begitu juga pembatalannya. Justru itu
tujuannya: siapa pun yang sudah punya commit buruk itu tidak perlu menulis
ulang apa pun. Pakai `revert` untuk apa pun yang sudah di-push. Perintah ini
juga bisa dipakai untuk commit lama di tengah riwayat, selama commit-commit
sesudahnya tidak dibangun di atas baris yang sama.

### git reset

`git reset` memundurkan branch saat ini ke commit sebelumnya. Commit-commit
sesudahnya hilang dari branch. Apa yang terjadi dengan perubahannya
bergantung pada opsinya:

| Opsi | Branch mundur | Staging area | Working tree |
|---|---|---|---|
| `--soft` | ya | menyimpan perubahan, dalam keadaan staged | tidak berubah |
| `--mixed` (default) | ya | di-reset | menyimpan perubahan, belum di-stage |
| `--hard` | ya | di-reset | **di-reset: perubahannya hilang** |

`--soft` untuk "ulangi commit terakhir": perbaiki pesannya, tambahkan file
yang terlupa.

```bash
git reset --soft HEAD~1
git status --short
```

    M  limits.go

Perubahannya masih di-stage. Commit lagi dengan pesan yang lebih baik.

Default-nya, `--mixed`, untuk "pecah commit terakhir": perubahannya kembali
ke working tree, belum di-stage, dan kamu bisa `git add` lalu meng-commit-nya
per bagian.

```bash
git reset HEAD~1
```

    Unstaged changes after reset:
    M	limits.go

`--hard` membuang perubahannya:

```bash
git reset --hard HEAD~1
```

    HEAD is now at b87d287 Add notes

::: warn
`git reset --hard` menghapus pekerjaan yang belum di-commit di working tree,
tanpa konfirmasi. Dan jangan `reset` commit yang sudah kamu push: salinan di
server masih memilikinya, dan push berikutnya ditolak atau, kalau dipaksa,
menghapusnya juga untuk semua orang lain. Untuk commit yang sudah di-push,
pakai `revert`.
:::

Commit yang dihapus oleh `reset` tidak langsung hilang. Misalkan di
repository `make-mess.sh` yang baru kamu menjalankan `git reset --hard HEAD~2`
dan menghapus "Add notes" dan "Tidy limits". `git reflog` menampilkan setiap
posisi yang pernah ditempati branch:

```bash
git reflog
```

    d9f762b HEAD@{0}: reset: moving to HEAD~2
    46b7291 HEAD@{1}: commit: Tidy limits
    c9a492c HEAD@{2}: commit: Add notes
    d9f762b HEAD@{3}: commit (initial): Add size limits

```bash
git reset --hard HEAD@{1}
```

    HEAD is now at 46b7291 Tidy limits

Reflog bersifat lokal dan entri-entrinya kedaluwarsa setelah beberapa minggu,
tapi untuk momen "aku baru saja me-reset hal yang salah" itu sudah cukup.
Perubahan yang belum di-commit tidak ada di reflog; itulah sebabnya kamu
commit sebelum prompt besar.

### git stash

Stash menyisihkan perubahan saat ini dan meninggalkan working tree yang
bersih. Pakai saat kamu butuh tree yang bersih sekarang (untuk pindah branch,
atau supaya Claude memulai tugas dari keadaan yang diketahui) dan ingin
perubahanmu kembali nanti.

```bash
git stash push -u -m "notes draft"
```

    Saved working directory and index state On main: notes draft

`-u` mengikutsertakan file untracked, seperti `ideas.txt` yang baru. Tanpa
itu, file untracked tetap di folder. `-m` memberi nama stash-nya.

```bash
git stash list
```

    stash@{0}: On main: notes draft

```bash
git stash pop
```

`pop` mengembalikan perubahannya dan menghapus stash. Kalau file-file berubah
sementara itu, `pop` bisa conflict seperti merge; selesaikan dengan cara yang
sama. Stash mudah terlupa. Untuk apa pun yang ingin kamu simpan lebih dari
satu jam, commit di sebuah branch lebih baik.

## Meminta Claude membatalkan

Claude tahu perintah-perintah ini, dan di permission mode default ia bertanya
sebelum menjalankan masing-masing, jadi kamu bisa membaca perintahnya lebih
dulu. Beberapa prompt:

```text
Undo your changes to handlers.go but keep the ones in store.go.
```

```text
The last commit has a bug. It is already pushed. Revert it.
```

Prompt kedua menyebut "already pushed". Itu memberi tahu Claude perintah mana
yang tepat. Tanpa itu, Claude harus menebak, atau bertanya. Bandingkan
perintah yang diusulkannya dengan tabel di atas sebelum kamu menyetujuinya,
dan lihat dua kali setiap `reset --hard`, `push --force`, `clean -f`, atau
`checkout .`: perintah-perintah itu membuang pekerjaan. Bab 14 menunjukkan
cara menolak perintah seperti itu di setting project.

## Worktree

Branch memungkinkan kamu memisahkan dua jalur pekerjaan, tapi hanya ada satu
working tree: untuk mengerjakan `fix-notes` kamu harus pindah dari `main`.
**Worktree** adalah folder kerja kedua dari repository yang sama, di branch
lain:

```bash
git worktree add ../snipbox-fix -b fix-notes
git worktree list
```

    Preparing worktree (new branch 'fix-notes')
    HEAD is now at a886df6 Add search stub
    /home/ana/snipbox     a886df6 [main]
    /home/ana/snipbox-fix a886df6 [fix-notes]

Kedua folder berbagi riwayat yang sama. Commit yang dibuat di satu folder
terlihat dari folder lainnya. Hapus worktree setelah selesai:

```bash
git worktree remove ../snipbox-fix
```

Worktree memungkinkan dua session Claude bekerja bersamaan tanpa mengedit
file yang sama: satu di setiap folder, masing-masing di branch sendiri.
Claude Code bisa membuatnya sendiri:

```bash
claude --worktree fix-notes
```

Perintah ini membuat `.claude/worktrees/fix-notes/` di branch baru bernama
`worktree-fix-notes` dan memulai session di sana. `-w` adalah bentuk
pendeknya, dan tanpa nama Claude Code membuatkan satu. Itulah sebabnya
`.gitignore` di Bab 6 punya baris untuk `.claude/worktrees/`.

::: note
Worktree baru hanya berisi file yang dilacak. `.env` dan database lokalmu
tidak ikut tersalin. Claude Code membaca file `.worktreeinclude` (dengan
sintaks `.gitignore`) yang berisi daftar file untracked untuk disalin ke
worktree baru.
:::

::: try-this
Buat dua worktree dari sebuah repository latihan. Di masing-masing, ubah file
yang berbeda lalu commit. Kemudian, dari folder utama, merge kedua branch ke
`main`. Seharusnya tidak muncul conflict, karena kedua branch menyentuh file
yang berbeda.
:::

## PR

Semua soal memakai kedua script latihan. Buat folder latihan baru untuk
setiap soal. Prompt dari bab ini ada di `exercises/07/prompts.txt`.

::: homework
### Soal 1 — Selesaikan sebuah conflict

Jalankan `bash make-conflict.sh p1`, lalu merge `friendly` ke `main`.
Selesaikan conflict-nya supaya program mencetak `Snipbox is running` lalu, di
baris kedua, `Hi there, welcome to snipbox`. Tuntaskan merge-nya. Tampilkan
graph-nya dengan `git log --oneline --graph`.

### Soal 2 — Bereskan kekacauannya

Jalankan `bash make-mess.sh p2`. Tanpa kehilangan `ideas.txt`:

1. Buang baris yang tidak diinginkan di `notes.txt`.
2. Batalkan commit "Tidy limits", dengan anggapan commit itu sudah di-push.
3. Sisihkan `ideas.txt` dengan stash, periksa bahwa `git status` bersih, lalu
   kembalikan.

Catat setiap perintah yang kamu pakai.

### Soal 3 — Pilih perintahnya

Perintah mana yang cocok, dan mengapa?

1. Claude menambahkan file `debug.log` yang tidak kamu inginkan. File itu
   untracked.
2. Kamu tidak sengaja men-stage `main.go` dan ingin membatalkan stage-nya,
   dengan edit tetap ada.
3. Pesan commit terakhir ada typo. Belum di-push.
4. Sebuah commit dari minggu lalu, sudah di-push, memasukkan bug. Beberapa
   commit datang sesudahnya, di file lain.
5. Kamu menjalankan `git reset --hard HEAD~3` dan butuh salah satu commit itu
   kembali.

### Tantangan — Conflict yang sama, dengan Claude

Jalankan `bash make-conflict.sh p4` lalu merge. Minta Claude mengusulkan
penyelesaian dengan prompt dari bab ini, tanpa men-stage atau commit.
Bandingkan usulannya dengan milikmu dari Soal 1. Lalu jawab: apa yang perlu
diketahui Claude untuk membuat pilihan yang "benar", yang tidak diberitahukan
oleh repository?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07-branches-and-undo-solutions.html).
