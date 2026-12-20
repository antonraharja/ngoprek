# 07. Branch — Solusi PR

Script latihannya adalah `exercises/07/make-conflict.sh`. Hash milikmu akan berbeda dari yang ditampilkan.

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

## Soal 2 — Dari mana branch dimulai?

**Cara memikirkannya.** Branch baru dimulai di commit tempat kamu berada,
kecuali kamu menyebut commit lain setelah nama branch-nya.

**Solusi.**

```bash
bash make-conflict.sh p2
cd p2
git switch friendly
git switch -c from-here
git switch -c from-main main
git log --oneline from-here
git log --oneline from-main
git branch -m from-here greeting-2
git switch main
git branch --no-merged
```

`from-here` punya "Make the greeting friendlier" dan "Add greeting".
`from-main` punya "Say that the server is running" dan "Add greeting".
Perintah terakhir menampilkan `friendly` dan `greeting-2`: keduanya berisi
commit yang tidak dimiliki `main`.

**Kesalahan yang sering terjadi.**

- Menjalankan `git branch --no-merged` saat berada di `friendly`. Perintah itu
  membandingkan dengan branch saat ini, jadi jawabannya berubah sesuai
  tempatmu. `git branch --no-merged main` sama hasilnya dari mana pun.

## Soal 3 — Editan di branch yang salah

**Solusi.**

1. `git switch -c my-task`. Editan yang belum di-commit ikut pindah, dan
   `main` tidak pernah mendapat commit.
2. Buat branch di commit itu, lalu mundurkan `main`:

   ```bash
   git switch -c my-task
   git branch -f main HEAD~1
   ```

   `git branch -f main HEAD~1` memindahkan nama `main` ke commit sebelumnya.
   Kamu berada di `my-task`, jadi tidak ada file yang berubah. Dengan perintah
   dari 07a: `git branch my-task` saat di `main`, lalu
   `git reset --hard HEAD~1`. Periksa `git status` dulu: `--hard` juga
   menghapus editan yang belum di-commit.

**Kesalahan yang sering terjadi.**

- `git reset --hard` sebelum branch-nya ada. Commit itu lalu hanya ada di
  reflog.
- Melakukan ini setelah push. Orang lain mungkin sudah punya commit itu; pakai
  revert.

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
