# Claude Code 101

Buku ini mengajarkan pengembangan software dengan Claude Code, sebuah AI
coding agent yang membaca proyek, mengubah file, dan menjalankan perintah di
terminal. Buku ini ditulis untuk developer yang sudah menguasai sebuah bahasa
pemrograman tapi belum pernah bekerja dengan agent.

Buku ini mengikuti satu aplikasi dari folder kosong sampai release: Snipbox,
aplikasi web Go kecil dengan database SQLite untuk menyimpan dan berbagi
potongan teks. Kamu menulis spec, membangun aplikasinya dengan prompt,
me-review dan memperbaiki apa yang ditulis Claude, men-scan-nya untuk mencari
masalah stabilitas dan keamanan, meminta Claude memperbaikinya, lalu
me-release-nya lewat Git dan GitHub.

"Vibe coding" biasanya berarti menerima apa pun yang dihasilkan model selama
aplikasinya tampak berjalan. Buku ini memakai tool yang sama dengan aturan
yang berbeda: kamu tetap bertanggung jawab atas setiap baris. Setiap
perubahan direncanakan, dibaca sebagai diff, di-test, dan di-commit, sehingga
langkah yang salah bisa dibatalkan dan sebuah masalah bisa ditelusuri ke
perubahan yang menyebabkannya.

## Susunan buku

Buku ini terdiri dari tujuh bagian. Setiap bagian diakhiri sebuah proyek yang
hanya memakai apa yang sudah dibahas sampai titik itu.

- **Bagian 1.** Persiapan: apa itu agent, apa yang kamu butuhkan,
  meng-install Claude Code, dan cara kerja session. Proyeknya menjelajahi
  repository yang sudah ada dan memperbaiki sebuah bug di dalamnya.
- **Bagian 2.** Git dan GitHub: commit, diff, branch, membatalkan perubahan,
  repository remote, dan pull request. Proyeknya membuat repository Snipbox.
- **Bagian 3.** Berbicara dengan Claude: menulis prompt, plan mode, spec,
  `CLAUDE.md`, context window, permission, dan setting. Proyeknya menulis
  spec dan aturan proyek Snipbox.
- **Bagian 4.** Membangun aplikasi: scaffolding, fitur pertama, menjalankan
  dan debugging, test, dan bekerja dalam langkah kecil yang di-commit.
  Proyeknya adalah Snipbox v1.
- **Bagian 5.** Memperbaikinya: me-review kode Claude, refactoring,
  menambahkan akun pengguna, tampilan, dan performa. Proyeknya adalah
  Snipbox v2.
- **Bagian 6.** Stabilitas dan keamanan: scan stabilitas, security review,
  rahasia dan dependency, memperbaiki temuan dengan regression test, dan
  mencatat kejadian keamanan di log. Proyeknya mengaudit versi Snipbox yang
  sengaja diberi masalah, lalu memperbaikinya.
- **Bagian 7.** Rilis: build dan deploy, versi dan release, Claude di
  GitHub, dan memperluas Claude Code dengan skill, subagent, hook, dan
  server MCP. Proyek akhirnya me-release Snipbox 1.0.0.

## Susunan setiap bab

- Penjelasan satu topik, beserta prompt dan perintah yang dipakai.
- Kotak **Coba ini**: tugas singkat untuk langsung dikerjakan.
- Bagian **PR** di akhir bab. Sebagian besar bab punya halaman solusi
  terpisah yang menjelaskan cara berpikirnya, lalu menunjukkan jawaban.

Prompt, file contoh, dan setiap versi Snipbox ada di folder `exercises/` dan
`projects/` buku ini, dan dalam satu file zip yang ditautkan dari halaman
buku. Snipbox 1.0.0, versi di akhir buku, juga
dipublikasikan di <https://github.com/antonraharja/snipbox>.

## Yang kamu butuhkan

- Komputer dengan macOS, Linux, atau Windows, dan sebuah terminal.
- Akun Claude dengan paket yang mencakup Claude Code, atau akun Claude
  Console. [Bab 02](02-what-you-need.html) mendaftar pilihannya.
- Git, Go 1.26 atau lebih baru, dan editor teks.
- Akun GitHub mulai Bagian 2.

Balasan Claude di buku ini adalah contoh yang dipersingkat: kata-katanya
berbeda di setiap eksekusi. Perintah dan setting diperiksa dengan Claude Code
2.1.348 pada Desember 2026; Claude Code sering berubah, jadi periksa `/help`
dan dokumentasi resminya kalau ada yang tidak sama di layar.

Bab pertama menjelaskan apa itu Claude Code dan bedanya dengan chat
assistant.
