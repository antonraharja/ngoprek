# 05. Kenapa version control

Bagian 1 berakhir dengan Claude membaca dan mengubah file di sebuah folder.
Itulah inti sebuah agent, dan itu juga risikonya. Dalam satu giliran, Claude
bisa mengedit sepuluh file, menjalankan formatter di seluruh project, dan
menghapus file yang menurutnya tidak terpakai. Sebagian perubahan itu memang
yang kamu minta. Sebagian lagi tidak. Tanpa catatan tentang isi folder
sebelumnya, kamu tidak bisa membedakan yang mana.

Version control adalah catatan itu. Bagian buku ini mengajarkan Git, sistem
version control yang dipakai hampir semua project, dan GitHub, layanan tempat
sebagian besar repository Git dibagikan. Kalau kamu sudah pernah memakai Git,
tetap baca bab ini: bab ini menjelaskan bagaimana kebiasaan berubah ketika
yang melakukan sebagian besar edit adalah sebuah agent.

## Apa yang dicatat Git

Git menyimpan riwayat sebuah folder, yang disebut **repository**. Kamu yang
menentukan kapan menyimpan snapshot file-file itu. Setiap snapshot adalah
sebuah **commit**, dan commit mencatat:

- isi lengkap setiap file yang dilacak pada saat itu,
- siapa yang membuatnya dan kapan,
- pesan yang menjelaskan apa yang berubah dan mengapa,
- commit sebelumnya.

Commit membentuk rantai. Dari commit mana pun kamu bisa melihat file persis
seperti saat itu, membandingkan dua commit baris demi baris, atau
mengembalikan folder ke keadaan sebelumnya. Tidak ada yang hilang dari rantai
itu ketika kamu membuat commit baru.

Bab 6 menunjukkan perintah-perintahnya. Bab ini membahas mengapa perintah itu
lebih penting saat kamu bekerja dengan Claude.

## Agent mengubah banyak file sekaligus

Saat kamu mengedit kode sendiri, kamu tahu apa yang kamu sentuh. Kamu
mengetik setiap baris. Saat Claude mengedit kode, kamu membaca ringkasan
tentang apa yang dilakukannya, dan ringkasan itu ditulis oleh model yang sama
yang membuat perubahan. Biasanya ringkasan itu akurat. Tapi itu bukan
pengganti untuk melihat sendiri.

Git memberi cara untuk melihat yang tidak bergantung pada ringkasan:

```bash
git status      # which files changed
git diff        # every changed line, in the files Git already tracks
```

`git status` menampilkan daftar file yang diubah, ditambah, atau dihapus
sejak commit terakhir. `git diff` menampilkan baris-barisnya. Bersama-sama
keduanya menjawab satu-satunya pertanyaan yang penting setelah sebuah
giliran: apa yang berubah, dan apakah itu yang aku mau?

Ini kebiasaan inti di seluruh buku:

1. Commit, supaya folder kerja bersih.
2. Minta satu perubahan ke Claude.
3. Baca `git status` dan `git diff`.
4. Simpan perubahannya (commit) atau buang.

File `exercises/05/prompts.txt` berisi perintah-perintah itu dan beberapa
prompt yang menjaga Git tetap ada di siklus ini.

Langkah 1 yang membuat langkah 4 mungkin. Kalau folder sudah berisi satu jam
pekerjaanmu sendiri yang belum di-commit, perubahan Claude akan tercampur di
dalamnya, dan "buang" berarti membuang pekerjaanmu juga.

::: note
Claude Code punya perintah `/diff` sendiri, yang menampilkan perubahan di
folder kerja, termasuk edit yang dibuat Claude di session ini. Itu tampilan
yang praktis di dalam session. `git diff` bekerja dengan cara yang sama di
setiap terminal, editor, dan alat review, dan itulah yang dipakai di sisa
buku ini.
:::

## Commit sebelum perubahan besar

Ada prompt yang kecil: mengganti nama fungsi, memperbaiki typo di sebuah
template. Ada yang besar: "tambahkan akun", "pindahkan handler ke package
sendiri", "upgrade semua dependency". Sebelum prompt besar, commit dulu.
Dengan begitu perubahan besar punya titik awal yang bersih, dan kalau
hasilnya salah kamu bisa kembali ke titik itu dengan satu perintah.

Aturan yang berguna: kalau kamu akan kesal kehilangan isi folder sekarang,
commit sebelum menekan Enter.

Commit tidak harus sempurna. Di branch milikmu sendiri (Bab 7) kamu bisa
membuat commit "work in progress" lalu merapikan riwayatnya sebelum orang
lain melihatnya. Commit jelek yang bisa ditulis ulang lebih baik daripada
tidak ada commit sama sekali.

## Checkpoint dan commit

Claude Code menyimpan riwayat undo-nya sendiri di dalam sebuah session. Tekan
`Esc` dua kali di prompt kosong, atau ketik `/rewind` (alias `/checkpoint`
dan `/undo`), dan kamu bisa mengembalikan kode, percakapan, atau keduanya ke
pesan sebelumnya. Bab 4 sudah menunjukkan ini.

Checkpoint dan commit kelihatannya mirip. Tujuannya berbeda.

| | Checkpoint (`/rewind`) | Commit Git |
|---|---|---|
| Siapa yang membuat | Claude Code, otomatis, setiap kamu mengirim prompt | Kamu, atau Claude kalau kamu minta |
| Disimpan di mana | Data session Claude Code di komputermu | Repository, dan setiap salinannya |
| Untuk apa | Membatalkan beberapa giliran terakhir di session ini | Riwayat permanen project |
| Dibagikan ke orang lain | Tidak | Ya, setelah push |
| Punya pesan | Tidak, mengikuti prompt-mu | Ya |
| Bisa dipakai di luar Claude Code | Tidak | Ya: setiap editor, sistem CI, dan code host membacanya |

Pakai checkpoint untuk koreksi cepat selama bekerja: dua prompt yang lalu
Claude mengambil arah yang salah, jadi kamu rewind dan mencoba prompt yang
lebih baik. Pakai commit untuk semua yang ingin kamu simpan.

::: warn
Rewind dibangun di sekitar edit yang dibuat Claude dengan alat edit file-nya.
Perubahan yang dibuat oleh perintah shell, misalnya file yang dihapus dengan
`rm`, file database yang diubah oleh migrasi, atau package yang di-install
dengan `go get`, jangan diharapkan bisa dibatalkan oleh `/rewind`. Commit
yang dibuat sebelum prompt mencakup file di repository, apa pun yang
mengubahnya.
:::

## Setiap perubahan bisa di-review

Commit juga merupakan satuan review. Kalau setiap commit berisi satu
perubahan dengan pesan yang menjelaskan apa dan mengapa, maka:

- kamu bisa membaca riwayatnya dan memahami bagaimana kode sampai di sini,
- reviewer, manusia atau Claude, bisa melihat satu commit setiap kali,
- perubahan yang buruk bisa dibatalkan sendirian, tanpa kehilangan perubahan
  baik di sekitarnya (Bab 07a, `git revert`),
- `git log -S` dan `git blame` bisa menemukan commit mana yang memasukkan
  sebuah baris, langkah pertama dari kebanyakan perburuan bug.

Itulah sebabnya bagian-bagian berikutnya meminta commit kecil. Di Bagian 4
kamu membangun Snipbox satu fitur setiap kali, masing-masing di commit
sendiri. Di Bagian 6 setiap perbaikan keamanan adalah commit sendiri dengan
test sendiri. Tanpa Git itu akan sulit dilacak, dengan Git mudah.

## Branch memisahkan eksperimen

Sebuah **branch** adalah deretan commit yang terpisah. Kamu bisa mencoba
sesuatu di sebuah branch, dan `main` tetap seperti semula. Kalau
eksperimennya berhasil, kamu merge. Kalau tidak, kamu hapus branch-nya.
Bab 7 membahas ini.

Dengan agent, branch membuat mencoba sesuatu jadi murah. "Coba ganti SQL
yang ditulis tangan dengan query builder" adalah perubahan besar yang
nilainya belum pasti. Di sebuah branch, mencobanya tidak memakan biaya, dan
meninggalkannya juga tidak.

## GitHub: salinan bersama

Git bekerja sepenuhnya di komputermu. GitHub (Bab 8) menyimpan salinan
repository di sebuah server. Itu memberimu:

- backup yang tidak ada di laptopmu,
- tempat orang lain bisa membaca, clone, dan berkontribusi,
- **pull request** (Bab 9): halaman tempat sekumpulan commit didiskusikan dan
  di-review sebelum di-merge ke `main`,
- otomatisasi: test yang berjalan di setiap push, dan, di Bab 32, Claude
  sendiri yang berjalan di GitHub Actions untuk me-review atau menjawab di
  pull request.

Beberapa fitur Claude Code mengharapkan repository Git dengan remote.
Perintah `/security-review` di Bab 26, misalnya, me-review perbedaan antara
branch-mu dan default branch di remote `origin`. Claude Code juga bisa
membuat commit, membuat branch, dan membuka pull request untukmu; Bab 6 dan
Bab 9 menunjukkan caranya, dan apa yang perlu diperiksa sebelum kamu menerima
apa yang ditulisnya.

## Apa yang salah tanpa Git

Beberapa situasi yang oleh Git diubah dari sore yang hilang menjadi satu
perintah:

- **"Satu jam yang lalu masih jalan."** Tanpa Git kamu mencoba mengingat apa
  yang berubah. Dengan Git, `git diff` menunjukkan persis apa yang berubah
  sejak commit terakhir, dan `git log` menunjukkan commit-commit sejak itu.
- **"Claude menghapus file yang aku perlukan."** `git restore <file>`
  mengembalikannya, kalau file itu sudah di-commit.
- **"Refactor-nya merusak sesuatu, tapi di tengahnya aku juga memperbaiki
  sebuah bug."** Dengan commit kecil, `git revert` membatalkan commit
  refactor dan menyimpan perbaikannya.
- **"Perubahan mana yang membuat test gagal?"** `git bisect`
  (Bab 06a) bisa mencari di riwayat commit pertama yang gagal.
- **"Aku perlu menunjukkan ke seseorang apa yang aku ubah."** Push sebuah
  branch dan buka pull request.

::: try-this
Ingat terakhir kali kamu kehilangan pekerjaan, atau merusak sesuatu dan tidak
tahu bagaimana. Tulis perintah mana dari daftar di atas yang akan membantu.
Kamu akan bertemu semuanya di Bab 6 sampai 9
dan halaman lanjutannya.
:::

## Yang kamu perlukan untuk bagian ini

- Git 2.31 atau lebih baru. Periksa dengan `git --version`. Di Windows,
  install Git for Windows; paket itu juga menyediakan Git Bash, yang dipakai
  Claude Code untuk alat Bash-nya di Windows native (Bab 2). Di macOS, Git
  ikut dengan Xcode command line tools, atau dari Homebrew. Di Linux dan WSL,
  pakai package dari distribusinya (`sudo apt install git` di Ubuntu).
- Untuk Bab 8 dan 9, akun GitHub dan, kalau mau, GitHub CLI `gh`.

Contoh-contoh di bagian ini kamu ketik sendiri. Setiap bab juga menunjukkan
prompt yang akan kamu berikan ke Claude untuk pekerjaan yang sama, karena
kedua keterampilan itu diperlukan: kamu harus bisa membaca dan menjalankan
setiap perintah Git yang dijalankan Claude untukmu, dan tahu kapan hasilnya
salah.

## PR (pekerjaan rumah)

PR ini tidak punya satu jawaban yang benar, jadi tidak ada halaman solusi.

::: homework
### Soal 1 — Git milikmu

Jalankan `git --version` dan catat versinya. Kalau lebih lama dari 2.31, atau
Git belum ada, install atau update sekarang.

### Soal 2 — Commit atau tidak

Untuk setiap prompt, putuskan apakah kamu akan commit sebelum mengirimnya, dan
tulis satu kalimat alasannya:

1. "Fix the typo in the page title."
2. "Move all database code into a package called `store`."
3. "Update every dependency to its latest version."
4. "Explain what `handlers.go` does." (Claude hanya membaca.)

### Soal 3 — Checkpoint atau commit

Dua prompt yang lalu kamu meminta sebuah perubahan ke Claude, dan kamu tidak
suka arahnya. Belum ada yang di-commit sejak itu. Tulis alat mana yang akan
kamu pakai untuk kembali, checkpoint atau commit, dan apa yang akan kamu
lakukan berbeda lain kali.
:::

Lanjut ke [Bab 6](06-git-basics.html).
