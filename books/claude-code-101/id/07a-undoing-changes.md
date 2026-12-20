# 07a. Membatalkan perubahan

Setiap perintah undo di Git bekerja di salah satu dari tiga tempat di
[Bab 06](06-git-basics.html): working tree, staging area, atau commit. Halaman
ini membahasnya satu per satu: `restore`, `clean`, `commit --amend`, `revert`,
`reset`, reflog, dan `stash`.

`exercises/07/make-mess.sh` membuat repository latihan dengan sebuah commit
yang buruk, satu edit yang tidak diinginkan, dan satu file yang harus
disimpan. Beri nama folder yang belum ada. Hash milikmu akan berbeda dari yang
ditampilkan.

## Perintah mana untuk tempat mana

Setiap perintah undo bekerja di salah satu dari tiga tempat di Bab 6. Pilih
perintahnya dengan bertanya di mana perubahan yang ingin kamu batalkan
berada.

| Yang ingin dibatalkan | Perintah | Mengubah riwayat? |
|---|---|---|
| Edit di working tree, belum di-stage | `git restore <file>` | Tidak |
| Perubahan yang sudah di-stage (edit-nya tetap) | `git restore --staged <file>` | Tidak |
| Commit yang mungkin sudah dimiliki orang lain | `git revert <commit>` | Menambah commit |
| Commit terakhir, belum di-push | `git reset <commit>` | Ya |
| File untracked yang tidak kamu inginkan | `git clean` | Tidak |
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

`git restore` juga bisa mengambil file dari commit yang lebih lama, dengan
`--source`. File lain dan riwayatnya tidak berubah:

```bash
git restore --source=HEAD~1 limits.go
git status --short
```

     M limits.go

Isi yang lama sekarang menjadi perubahan biasa yang belum di-commit. Baca
`git diff`, lalu commit atau buang. Tanpa `--source`, file-nya diambil dari
staging area, yang biasanya sama dengan commit terakhir.

### git clean

`git restore` tidak berpengaruh pada file untracked: Git tidak punya versi
untuk dikembalikan. Saat Claude meninggalkan file coret-coretan, tampilkan
dulu daftarnya:

```bash
git clean -n
```

    Would remove ideas.txt

`-n` hanya menunjukkan apa yang akan terjadi. `git clean -f <file>` menghapus
satu file, `git clean -f` semuanya, `-d` mengikutsertakan folder. File
untracked yang sudah dihapus tidak bisa dikembalikan dengan Git. Di sini
daftarnya berisi `ideas.txt`, yang ingin kamu simpan, jadi langkah berikutnya
yang benar adalah tidak menjalankan `-f`.

Jangan pernah menambahkan `-x` tanpa membaca daftarnya: opsi itu juga
menghapus file yang *diabaikan*, seperti `.env` dan database lokalmu.

### git commit --amend

Untuk commit terakhir, kalau belum di-push: ganti dengan commit yang sudah
diperbaiki.

```bash
git commit --amend -m "Tidy the limits"
```

    [main bac6c83] Tidy the limits
     Date: Sun Dec 20 08:02:23 2026 +0700
     1 file changed, 1 insertion(+), 1 deletion(-)

Untuk menambahkan file yang terlupa, stage file itu lalu jalankan
`git commit --amend --no-edit`. Semua yang di-stage ikut masuk ke commit, jadi
lihat `git status` dulu. Commit-nya mendapat hash baru: itu commit baru di
tempat commit yang lama.

Contoh-contoh berikutnya dilanjutkan tanpa kedua langkah ini.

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

Kalau commit-commit sesudahnya menyentuh baris yang sama, `revert` berhenti
dengan conflict. Selesaikan seperti di [Bab 07](07-branches-and-undo.html) dan
tuntaskan dengan `git revert --continue`. `git revert --abort` membatalkannya.

Merge commit punya dua induk, dan `revert` perlu tahu sisi mana yang
dipertahankan:

    error: commit 33b941b7bbaee9d88e6ca2f6f7e998a3a0bd5fad is a merge but no -m option was given.
    fatal: revert failed

`git revert -m 1 <commit>` mempertahankan sisi yang *menerima* merge, biasanya
`main`, dan mengeluarkan apa yang dibawa branch itu.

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

### Mengembalikan branch yang terhapus

`git branch -D` menghapus branch dengan commit yang tidak ada di tempat lain.
Git mencetak hash-nya saat itu:

    Deleted branch idea (was dfa2d5d).

Commit-nya masih ada, seperti setelah `reset`. Buat branch di hash itu, atau
cari dengan `git reflog` kalau pesannya sudah tergulung:

```bash
git branch idea dfa2d5d
```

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
`checkout .`: perintah-perintah itu membuang pekerjaan. 
[Bab 14](14-permissions-and-settings.html) menunjukkan cara menolak perintah
seperti itu di setting project.

Di dalam session kamu juga punya `/rewind`, yang membatalkan editan file
buatan Claude tanpa Git ([Bab 05](05-why-version-control.html) membandingkan
keduanya).

::: try-this
Jalankan `bash exercises/07/make-mess.sh` dengan nama folder baru. Commit
editan di `notes.txt`, lalu buang commit itu dengan
`git reset --hard HEAD~1`, dan kembalikan dengan bantuan `git reflog`. Coba
sekali di sini, sebelum kamu membutuhkannya.
:::

## PR (pekerjaan rumah)

Buat folder latihan baru untuk setiap soal.

::: homework
### Soal 1 — Bereskan kekacauannya

Jalankan `bash make-mess.sh p1`. Tanpa kehilangan `ideas.txt`:

1. Buang baris yang tidak diinginkan di `notes.txt`.
2. Batalkan commit "Tidy limits", dengan anggapan commit itu sudah di-push.
3. Sisihkan `ideas.txt` dengan stash, periksa bahwa `git status` bersih, lalu
   kembalikan.

Catat setiap perintah yang kamu pakai.

### Soal 2 — Pilih perintahnya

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

### Soal 3 — Satu file dari masa lalu

Jalankan `bash make-mess.sh p3`. Kembalikan `limits.go` ke versi di commit
pertama dan commit hasilnya, tanpa menyentuh `notes.txt` dan `ideas.txt`.
Kapan ini lebih baik daripada `git revert`?

### Tantangan — Branch yang terhapus

Di folder yang sama, commit `ideas.txt` di branch baru `idea`, kembali ke
`main`, lalu hapus branch-nya. Git menolak `-d`; mengapa? Hapus dengan `-D`,
lalu kembalikan tanpa menggulir ke atas untuk mencari hash-nya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07a-undoing-changes-solutions.html).
