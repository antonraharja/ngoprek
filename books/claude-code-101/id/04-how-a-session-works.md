# 04. Cara kerja session

Bab 3 menjalankan satu prompt dari awal sampai akhir. Bab ini melihat
apa yang terjadi di dalam session: tool apa yang dipakai Claude, kapan
ia meminta izin, cara menghentikannya, cara membatalkan apa yang
dikerjakannya, dan cara memberinya file, output perintah, dan gambar
tanpa mengetik ulang. Program latihannya adalah konverter suhu kecil di
`exercises/04/temps/`.

Salin folder itu ke tempat di luar file buku ini, misalnya ke
`~/code/temps`, lalu jalankan Claude Code di dalamnya:

```bash
cp -r exercises/04/temps ~/code/temps
cd ~/code/temps
claude
```

Prompt yang dipakai di bab ini ada di `exercises/04/prompts.txt`.

## Folder kerja

Claude Code bekerja pada folder tempat kamu menjalankannya, dan folder di
bawahnya. Itulah **folder kerja** (working directory). Claude boleh
membaca file di sana dengan bebas. Mengubah file di sana, dan apa pun di
luarnya, butuh izin.

Inilah alasan kamu menjalankan Claude Code di dalam proyek, bukan di
folder home. Di folder home, setiap file milikmu, termasuk SSH key dan
profil browser, ada di dalam folder kerja.

## Tool

Claude tidak menyentuh komputermu secara langsung. Ia meminta Claude Code
menjalankan sebuah **tool**, lalu Claude Code menjalankannya dan
mengembalikan hasilnya. Tool-tool itu terbagi dalam beberapa kelompok:

| Kelompok | Fungsinya | Contoh di session |
|---|---|---|
| Baca | Membaca file, menampilkan isi folder | Read main.go |
| Cari | Mencari file berdasarkan nama, mencari teks di file | Searched for "ParseFloat" |
| Ubah dan tulis | Mengubah sebagian file, membuat file | Updated main.go |
| Shell | Menjalankan perintah di shell-mu | Ran: go test ./... |
| Web | Mencari di web, mengambil halaman | Fetched pkg.go.dev/strconv |
| Agent | Menjalankan pembantu (subagent) dengan context sendiri untuk tugas sampingan | Bab 33 |

Setiap pemakaian tool ditampilkan di session sebagai satu baris atau
blok pendek: tool-nya, targetnya, dan ringkasan hasilnya. Kamu bisa
membukanya untuk melihat output lengkap.

Ajukan pertanyaan membaca lebih dulu:

```text
Explain what this program does and how convert handles its input. Do not
change any files.
```

Kamu akan melihat ia membaca `main.go` dan mungkin `main_test.go`, tanpa
permintaan izin: membaca di dalam folder kerja diperbolehkan. Lalu ia
menjawab. Contoh yang dipersingkat:

> `temps` takes one argument such as `21.5C` or `70F`. `convert`
> uppercases it, takes the last character as the unit, and parses the
> rest with `strconv.ParseFloat`. C converts to F and F to C, with one
> decimal. Any other unit is an error. The test covers four conversions
> and one bad unit.

## Permintaan izin dan mode

Apa pun yang mengubah sesuatu, atau menjangkau keluar, bertanya dulu. Di
mode standar artinya:

- mengubah atau membuat file,
- menjalankan perintah shell (kecuali beberapa yang hanya membaca),
- mengambil sesuatu dari jaringan.

Saat permintaan izin muncul, baca. Untuk perubahan file kamu melihatnya
sebagai diff: baris yang dihapus dan baris yang ditambah. Untuk perintah
kamu melihat perintahnya persis. Kamu bisa menyetujui sekali,
menyetujui jenis tindakan ini untuk sisa proyek, atau menolak dan
mengatakan apa yang harus dilakukan.

Menolak bukan kegagalan. "No, use the existing test table instead of a
new test function" adalah koreksi yang diikuti Claude di langkah
berikutnya.

### Mode

Seberapa sering Claude Code bertanya bergantung pada **permission
mode**. Tekan **Shift+Tab** untuk berpindah antar mode; baris status di
bawah prompt menunjukkan mode saat ini. Ringkasnya:

| Mode | Perilaku |
|---|---|
| `default` | Bertanya sebelum mengubah file, menjalankan perintah, dan akses jaringan |
| `acceptEdits` | Mengubah file dan menjalankan perintah file sederhana (`mkdir`, `mv`, `cp`) di folder kerja tanpa bertanya; tetap bertanya untuk perintah lain |
| `plan` | Hanya membaca dan merencanakan; kamu menyetujui rencananya sebelum ada yang berubah (Bab 11) |
| `auto` | Pemeriksaan terpisah me-review setiap tindakan dan memblokir yang berisiko; lebih sedikit pertanyaan, tapi bukan jaminan aman. Tidak tersedia di semua paket atau model |
| `dontAsk` | Menolak semua yang biasanya bertanya; hanya tindakan yang sudah kamu izinkan sebelumnya yang berjalan |
| `bypassPermissions` | Melewati hampir semua pemeriksaan. Hanya untuk container atau mesin virtual sekali pakai |

Mode mana yang muncul saat kamu menekan Shift+Tab bergantung pada versi,
paket, dan setting-mu. Bab 14 membahas mode, aturan yang disimpan, dan
setting secara rinci. Sampai saat itu, tetap di `default` dan baca setiap
permintaan izin. Memang lebih lambat, dan justru itu tujuannya: kamu
mempelajari apa yang dikerjakan Claude sebelum memutuskan apa yang boleh
dikerjakannya tanpa bertanya.

## Menyela dengan Esc

Tekan **Esc** saat Claude sedang bekerja untuk menghentikannya. Pakai
begitu kamu melihatnya mengarah ke jalan yang salah: membaca bagian
proyek yang salah, mulai menulis ulang sesuatu yang tidak kamu minta,
atau menjalankan perintah yang tidak kamu inginkan. Apa yang sudah
dikerjakannya tetap ada; Esc hanya menghentikan langkah berikutnya. Lalu
ketik koreksi:

```text
Stop. Keep the format string as it is; only change the test.
```

Menyela lebih awal menghemat waktu dan token. Pendekatan salah yang
berjalan tiga menit menghasilkan tiga menit perubahan yang harus
dibatalkan.

## Membatalkan: checkpoint dan rewind

Claude Code menyimpan **checkpoint** sebelum Claude mengubah file. Kamu
bisa kembali ke salah satunya:

- Tekan **Esc dua kali** saat prompt kosong, atau
- ketik `/rewind` (juga tersedia sebagai `/checkpoint` dan `/undo`).

Muncul daftar prompt-mu sebelumnya. Pilih titik yang ingin kamu tuju.
Kamu bisa mengembalikan kode, percakapan, atau keduanya, atau meminta
percakapan sejak titik itu diringkas.

Coba. Minta sebuah perubahan:

```text
Change the output so it prints both values, for example "21.5C = 70.7F".
Update the test. Run go test.
```

Setujui perubahan file dan eksekusi test-nya, lalu periksa sendiri
hasilnya:

```bash
go run . 21.5C
```

Lalu tekan Esc dua kali, pilih prompt yang baru saja kamu kirim, dan
kembalikan kodenya. Jalankan programnya lagi: ia mencetak `70.7F` lagi,
seperti sebelumnya.

### Checkpoint bukan version control

Checkpoint adalah tombol undo untuk session saat ini. Ia bukan pengganti
Git:

- Checkpoint melacak perubahan yang dibuat Claude dengan tool edit-nya.
  File yang diubah oleh **perintah shell** (`rm`, `mv`, code generator,
  `go mod tidy`) dan perubahan yang kamu buat sendiri di editor tidak
  dilacak dengan cara yang sama.
- Checkpoint milik satu session di komputermu. Ia bukan riwayat yang
  bisa kamu bagikan, review, atau simpan berbulan-bulan.
- Checkpoint tidak punya pesan. Sebuah commit Git menjelaskan *kenapa*
  sesuatu berubah.

Bagian 2 menyiapkan Git, dan sejak itu setiap keadaan yang berjalan
adalah satu commit. Pakai rewind untuk "langkah terakhir tadi salah",
dan Git untuk yang lainnya.

::: warn
Sebelum membiarkan Claude menjalankan perintah yang menghapus atau
memindahkan file, pastikan keadaan saat ini sudah di-commit. Rewind
bukan jaring pengaman untuk itu.
:::

## Shell mode dengan `!`

Kadang kamu ingin menjalankan perintah sendiri, di dalam session. Ketik
`!` di awal prompt, lalu perintahnya:

```text
! go test ./...
```

Perintahnya langsung berjalan, tanpa lewat model, dan output-nya
ditambahkan ke percakapan. Claude melihatnya, jadi prompt berikutnya bisa
merujuk ke sana: "test di atas gagal, kenapa?". Ini lebih cepat dan
memakai lebih sedikit token daripada meminta Claude menjalankan
perintahnya untukmu.

## Menyebut file dengan `@`

Ketik `@` dan awal nama file; Claude Code melengkapinya. Isi file itu
disertakan dalam prompt-mu:

```text
Look at @main_test.go and tell me which inputs are not tested.
```

Tanpa menyebutnya, Claude mungkin tetap menemukan dan membaca file itu.
Dengan menyebutnya, kamu menghemat satu langkah dan memperjelas file mana
yang kamu maksud. Nama folder setelah `@` menyertakan daftar isi folder
itu. File yang sangat besar tidak disertakan seluruhnya.

## Gambar

Kamu bisa menempelkan screenshot ke prompt: dialog error, halaman yang
tampil salah, sketsa desain. Tempel dengan **Ctrl+V** (Cmd+V di iTerm2
pada macOS, Alt+V di Windows), seret file-nya ke terminal, atau berikan
path ke file gambar. Bab 23 memakai ini untuk halaman-halaman Snipbox.

## Melihat pemakaian session

Semua yang ada di percakapan memakai ruang di **context window**, yaitu
jumlah teks yang bisa dipertimbangkan model sekaligus. Dua perintah
menunjukkan keadaannya:

- `/context` menunjukkan seberapa penuh context window, dan diisi apa:
  instruksi sistem, file `CLAUDE.md`-mu, percakapan, output tool.
- `/usage` menunjukkan pemakaian session, dan untuk langganan seberapa
  dekat kamu dengan batas.

Bab 13 membahas apa yang harus dilakukan saat context penuh.

## Pertanyaan sampingan dengan `/btw`

Kadang kamu punya pertanyaan singkat yang tidak ada hubungannya dengan
tugas, seperti arti sebuah format verb. Menanyakannya sebagai prompt
biasa menambahkannya ke percakapan, tempat ia memakai ruang selama sisa
session. `/btw` menanyakannya di samping:

```text
/btw what does %.1f mean in a Go format string?
```

Jawabannya ditampilkan, tapi pertanyaan dan jawabannya tidak tinggal di
percakapan.

## Beberapa tombol lain

| Tombol | Fungsinya |
|---|---|
| Ctrl+J | Baris baru di prompt (Shift+Enter di banyak terminal) |
| Ctrl+R | Mencari prompt sebelumnya |
| Ctrl+G | Mengedit prompt di editor teksmu |
| Ctrl+B | Memindahkan perintah atau pembantu yang sedang berjalan ke latar belakang |
| Esc | Menghentikan Claude, atau menutup dialog |
| Esc Esc | Membuka daftar rewind (saat prompt kosong) |
| Shift+Tab | Permission mode berikutnya |

Kamu bisa mengetik prompt baru saat Claude sedang bekerja. Prompt itu
diantrekan dan dikirim saat giliran yang sedang berjalan selesai.

::: try-this
Di session `temps`, jalankan `! go test -v ./...`. Lalu tanyakan: "Which
of the test cases above would fail if convert forgot to uppercase its
input?" Claude menjawab dari output yang dimasukkan `!` ke percakapan.
:::

## PR (pekerjaan rumah)

File-nya ada di `exercises/04/homework/`. Pakai salinan
`exercises/04/temps/` milikmu.

::: homework
### Soal 1 — Sebutkan tool-nya

Buka `exercises/04/homework/01-session.txt`. Untuk setiap baris potongan
session itu, tulis jenis tool yang dipakai dan apakah Claude Code meminta
izin di mode default.

### Soal 2 — Rewind

Di session `temps`, minta Claude menambahkan Kelvin (`300K`) sebagai
satuan input ketiga, dikonversi ke Celsius. Periksa dengan
`go run . 300K`. Lalu rewind kodenya ke sebelum prompt itu dan periksa
bahwa `go run . 300K` gagal lagi. Catat langkah-langkah yang kamu ambil.

### Soal 3 — Shell mode atau prompt

Jalankan test-nya dua kali: sekali dengan `! go test ./...`, sekali
dengan meminta "run the tests". Catat dua perbedaan yang kamu lihat.

### Soal 4 — Menyela

Minta: "Rewrite this program with the cobra library and subcommands."
Begitu kamu melihat Claude mulai, tekan Esc. Lalu tulis prompt yang
mengarahkannya ke sesuatu yang lebih kecil: tambahkan flag `-precision`,
dengan standard library. Apa yang terjadi dengan perubahan yang sudah
dibuat sebelum kamu menekan Esc?

### Tantangan — Saat rewind tidak bisa menolong

Sebutkan tiga situasi di mana `/rewind` tidak bisa mengembalikan apa yang
hilang, tapi sebuah commit Git bisa. Untuk masing-masing, jelaskan
alasannya.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](04-how-a-session-works-solutions.html).
