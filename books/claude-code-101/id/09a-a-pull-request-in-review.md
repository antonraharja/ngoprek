# 09a. Pull request selama review

[Bab 09](09-pull-requests.html) membuka sebuah pull request dan me-merge-nya.
Di antara kedua langkah itu sering ada pekerjaan lain: `main` bergerak maju,
reviewer meminta perubahan, branch mengumpulkan perbaikan kecil. Halaman ini
mengikuti satu pull request melewati bagian tengah itu.

```bash
bash exercises/09/practice/09a-open-pull-request.sh review
cd review/snipbox
git log --oneline --graph --all
```

    * e3c9ee2 Allow longer titles
    | * e7a8624 Describe the name limit
    | * 513879f Limit the name to 32 characters
    |/
    * 7407b2c Start Snipbox

Branch `limit-name` punya dua commit yang sudah di-push. `main` mendapat
commit sendiri setelah branch itu dibuat. Remote-nya adalah folder di disk-mu,
dan hash-nya sama dengan yang di sini.

::: note
Seperti di Bab 09, output `git` di halaman ini berasal dari proses sungguhan
terhadap remote latihan. Perintah `gh` dan halaman GitHub tidak dijalankan
untuk buku ini.
:::

## Ukuran yang bisa di-review

Persiapan terbaik untuk review terjadi sebelum review. Pull request mudah
di-review kalau

- melakukan satu hal, dan judulnya menyebutkan apa,
- reviewer bisa membaca diff-nya dalam sekali duduk,
- perubahan mekanis (ganti nama, format ulang, file hasil generate) ada di
  commit atau pull request sendiri,
- test-nya ada di pull request yang sama dengan kodenya.

Dengan agent, dua yang pertama mudah terlewat: ia bisa mengubah empat puluh
file sebelum makan siang. Periksa ukurannya sebelum membuka pull request:

```bash
git diff --stat main...HEAD
```

Kalau terlalu besar, pecah. Karena bagian kedua membutuhkan bagian pertama,
pull request kedua bisa memakai branch pertama sebagai base-nya:

```bash
gh pr create --base limit-name --title "Show the name limit in the form"
```

Diff-nya lalu hanya menampilkan bagian kedua. Merge yang pertama lebih dulu;
setelah itu periksa bahwa base yang kedua adalah `main`.

```text
This branch is too large for one review. Read git diff main...HEAD and
propose how to split it into two or three pull requests that each build
and pass the tests on their own. List the files for each. Do not change
anything yet.
```

## Draft dan check

Pull request **draft** berarti: pekerjaannya terlihat, tapi jangan di-review
dulu. Test tetap berjalan untuknya.

```bash
gh pr create --draft --fill
gh pr checks            # state of the automated checks
gh pr ready             # out of draft
```

Review pull request-mu sendiri sebelum meminta orang lain. Di tab "Files
changed" kamu melihat diff tanpa kode di sekitarnya dan tanpa ingatan tentang
session-nya, dan kesalahan yang terlewat di editor jadi terlihat.

## Main sudah bergerak maju

Pull request itu di-test terhadap `main` pada hari kamu membuat branch. GitHub
menampilkan conflict kalau ada, tapi dua perubahan juga bisa cocok sebagai
teks dan tetap saling merusak. Jadi bawa `main` yang baru ke branch dan jalankan
test lagi.

### Dengan merge

```bash
git fetch
git merge origin/main
git push
```

    *   b6f011b Merge branch 'main' into limit-name
    |\
    | * e3c9ee2 Allow longer titles
    * | e7a8624 Describe the name limit
    * | 513879f Limit the name to 32 characters
    |/
    * 7407b2c Start Snipbox

Commit yang sudah ada mempertahankan hash-nya, dan push biasa sudah cukup.
Tombol "Update branch" di GitHub secara default melakukan ini.

### Dengan rebase

```bash
git fetch
git rebase origin/main
git push --force-with-lease
```

    * 3f074c6 Describe the name limit
    * 18c6b7d Limit the name to 32 characters
    * e3c9ee2 Allow longer titles
    * 7407b2c Start Snipbox

Riwayatnya menjadi garis lurus, tapi kedua commit punya hash baru. Yang lama
ada di remote, jadi push biasa ditolak dan kamu butuh `--force-with-lease`
([Bab 08a](08a-working-with-remotes.html)).

Untuk membuktikan bahwa rebase tidak mengubah isi commit-mu, bandingkan
rangkaian yang lama dan yang baru:

```bash
git range-diff main origin/limit-name@{1} limit-name
```

    1:  513879f = 1:  18c6b7d Limit the name to 32 characters
    2:  e7a8624 = 2:  3f074c6 Describe the name limit

`=` berarti perubahannya sama; `!` menandai commit yang berbeda.
`origin/limit-name@{1}` adalah posisi branch remote sebelum push.

| | Merge `main` ke branch | Rebase di atas `main` |
|---|---|---|
| Commit yang mungkin dimiliki orang lain | Tidak berubah | Ditulis ulang |
| Komentar review di baris | Tetap menempel | Bisa ditandai outdated |
| Riwayat branch | Berisi merge commit | Lurus |
| Push | Biasa | `--force-with-lease` |

Aturan sederhana: rebase selama branch itu hanya milikmu; merge setelah review
dimulai atau ada orang lain yang push ke sana. Kalau project-nya memakai
squash saat merge, riwayat branch toh hilang, dan merge tidak merugikan apa
pun.

## Menjawab review

Seorang reviewer menulis: "`nameOK` memakai `< 32`, deskripsinya bilang paling
banyak 32." Reviewer itu benar. Ada dua cara mengirim perbaikannya.

**Commit baru di atasnya.** Commit dan push. Reviewer bisa melihat commit baru
itu saja. Ini cara yang biasa, dan yang terbaik kalau pull request-nya
di-squash di akhir.

**Ke dalam commit asalnya.** Kalau project menyimpan setiap commit, commit
"fix review comment" hanya jadi gangguan. Tandai perbaikannya sebagai bagian
dari commit sebelumnya:

```bash
git commit -a --fixup=HEAD~1
git log --oneline -4
```

    c28ffb4 fixup! Limit the name to 32 characters
    3f074c6 Describe the name limit
    18c6b7d Limit the name to 32 characters
    e3c9ee2 Allow longer titles

Push ini, supaya reviewer melihatnya sebagai commit terpisah. Setelah
disetujui, biarkan Git melipatnya ke dalam:

```bash
git rebase -i --autosquash main
git log --oneline -4
```

    292743e Describe the name limit
    eeb9260 Limit the name to 32 characters
    e3c9ee2 Allow longer titles
    7407b2c Start Snipbox

Rebase membuka editor dengan rencana yang urutannya sudah benar; simpan dan
tutup. Lalu push dengan `--force-with-lease`.

Jawab setiap komentar, termasuk yang tidak kamu ikuti: "Selesai di c28ffb4",
atau alasan kenapa tidak. Biarkan orang yang menulis komentar memutuskan kapan
komentar itu selesai.

### Dengan Claude

Baca komentarnya sendiri dulu. `gh pr view --comments` mencetak percakapannya.
Lalu:

```text
Read the review comments on pull request 14 with gh. For each one, say
whether you agree, and what you would change. Do not edit yet.
```

Reviewer bisa salah, dan Claude juga. Meminta pendapat sebelum mengedit
mencegah dua kegagalan yang paling umum: mengubah kode untuk setiap komentar
tanpa berpikir, dan memperbaiki baris yang disebut tapi tidak kesalahan yang
sama dua fungsi di bawahnya. Setelah kamu memutuskan:

```text
Fix comments 1 and 3. For 1, check the other functions in name.go for the
same mistake. Run go test ./.... One commit per comment, message says
what was wrong. Do not push and do not reply on GitHub.
```

Tulis balasannya sendiri, atau baca sebelum dikirim. Balasan itu keluar atas
namamu.

`claude --from-pr 14` melanjutkan session yang membuat pull request itu, kalau
kamu masih memilikinya.

## Me-review milik orang lain

```bash
gh pr checkout 14
git log --oneline main..HEAD
git diff main...HEAD
go test ./...
```

Urutan yang bisa dipakai:

1. Deskripsinya: apa yang seharusnya dilakukan, dan apakah aku setuju itu
   perlu?
2. Test-nya: apa yang diperiksa, dan apa yang kurang?
3. Kodenya, mulai dari file yang paling penting, bukan yang pertama menurut
   abjad.
4. Apa yang *tidak* ada di diff: tempat kedua yang butuh perubahan yang sama,
   readme, migrasi.

Di komentar, sebutkan apakah sesuatu harus diubah atau hanya saran.
Pertanyaan ("apa yang terjadi kalau namanya kosong?") sering lebih baik
daripada pernyataan.

Kalau review itu datang saat pekerjaanmu sendiri belum selesai, pakai worktree
([Bab 07b](07b-worktrees.html)). `/code-review 14` memberimu pendapat kedua
([Bab 20](20-reviewing-code.html)). Itu tidak menggantikan yang pertama.

## Setelah merge

Dengan squash merge, `main` mendapat satu commit baru. Ini hal yang sama,
dilakukan secara manual:

```bash
git switch main
git merge --squash limit-name
git commit -m "Limit the name to 32 characters (#14)"
git log --oneline
```

    6c122d6 Limit the name to 32 characters (#14)
    e3c9ee2 Allow longer titles
    7407b2c Start Snipbox

Kedua commit dari branch tidak ada di `main`; isinya ada, dengan hash baru.
Ada dua akibat:

- Git tidak tahu bahwa branch itu sudah di-merge. `git branch -d` bisa
  menolak, dan `git branch --no-merged` masih menampilkannya.
- Jangan melanjutkan di branch lama. Pull request berikutnya dari sana akan
  berisi commit-commit lama lagi. Mulai branch baru dari `main` yang sudah
  diperbarui.

### Menariknya kembali

Kalau perubahan yang sudah di-merge merusak sesuatu, batalkan dengan commit
baru di `main`. Halaman pull request punya tombol "Revert" yang membuka pull
request baru. Secara manual, untuk squash merge:

```bash
git revert --no-edit 6c122d6
```

    [main 8c1b77e] Revert "Limit the name to 32 characters (#14)"

Untuk merge commit, tambahkan `-m 1` ([Bab 07a](07a-undoing-changes.html)).
Revert dulu dan cari penyebabnya kemudian: `main` berfungsi lagi dalam
semenit, dan perbaikannya bisa memakai waktu yang dibutuhkan.

::: try-this
Di repository latihan, perbarui branch sekali dengan merge, lihat graph-nya,
kembali dengan `git reset --hard origin/limit-name`, lalu lakukan lagi dengan
rebase. Jalankan `git status` setelah masing-masing: mana yang bisa di-push
secara biasa?
:::

## PR (pekerjaan rumah)

Prompt untuk halaman ini ada di `exercises/09/practice/09a-prompts.txt`.

::: homework
### Soal 1 — Komentar review

Buat repository latihan dengan nama baru. Perbaiki kesalahan `< 32` sebagai
fixup dari commit yang tepat, lipat ke dalam dengan rebase di atas `main`, dan
push. Tunjukkan bahwa branch-nya tetap punya dua commit dan batasnya benar.

### Soal 2 — Merge atau rebase?

Dengan cara apa kamu membawa `main` ke branch, dan mengapa?

1. Branch-mu sendiri, belum ada pull request.
2. Pull request dengan sebelas komentar review. Project-nya memakai merge
   commit.
3. Kamu dan rekan kerja sama-sama push ke branch itu.
4. Project-nya men-squash setiap pull request.

### Soal 3 — Pecah

`exercises/09/homework/09a-03-diffstat.txt` menunjukkan ukuran branch yang
dihasilkan Claude dalam satu session. Bagi menjadi beberapa pull request: file
mana, urutan apa, dengan base apa?

### Tantangan — Review si reviewer

Di branch-mu sendiri, jalankan `/code-review` dan perlakukan hasilnya seperti
komentar review dari rekan kerja: untuk setiap temuan, tulis setuju atau tidak
setuju beserta alasannya sebelum mengubah apa pun. Hitung berapa yang berujung
pada perubahan.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](09a-a-pull-request-in-review-solutions.html).
