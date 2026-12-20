# 07. Branch

Bab 6 membuat deretan commit yang lurus. Bab ini menambahkan branch: jalur
commit terpisah yang menjauhkan eksperimen dari `main`. Kamu membuatnya,
me-merge-nya, menyelesaikan conflict saat dua branch mengubah baris yang sama,
dan menjaga daftar branch tetap rapi.

Dua topik terkait punya halaman sendiri: membatalkan perubahan
([07a](07a-undoing-changes.html)) dan worktree ([07b](07b-worktrees.html)).

Script `exercises/07/make-conflict.sh` membuat repository latihan dengan dua
branch yang mengubah baris yang sama, supaya kamu bisa merusak sesuatu dengan
sengaja. Jalankan dengan Bash (macOS, Linux, WSL, atau Git Bash di Windows),
dan beri nama folder yang belum ada:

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

## Merawat branch

`git branch -v` menampilkan ke mana setiap branch menunjuk. Di repository
latihan, sebelum merge:

```bash
git branch -v
```

      friendly e4cd434 Make the greeting friendlier
    * main     7173a1d Say that the server is running

| Perintah | Fungsinya |
|---|---|
| `git branch --no-merged` | Branch dengan commit yang tidak dimiliki branch saat ini |
| `git branch --merged` | Branch yang bisa dihapus tanpa kehilangan commit |
| `git branch -m <lama> <baru>` | Ganti nama branch |
| `git switch -c <nama> <commit>` | Mulai branch dari commit atau branch lain |
| `git switch -` | Kembali ke branch sebelumnya |

`git switch -c` mulai dari tempat kamu berada. Kalau kamu di `search` lalu
membuat `fix-login`, branch baru itu juga berisi pekerjaan search yang belum
selesai. Untuk mulai dari `main` di mana pun kamu berada:

```bash
git switch -c fix-login main
```

Ini mudah terjadi dengan Claude: kamu menyelesaikan satu tugas, meminta tugas
berikutnya "di branch baru", dan branch baru itu tumbuh dari branch yang lama.
Sebutkan titik awalnya di prompt: "Create a branch `fix-login` from `main`."

### Pindah branch dengan perubahan yang belum di-commit

Perubahan yang belum di-commit adalah milik folder, bukan milik branch. Saat
kamu pindah, Git membawanya kalau bisa. Kalau branch lain punya versi berbeda
dari file yang sama, Git menolak:

```bash
git switch friendly
```

    error: Your local changes to the following files would be overwritten by checkout:
    	greeting.go
    Please commit your changes or stash them before you switch branches.
    Aborting

Tidak ada yang berubah. Commit di branch saat ini, atau sisihkan perubahannya
dengan `git stash` ([Bab 07a](07a-undoing-changes.html)).

Yang perlu diwaspadai justru saat Git tidak menolak: kamu pindah ke `main`
dengan editan di folder, editannya ikut, dan commit berikutnya menaruhnya di
`main`. Jalankan `git status` sebelum pindah.

Kamu terlanjur mengubah sesuatu di `main` dan belum commit? Perilaku yang sama
membantu: `git switch -c my-task` membawanya ke branch baru.

### Detached HEAD

Kamu juga bisa men-checkout sebuah commit, bukan branch, untuk melihat kode
lama:

```bash
git switch --detach main~1
git status
```

    HEAD is now at 6dfcc5b Add greeting
    HEAD detached at 6dfcc5b
    nothing to commit, working tree clean

**Detached HEAD** berarti kamu berada di sebuah commit dan tidak di branch
mana pun. Melihat-lihat dan menjalankan test tidak masalah. Commit yang dibuat
di sini tidak termasuk branch mana pun, dan tidak terlihat lagi setelah kamu
pindah. Untuk menyimpannya, buat branch dulu: `git switch -c <nama>`.
`git switch -` membawamu kembali.

## Lebih lanjut tentang bab ini

Dua halaman melanjutkan dari sini. Baca 07a sebelum mini-proyek; 07b bisa
menunggu sampai kamu ingin membuka dua pekerjaan sekaligus:

- [07a Membatalkan perubahan](07a-undoing-changes.html): restore, revert,
  reset, stash, dan kapan memakai yang mana
- [07b Worktree](07b-worktrees.html): beberapa branch di-checkout di beberapa
  folder

## PR (pekerjaan rumah)

Buat folder latihan baru untuk setiap soal. Prompt dari bab ini ada di
`exercises/07/prompts.txt`.

::: homework
### Soal 1 — Selesaikan sebuah conflict

Jalankan `bash make-conflict.sh p1`, lalu merge `friendly` ke `main`.
Selesaikan conflict-nya supaya program mencetak `Snipbox is running` lalu, di
baris kedua, `Hi there, welcome to snipbox`. Tuntaskan merge-nya. Tampilkan
graph-nya dengan `git log --oneline --graph`.

### Soal 2 — Dari mana branch dimulai?

Jalankan `bash make-conflict.sh p2`. Pindah ke `friendly`, lalu buat dua
branch: `from-here` tanpa menyebut titik awal, dan `from-main` yang dimulai
dari `main`. Pakai `git log --oneline` di masing-masing untuk menunjukkan
bedanya. Lalu ganti nama `from-here` menjadi `greeting-2` dan tampilkan branch
yang belum di-merge ke `main`.

### Soal 3 — Editan di branch yang salah

Kamu di `main`. Kamu meminta Claude membuat perubahan, ia mengedit
`greeting.go`, dan baru sekarang kamu sadar belum membuat branch.

1. Belum ada yang di-commit. Apa yang kamu jalankan?
2. Claude juga sudah meng-commit-nya, di `main`, belum di-push. Apa yang kamu
   jalankan? (Kamu butuh satu perintah dari
   [Bab 07a](07a-undoing-changes.html).)

### Tantangan — Conflict yang sama, dengan Claude

Jalankan `bash make-conflict.sh p4` lalu merge. Minta Claude mengusulkan
penyelesaian dengan prompt dari bab ini, tanpa men-stage atau commit.
Bandingkan usulannya dengan milikmu dari Soal 1. Lalu jawab: apa yang perlu
diketahui Claude untuk membuat pilihan yang "benar", yang tidak diberitahukan
oleh repository?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07-branches-and-undo-solutions.html).
