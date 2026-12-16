# 07. Branch dan membatalkan perubahan — Solusi PR

Script latihannya adalah `exercises/07/make-conflict.sh` dan
`exercises/07/make-mess.sh`. Hash milikmu akan berbeda dari yang ditampilkan.

## Soal 1 — Selesaikan sebuah conflict

**Cara memikirkannya.** Tugasnya meminta kedua baris, jadi penyelesaiannya
mempertahankan kedua sisi, satu sesudah yang lain, dan menghapus tiga baris
penanda.

**Solusi.**

```bash
bash make-conflict.sh p1
cd p1
git merge friendly
```

Edit `greeting.go` menjadi:

```go
package main

import "fmt"

func main() {
	fmt.Println("Snipbox is running")
	fmt.Println("Hi there, welcome to snipbox")
}
```

```bash
go run greeting.go
git add greeting.go
git commit --no-edit
git log --oneline --graph
```

    Snipbox is running
    Hi there, welcome to snipbox
    *   1bf4b37 Merge branch 'friendly'
    |\
    | * a2a32cc Make the greeting friendlier
    * | 84be4b3 Say that the server is running
    |/
    * 9e9dd52 Add greeting

Menjalankan program sebelum commit adalah cara memeriksa bahwa hasil
penyelesaiannya bisa dikompilasi dan melakukan apa yang diminta.

**Kesalahan yang sering terjadi.**

- Meninggalkan `=======` atau salah satu baris panah di file. `go run` gagal
  dengan syntax error; `git diff --check` menemukannya lebih dulu.
- Menjalankan `git commit` sebelum `git add`. Git menolak selama file itu
  masih ditandai unmerged.

## Soal 2 — Bereskan kekacauannya

**Cara memikirkannya.** Tiga masalah, tiga tempat: edit di `notes.txt` ada di
working tree (`restore`), commit yang buruk ada di riwayat yang sudah di-push
(`revert`), dan `ideas.txt` untracked (`stash -u`).

**Solusi.**

```bash
bash make-mess.sh p2
cd p2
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

## Soal 3 — Pilih perintahnya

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

## Tantangan — Conflict yang sama, dengan Claude

**Cara memikirkannya.** Kedua sisi conflict ini adalah program yang valid.
Pesan mana yang "benar" adalah keputusan produk, dan repository tidak
mencatatnya. Claude bisa membaca kedua pesan commit ("Make the greeting
friendlier" dan "Say that the server is running") dan menebak maksud
masing-masing, jadi usulan yang umum menggabungkan kedua ide dalam satu atau
dua baris. Itu sesuai dengan yang diminta Soal 1 hanya kalau kamu memberi
tahu apa yang kamu mau.

**Solusi.** Informasi yang tidak dimiliki Claude adalah keputusannya sendiri:
pesan mana yang harus dicetak program. Perbaikannya adalah memberikannya di
prompt:

```text
Resolve the conflict in greeting.go so the program prints
"Snipbox is running" and then "Hi there, welcome to snipbox" on the
next line. Run go run greeting.go to check, then stop. Do not commit.
```

Pelajaran umumnya: kalau conflict terjadi antara dua maksud, nyatakan maksud
yang kamu inginkan. Kalau sifatnya mekanis (misalnya dua import yang
ditambahkan di baris yang sama), Claude bisa menyelesaikannya dari kode saja,
dan kamu memeriksa diff-nya.
