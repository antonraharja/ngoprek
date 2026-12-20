# 06a. Membaca riwayat dan staging per bagian

[Bab 06](06-git-basics.html) menunjukkan `git log`, `git diff`, dan
`git add`. Halaman ini melangkah lebih jauh dengan masing-masing: menemukan
satu commit di antara banyak, membandingkan dua versi mana pun, mencari commit
yang merusak sesuatu, dan meng-commit hanya sebagian perubahan di sebuah file.

Kamu lebih sering membutuhkannya dengan agent daripada tanpa agent. Claude
menulis commit lebih cepat daripada kamu membacanya, jadi seminggu kemudian
riwayat adalah tempat untuk mencari tahu apa yang terjadi.

Buat repository latihannya:

```bash
bash exercises/06/practice/06a-make-history.sh history
cd history
git log --oneline
```

    afbbbe5 Add a license line
    4034daa Rename title.go to validate.go
    27e248b Check the body length
    a92eb38 Say how to run it
    fa2d638 Add a tag limit
    ba614e7 Check the title length
    9eda333 Add readme
    7eb08bb Add size limits

Script-nya memakai nama dan tanggal yang tetap, jadi hash milikmu sama dengan
yang di sini.

## Menyebut sebuah commit

Sebagian besar perintah menerima commit dalam salah satu bentuk ini:

| Bentuk | Artinya |
|---|---|
| `fa2d638` | Commit dengan hash ini |
| `HEAD` | Commit tempat kamu berada |
| `HEAD~3` | Tiga commit sebelum `HEAD` |
| `main`, `search` | Commit terbaru di branch itu |
| `v1.0.0` | Commit dari sebuah tag ([Bab 31](31-versions-and-releases.html)) |
| `A..B` di `git log` | Commit di `B` yang tidak ada di `A` |

## Menyaring log

```bash
git log --oneline --author=budi
```

    4034daa Rename title.go to validate.go
    fa2d638 Add a tag limit
    ba614e7 Check the title length

```bash
git log --oneline -- readme.md
```

    afbbbe5 Add a license line
    a92eb38 Say how to run it
    9eda333 Add readme

| Opsi | Menampilkan |
|---|---|
| `-5` | Lima yang terbaru |
| `--author=budi` | Commit dari penulis ini |
| `--since="2 days ago"`, `--until=...` | Commit dalam suatu rentang waktu |
| `--grep=limit -i` | Commit yang *pesannya* berisi kata itu, huruf besar atau kecil |
| `-S maxTags` | Commit yang menambah atau menghapus *teks ini di kode* |
| `-- <path>` | Commit yang mengubah file atau folder ini |
| `-p` | Diff setiap commit juga |
| `--stat` | File yang berubah di setiap commit |
| `--graph --all` | Semua branch, sebagai gambar |

Opsi-opsinya bisa digabung. `git log -p -S maxBody -- limits.go` menampilkan
setiap commit yang menambah atau menghapus teks itu di file itu, beserta
diff-nya.

File yang diganti namanya tampak lebih muda dari sebenarnya:

```bash
git log --oneline -- validate.go
git log --oneline --follow -- validate.go
```

    4034daa Rename title.go to validate.go

    4034daa Rename title.go to validate.go
    ba614e7 Check the title length

`--follow` melanjutkan melewati penggantian nama, untuk satu file sekaligus.

### Riwayat beberapa baris

`git blame` menampilkan commit terakhir untuk setiap baris. `git log -L`
menampilkan semuanya, untuk rentang baris atau mulai dari sebuah pola:

```bash
git log -L '/maxBody/,+1:limits.go' --oneline
```

```diff
fa2d638 Add a tag limit

diff --git a/limits.go b/limits.go
--- a/limits.go
+++ b/limits.go
@@ -5,1 +6,1 @@
-	maxBody  = 20000
+	maxBody  = 2000
7eb08bb Add size limits

diff --git a/limits.go b/limits.go
--- /dev/null
+++ b/limits.go
@@ -0,0 +5,1 @@
+	maxBody  = 20000
```

Commit itu bernama "Add a tag limit", dan ia juga mengubah batas body dari
20000 menjadi 2000. Pesannya tidak menyebutkan itu. Perubahan seperti inilah
yang kamu cari saat me-review commit buatan agent.

## Membandingkan dua versi

`git diff` menerima dua commit, yang lebih lama lebih dulu:

```bash
git diff --stat HEAD~3 HEAD
git diff --name-status HEAD~3 HEAD
```

     body.go                 | 5 +++++
     readme.md               | 2 ++
     title.go => validate.go | 0
     3 files changed, 7 insertions(+)
    A	body.go
    M	readme.md
    R100	title.go	validate.go

`A` berarti ditambahkan, `M` diubah, `D` dihapus, `R100` diganti nama dengan
isi 100 persen sama. Tambahkan `-- <path>` untuk membatasi diff ke satu file.

Setelah session panjang dengan beberapa commit, beginilah cara membaca
hasilnya sebagai satu perubahan: `git diff <commit sebelum session> HEAD`.

Opsi yang membuat diff lebih mudah dibaca:

- `-w` mengabaikan perubahan spasi dan tab, sehingga format ulang tidak
  terlihat.
- `--word-diff` menandai kata yang berubah di dalam baris, berguna untuk
  tulisan.

## Menemukan commit yang merusaknya

`check.sh` di repository latihan mewakili sebuah test. Test itu lulus kalau
batas body adalah 20000:

```bash
bash check.sh; echo $?
```

    1

Sekarang test itu gagal, padahal lulus di commit pertama. `git bisect`
mencari di antara keduanya. Ia men-checkout commit di tengah, kamu menjawab
baik atau buruk, dan ia membagi dua sisanya:

```bash
git bisect start
git bisect bad              # the current commit fails
git bisect good HEAD~7      # this one passed
```

    Bisecting: 3 revisions left to test after this (roughly 2 steps)
    [fa2d6381c41c226bbfe2ec59e02f02474a277579] Add a tag limit

Uji commit ini, jawab `git bisect good` atau `git bisect bad`, dan ulangi.
Kalau sebuah perintah bisa memutuskan, biarkan Git menjalankannya di setiap
langkah. Exit status 0 berarti baik, 1 berarti buruk:

```bash
git bisect run bash check.sh
```

    running 'bash' 'check.sh'
    Bisecting: 0 revisions left to test after this (roughly 1 step)
    [ba614e713472050fb23562485cec11d3d7b0e93a] Check the title length
    running 'bash' 'check.sh'
    fa2d6381c41c226bbfe2ec59e02f02474a277579 is the first bad commit

Akhiri dengan `git bisect reset`, yang membawamu kembali ke branch-mu.

Di Snipbox perintahnya adalah test: `git bisect run go test ./...`. Tujuh
commit butuh tiga kali uji; seribu commit butuh sekitar sepuluh. Bisect
berguna kalau setiap commit bisa di-build, satu alasan lagi untuk commit yang
kecil dan lengkap. Kalau test-nya baru dan belum ada di commit lama, simpan di
file di luar repository dan biarkan script kecil menyalinnya ke dalam.

## Men-stage sebagian dari sebuah file

Kamu mengubah dua hal di satu file dan ingin dua commit. `git add -p`
menampilkan perubahannya per hunk dan menanyakan masing-masing:

```bash
git add -p readme.md
```

    (1/1) Stage this hunk [y,n,q,a,d,s,e,p,P,?]?

| Tombol | Arti |
|---|---|
| `y` / `n` | Stage hunk ini / lewati |
| `s` | Pecah menjadi hunk yang lebih kecil |
| `e` | Edit hunk secara manual |
| `q` | Berhenti di sini |
| `?` | Jelaskan semua tombol |

`s` hanya bisa dipakai kalau ada baris yang tidak berubah di antara
perubahannya. Lalu periksa kedua bagian sebelum commit:

```bash
git diff --staged      # what goes into this commit
git diff               # what stays behind
```

Commit itu sekarang berisi versi file yang tidak pernah ada di foldermu, jadi
tidak pernah di-test. Untuk apa pun selain komentar dan teks, jalankan test
untuknya: `git stash push --keep-index` menyisihkan sisanya, `git stash pop`
mengembalikannya ([Bab 07a](07a-undoing-changes.html)).

Claude tidak bisa menjawab pertanyaan `git add -p` seperti kamu di terminal.
Minta hasilnya saja:

```text
The changes in readme.md are two topics: the title and the license line.
Make two commits. Show me git diff --staged before each one.
```

## Kenapa file ini diabaikan?

Sebuah file tidak muncul di `git status` dan kamu tidak tahu sebabnya:

```bash
git check-ignore -v a.db
```

    .gitignore:1:*.db	a.db

Jawabannya menyebut file, baris, dan polanya. Tanpa output berarti tidak ada
aturan yang cocok. `git status --ignored` menampilkan semua file yang
diabaikan.

Kalau Git terus melacak sebuah file padahal ada aturan yang cocok, file itu
di-commit sebelum aturannya ada. `git rm --cached <file>` berhenti melacaknya
dan membiarkannya di disk.

## Bertanya ke Claude tentang riwayat

Claude membaca riwayat dengan perintah yang sama, dan ia pandai merangkum
banyak commit. Minta hash-nya, supaya kamu bisa memeriksa:

```text
Why is maxBody 2000 in limits.go? Find the commit that set it with
git log -S or git log -L. Give me the hash, the author, the old value,
and whether the commit message mentions the change. Do not edit anything.
```

Jawaban yang baik berisi hash yang bisa kamu buka dengan `git show`.
Penjelasan tanpa hash mungkin hanya tebakan dari kode saat ini.

::: try-this
Jalankan bisect di atas secara manual, tanpa `run`. Sebelum setiap jawaban,
lihat `limits.go` dan tebak apa hasil `check.sh`.
:::

## PR (pekerjaan rumah)

Semua soal memakai repository latihan dari halaman ini.

::: homework
### Soal 1 — Temukan

Jawab masing-masing dengan satu perintah:

1. Commit mana yang memasukkan `maxTags`?
2. File mana saja yang diubah oleh commit-commit Budi?
3. Apa yang diubah commit terakhir di `readme.md`?
4. Siapa yang menulis versi pertama kode yang sekarang ada di `validate.go`?

### Soal 2 — Perbaiki temuan bisect

Commit yang buruk adalah "Add a tag limit". Kembalikan batas body ke 20000,
supaya `check.sh` lulus. Apakah `git revert fa2d638` perbaikan yang baik? Coba
dengan `git revert --no-commit fa2d638`, lihat `git diff HEAD`, lalu batalkan
dengan `git revert --abort`.

### Soal 3 — Dua commit dari satu file

Di `readme.md`, ubah baris judul dan baris lisensi. Commit keduanya sebagai
dua commit dengan `git add -p`. Apakah `s` memecah hunk-nya? Kalau tidak, cari
tahu sebabnya, dan temukan cara lain.

### Tantangan — Tanya dan periksa

Ajukan ke Claude pertanyaan tentang `maxBody` dari halaman ini di repository
latihan. Periksa setiap bagian jawabannya dengan sebuah perintah Git.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](06a-reading-history-solutions.html).
