# 01. Apa itu Claude Code

Claude Code adalah program yang menjalankan Claude, model bahasa buatan
Anthropic, sebagai coding agent di komputermu sendiri. Kamu menjelaskan
sebuah tugas dengan bahasa biasa. Claude membaca file-mu, menjalankan
perintah di terminal, mengubah kode, menjalankan test, lalu melapor
kembali. Kamu menyetujui, mengoreksi, atau membatalkan apa yang
dikerjakannya.

Bab ini menjelaskan apa artinya itu dalam praktik, apa bedanya dengan
meminta kode ke chatbot, dan cara kerja seperti apa yang diajarkan buku
ini. Belum ada yang perlu di-install; itu bagian Bab 3.

## Chat assistant dan agent

Sebagian besar developer pernah menempelkan kode ke jendela chat dan
meminta bantuan. Itu **chat assistant**: ia hanya melihat apa yang kamu
tempel. Ia menjawab dengan teks. Kamu menyalin jawabannya ke editor,
menjalankannya, dan kalau gagal, menempelkan pesan error-nya kembali ke
chat. Kamulah yang memindahkan informasi antara model dan proyekmu.

Sebuah **agent** menghilangkan pekerjaan menyalin itu. Claude Code diberi
**tool**: ia bisa menampilkan daftar file dan membacanya, mencari di
kode, mengubah file, dan menjalankan perintah shell seperti `go test`
atau `git diff`. Saat kamu memintanya memperbaiki test yang gagal, ia
tidak menebak dari potongan yang ditempel. Ia menjalankan test-nya,
membaca output-nya, membuka file yang disebut di output, mengubahnya,
dan menjalankan test-nya lagi.

| | Chat assistant | Claude Code |
|---|---|---|
| Melihat | Apa yang kamu tempel | File di folder tempat kamu menjalankannya, dan apa yang dicetak perintah-perintahnya |
| Mengubah file | Tidak, kamu yang menyalin jawabannya | Ya, setelah kamu beri izin |
| Menjalankan perintah | Tidak | Ya, setelah kamu beri izin |
| Memeriksa hasil kerjanya | Hanya kalau kamu menempelkan hasilnya | Menjalankan build atau test sendiri |
| Tempat berjalan | Tab browser | Terminal, editor, aplikasi desktop, web |

Modelnya sejenis di kedua kasus. Bedanya ada pada apa yang boleh ia
lihat dan kerjakan.

## Loop-nya

Setiap tugas di Claude Code mengikuti loop yang sama:

1. **Baca.** Claude mengumpulkan context: menampilkan isi folder,
   membuka file, mencari nama, membaca `CLAUDE.md` (Bab 12).
2. **Rencanakan.** Ia memutuskan apa yang akan diubah. Untuk tugas kecil
   ini cukup satu kalimat; untuk tugas besar kamu bisa meminta rencana
   tertulis lebih dulu (Bab 11).
3. **Bertindak.** Ia memakai tool: mengubah file, menjalankan perintah.
   Setiap tindakan yang mengubah sesuatu meminta izinmu, kecuali sudah
   kamu izinkan sebelumnya (Bab 14).
4. **Periksa.** Ia menjalankan build, test, atau programnya, lalu membaca
   hasilnya. Kalau ada yang gagal, ia kembali ke langkah 1 dengan
   informasi baru.

Loop berakhir saat Claude menganggap tugasnya selesai, atau saat kamu
menghentikannya. Kamu melihat setiap langkah saat terjadi: file mana yang
dibaca, perintah apa yang dijalankan, apa yang dicetak perintah itu,
baris mana yang diubah.

```flowchart
N ask oval 0 0 Kamu menjelaskan|tugasnya
N read action 1 0 Baca file|dan output
N plan action 2 0 Putuskan apa|yang diubah
N act action 3 0 Ubah file,|jalankan perintah
N check decision 4 0 Build dan|test lolos?
N done oval 5 0 Lapor ke kamu
E ask read
E read plan
E plan act
E act check
E check done label=ya
E check read label=tidak route=back
```

Langkah **periksa** inilah yang membuat agent berguna untuk pekerjaan
nyata. Model yang menulis kode tanpa menjalankannya sering salah dalam
hal kecil: import yang salah, fungsi yang tidak ada di versi library
ini, kesalahan off-by-one. Agent yang menjalankan `go build` menyadari
dua yang pertama dengan sendirinya. Apakah ia menyadari yang ketiga
bergantung pada ada tidaknya test untuk itu. Itu salah satu alasan buku
ini memberi satu bab penuh untuk test (Bab 18).

::: try-this
Ingat bug terakhir yang kamu perbaiki di tempat kerja. Tulis langkah yang
kamu ambil sebagai empat langkah loop: apa yang kamu baca, apa yang kamu
putuskan, apa yang kamu ubah, bagaimana kamu memeriksanya. Langkah mana
yang butuh izin kalau dikerjakan agent?
:::

## Vibe coding

Pada awal 2025 istilah **vibe coding** menjadi populer untuk cara kerja
di mana kamu menjelaskan apa yang kamu mau, menerima apa pun yang ditulis
model, menjalankannya, lalu menjelaskan hal berikutnya, tanpa membaca
kodenya. Kalau ada yang rusak, kamu tempel error-nya dan menerima
percobaan berikutnya. Kodenya hanya hasil sampingan; yang penting hanya
hasil di layar.

Untuk script sekali pakai atau prototipe yang akan kamu hapus minggu
depan, itu bisa saja. Untuk apa pun yang dipakai orang lain, cara ini
gagal dengan pola yang bisa ditebak:

- **Tidak ada yang paham kodenya.** Saat rusak di production, orang yang
  sedang jaga belum pernah membacanya.
- **Masalah keamanan tidak terlihat di layar.** Form login yang menerima
  password apa saja tampak sama dengan yang memeriksanya. SQL yang
  disusun dengan menyambung string berjalan sempurna sampai seseorang
  mengetik tanda kutip.
- **Kesalahan kecil menumpuk.** Setiap perubahan yang diterima "hampir
  benar". Setelah lima puluh perubahan, programnya menjadi kumpulan kasus
  khusus yang tidak pernah dipilih siapa pun.
- **Tidak ada jalan kembali.** Tanpa version control, perubahan yang buruk
  tidak bisa dibatalkan dengan bersih.

Buku ini memakai Claude Code untuk sebagian besar pengetikan, tapi tidak
untuk tanggung jawabnya. Aturan yang diikuti:

1. **Setiap baris adalah milikmu.** Kalau Claude yang menulis dan kamu
   yang me-merge, itu kodemu. Kamu membaca diff-nya sebelum di-commit
   (Bab 20).
2. **Git mencatat setiap langkah.** Setiap keadaan yang berjalan adalah
   satu commit, jadi perubahan yang buruk bisa dibatalkan dengan satu
   perintah (Bagian 2).
3. **Test menentukan "selesai".** "Jalan di layarku" belum selesai. "Test
   lolos, dan ada test untuk kasus ini" baru selesai (Bab 18).
4. **Rencana sebelum perubahan besar.** Untuk apa pun yang menyentuh
   beberapa file, kamu membaca dan menyetujui rencananya dulu (Bab 11).
5. **Scan sebelum release.** Kamu meminta Claude mencari masalah
   stabilitas dan keamanan, lalu memeriksa sendiri temuannya (Bagian 6).

Sebagian orang menyebut cara kerja ini agentic engineering, atau
sekadar memprogram dengan agent. Namanya tidak penting. Yang penting,
kecepatan agent tidak menggantikan penilaian developer.

::: note
Tidak satu pun aturan ini khusus untuk AI. Ini aturan bekerja dalam tim.
Agent adalah anggota tim yang cepat dan tidak kenal lelah, yang belum
pernah melihat proyekmu setiap kali session dimulai, dan yang kadang
salah dengan penuh keyakinan. Pull request orang seperti itu pun pasti
kamu review.
:::

## Kekuatan Claude Code

Dari tugas-tugas di buku ini, Claude Code menangani ini dengan baik:

- **Membaca codebase yang belum dikenal** dan menjelaskan bagaimana
  bagian-bagiannya terhubung. Ini sering jadi cara tercepat untuk mulai
  di proyek yang bukan kamu tulis (mini-proyek Bagian 1).
- **Boilerplate**: struktur proyek, HTTP handler, skema SQL, tabel test,
  file konfigurasi.
- **Mengikuti pola yang sudah ada.** "Tambahkan handler delete seperti
  handler create" berjalan baik, karena kode yang ada menunjukkan
  konvensinya.
- **Perubahan mekanis di banyak file**: mengganti nama, memindahkan kode
  ke package lain, memperbarui pemanggilnya.
- **Menulis test**, terutama kalau kamu menjelaskan kasus-kasusnya.
- **Mendiagnosis kegagalan** dari stack trace, log, atau test yang gagal,
  karena ia bisa menjalankan kodenya dan menambahkan output sementara.
- **Review**: menemukan bug dan masalah keamanan dalam sebuah diff, kalau
  kamu memintanya (Bagian 6).

## Kelemahannya

- **Mengetahui apa yang kamu mau.** Kalau permintaannya samar, Claude
  mengisi celahnya dengan tebakan, dan tebakan itu tampak masuk akal.
  Bab 10 membahas cara menulis permintaan yang menyisakan lebih sedikit
  celah.
- **Mengetahui aturan tak tertulis proyekmu.** Ia memulai setiap session
  tanpa ingatan dari session sebelumnya, kecuali yang ditulis di file
  seperti `CLAUDE.md` (Bab 12).
- **Session yang sangat panjang.** Ia bekerja dalam **context window**
  yang terbatas. Saat session memanjang, detail awal diringkas atau
  hilang (Bab 13).
- **Hal yang tidak bisa ia periksa.** Kalau tidak ada test dan tidak ada
  cara menjalankan kodenya, ia tidak bisa tahu apakah perubahannya
  berhasil. Ia mungkin tetap bilang berhasil.
- **API yang baru atau jarang dipakai.** Ia mungkin memakai fungsi dari
  versi library yang lebih lama. Compiler menangkap sebagian; sisanya
  kamu tangkap saat review.
- **Berkata "saya tidak tahu".** Ia lebih cenderung menghasilkan jawaban
  daripada berhenti dan bertanya. Kamu bisa memintanya bertanya dulu
  (Bab 11).

Tidak satu pun dari ini alasan untuk tidak memakainya. Ini alasan untuk
menjaga loop tetap pendek, test tetap sungguhan, dan commit tetap kecil.

## Tempat Claude Code berjalan

Agent yang sama tersedia di beberapa tempat. Buku ini memakai terminal,
karena semua tempat lain dibangun di atas gagasan yang sama.

| Tempat | Apa itu |
|---|---|
| Terminal (CLI) | Perintah `claude` di terminal mana pun. Semua fitur. Buku ini memakainya |
| Extension VS Code | Claude Code di dalam VS Code (dan Cursor), dengan diff ditampilkan di editor |
| Plugin JetBrains | Claude Code di IntelliJ IDEA, GoLand, PyCharm, dan lainnya; butuh CLI ter-install |
| Aplikasi desktop | Jendela dengan review diff visual dan beberapa session berdampingan |
| Web | Claude Code di claude.ai/code, berjalan di mesin cloud, tanpa setup lokal |
| Mobile | Aplikasi Claude di iOS dan Android; bisa melanjutkan session yang dimulai di komputer |

Semua yang kamu pelajari di terminal (prompt, plan mode, `CLAUDE.md`,
permission, membaca diff) berlaku juga di tempat lain.

## Aplikasi di buku ini

Mulai Bagian 4, kamu membangun **Snipbox**, aplikasi web kecil untuk
menyimpan dan berbagi potongan teks (snippet), dengan Go dan database
SQLite. Awalnya hanya daftar snippet, lalu bertambah akun, snippet
privat, pencarian, dan halaman. Kemudian, di Bagian 6, kamu men-scan
versi yang dikembangkan terburu-buru untuk mencari masalah stabilitas
dan keamanan, lalu meminta Claude memperbaiki temuannya. Di Bagian 7
kamu mem-build dan me-release-nya.

Kamu tidak perlu menguasai Go; buku ini menjelaskan apa yang dilakukan
kodenya. Tapi kamu perlu membacanya. Justru itu intinya.

## PR (pekerjaan rumah)

Soal-soal ini tidak butuh software, cukup editor teks atau kertas.

::: homework
### Soal 1 — Cocok atau tidak

Buka `exercises/01/homework/01-tasks.txt`. Isinya sepuluh tugas. Untuk
masing-masing, tulis apakah kamu akan memberikannya ke Claude Code apa
adanya, memberikannya setelah menambah informasi, atau tidak
memberikannya ke Claude Code. Beri satu alasan per tugas.

### Soal 2 — Sebutkan langkahnya

Berikut log sebuah session. Untuk setiap baris bernomor, tulis langkah
loop mana (baca, rencanakan, bertindak, periksa) yang sesuai.

    1. Listed the files in internal/store/
    2. Opened store.go and store_test.go
    3. "The query in ListSnippets sorts by created, but two rows can
       have the same time. I will sort by id instead."
    4. Edited store.go: ORDER BY created DESC -> ORDER BY id DESC
    5. Ran: go test ./internal/store/
    6. Read the output: ok

### Soal 3 — Vibe atau bukan

Seorang rekan berkata: "Aku membuat halaman booking kita dengan AI dalam
satu sore. Kodenya tidak kubaca, tapi sudah kuklik semua dan semuanya
jalan." Tulis tiga pertanyaan yang akan kamu ajukan sebelum halaman itu
dipakai publik. Gunakan daftar pola kegagalan di bab ini.

### Tantangan — Aturanmu sendiri

Lima aturan di bab ini adalah aturan buku ini. Tulis aturan yang akan
kamu tambahkan untuk timmu sendiri (minimal dua), dan satu aturan dari
bab ini yang menurutmu terlalu ketat untuk prototipe, beserta alasannya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](01-what-claude-code-is-solutions.html).
