# 07a. Membatalkan perubahan — Solusi PR

Script latihannya adalah `exercises/07/make-mess.sh`. Hash milikmu akan
berbeda dari yang ditampilkan.

## Soal 1 — Bereskan kekacauannya

**Cara memikirkannya.** Tiga masalah, tiga tempat: edit di `notes.txt` ada di
working tree (`restore`), commit yang buruk ada di riwayat yang sudah di-push
(`revert`), dan `ideas.txt` untracked (`stash -u`).

**Solusi.**

```bash
bash make-mess.sh p1
cd p1
git restore notes.txt
git revert --no-edit HEAD
git stash push -u -m ideas
git status
git stash pop
```

    [main 872d678] Revert "Tidy limits"
     Date: Wed Dec 16 11:59:59 2026 +0700
     1 file changed, 1 insertion(+), 1 deletion(-)
    Saved working directory and index state On main: ideas
    On branch main
    nothing to commit, working tree clean
    Already up to date.
    On branch main
    Untracked files:
      (use "git add <file>..." to include in what will be committed)
    	ideas.txt

    nothing added to commit but untracked files present (use "git add" to track)
    Dropped refs/stash@{0} (e5be71615cb747f4913948eafea1f6143548d58c)

`grep maxBody limits.go` sekarang menampilkan `20000` lagi.

**Kesalahan yang sering terjadi.**

- Menjalankan `git stash` tanpa `-u`. `ideas.txt` untracked, jadi tetap di
  folder dan working tree tidak bersih.
- Melakukan stash *lebih dulu*. `git stash -u` juga akan menyimpan edit yang
  tidak diinginkan di `notes.txt`, dan edit itu kembali saat `pop`.
- `git reset --hard HEAD~1` untuk langkah 2. Itu memperbaiki repository lokal,
  tapi soalnya menyebut commit itu sudah di-push.

## Soal 2 — Pilih perintahnya

**Solusi.**

1. `rm debug.log`, atau `git clean -n` untuk menampilkan file untracked lalu
   `git clean -f debug.log` untuk menghapusnya. `git restore` tidak berlaku:
   Git tidak menyimpan versi apa pun dari file untracked. Kalau Claude terus
   membuat file seperti itu, tambahkan satu baris ke `.gitignore`.
2. `git restore --staged main.go`. Edit-nya tetap di working tree.
3. `git commit --amend`, yang mengganti commit terakhir dengan commit baru dan
   membuka editor dengan pesan lama. `git reset --soft HEAD~1` lalu commit baru
   melakukan hal yang sama dalam dua langkah.
4. `git revert <hash>`. Perintah ini bisa dipakai untuk commit di tengah
   riwayat; commit-commit sesudahnya ada di file lain, jadi tidak diharapkan
   ada conflict.
5. `git reflog`, cari baris commit itu, lalu `git reset --hard` ke entri
   tersebut (atau `git switch -c rescue <hash>` untuk menaruhnya di branch baru
   tanpa menyentuh branch saat ini).

## Soal 3 — Satu file dari masa lalu

**Cara memikirkannya.** Kamu ingin isi satu file dari sebuah commit, bukan
membatalkan commit-nya. Itulah `restore --source`.

**Solusi.**

```bash
bash make-mess.sh p3
cd p3
git log --oneline
git restore --source=HEAD~2 limits.go
git commit -m "Restore the body limit" limits.go
```

    [main 965e316] Restore the body limit
     1 file changed, 1 insertion(+), 1 deletion(-)

Menyebut `limits.go` di perintah commit membuat editan di `notes.txt` tidak
ikut. Editan itu masih ada, belum di-commit.

Cara ini lebih baik daripada `revert` kalau commit yang buruk juga mengubah
hal-hal yang ingin kamu pertahankan, atau kalau beberapa commit mengubah file
itu dan kamu ingin satu versi sebelumnya. `revert` lebih baik kalau satu commit
salah seluruhnya, karena riwayatnya lalu mencatat commit mana yang dibatalkan.

**Kesalahan yang sering terjadi.**

- `git commit -am`. Baris yang tidak diinginkan di `notes.txt` ikut masuk.
- `git reset --hard HEAD~2`. Itu memundurkan seluruh repository dan juga
  menghapus editan yang belum di-commit.

## Tantangan — Branch yang terhapus

**Solusi.** `-d` menolak karena commit-nya tidak ada di branch lain:

    error: the branch 'idea' is not fully merged

Setelah `git branch -D idea`, reflog dari `HEAD` masih menyimpan commit itu:

```bash
git reflog
```

    965e316 HEAD@{0}: checkout: moving from idea to main
    dfa2d5d HEAD@{1}: commit: Add an idea
    965e316 HEAD@{2}: checkout: moving from main to idea
    965e316 HEAD@{3}: commit: Restore the body limit

```bash
git branch idea dfa2d5d
```

Pakai hash, bukan `HEAD@{1}`: nomornya bergeser setiap kali ada perintah yang
memindahkan `HEAD`.
