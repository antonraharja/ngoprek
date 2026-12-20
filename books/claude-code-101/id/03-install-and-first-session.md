# 03. Instalasi dan session pertama

Bab ini meng-install Claude Code, login, dan menjalankan session pertama
di folder kosong: Claude menulis program Go kecil, meminta izin untuk
membuat file dan menjalankan sebuah perintah, lalu kamu memeriksa
hasilnya. Di akhir bab kamu tahu cara memulai, keluar dari, dan
melanjutkan session, serta cara mengajukan satu pertanyaan dari shell
tanpa memulai session.

## Tentang contoh di buku ini

Balasan Claude tidak pernah sama dua kali. Prompt yang sama di folder
yang sama menghasilkan kata-kata yang berbeda, urutan langkah yang
berbeda, dan kadang kode yang berbeda. **Balasan yang ditampilkan di
buku ini adalah contoh yang dipersingkat**, ditulis untuk menunjukkan
jenis jawaban yang bisa diharapkan. Jangan berharap layarmu sama persis
kata per kata.

Yang *bisa* diulang: output `git`, `go`, `curl`, dan program lainnya.
Output seperti itu di buku ini berasal dari eksekusi sungguhan.

Claude Code sering berubah. Buku ini diperiksa dengan **Claude Code
2.1.348, pada Desember 2026**. Kalau sebuah perintah atau menu di
versimu tampak berbeda, `/help` di dalam session menampilkan perintah
yang dimiliki versimu, dan dokumentasi di
[code.claude.com/docs](https://code.claude.com/docs/en/overview) selalu
terbaru.

## Instalasi

Ada beberapa cara meng-install Claude Code. **Installer native** adalah
yang disarankan: tidak butuh Node.js, dan memperbarui dirinya sendiri di
latar belakang.

**macOS, Linux, dan WSL:**

```bash
curl -fsSL https://claude.ai/install.sh | bash
```

**Windows, di PowerShell:**

```powershell
irm https://claude.ai/install.ps1 | iex
```

**Windows, di CMD:**

```bat
curl -fsSL https://claude.ai/install.cmd -o install.cmd && install.cmd && del install.cmd
```

Masing-masing mengunduh sebuah script lalu menjalankannya. Itu cara umum
meng-install tool developer, dan sekaligus pola yang tidak boleh kamu
ikuti begitu saja. Kalau ingin melihat dulu apa yang dilakukan script-nya,
unduh, baca, baru jalankan:

```bash
curl -fsSL https://claude.ai/install.sh -o install.sh
less install.sh
bash install.sh
```

### Package manager

Kalau kamu lebih suka mengelola software dengan package manager:

| Package manager | Perintah | Update |
|---|---|---|
| Homebrew (macOS, Linux) | `brew install --cask claude-code` | `brew upgrade claude-code` |
| WinGet (Windows) | `winget install Anthropic.ClaudeCode` | `winget upgrade Anthropic.ClaudeCode` |
| npm (butuh Node.js 18+) | `npm install -g @anthropic-ai/claude-code@latest` | perintah yang sama sekali lagi |

Instalasi lewat package manager **tidak** memperbarui dirinya sendiri;
kamu yang menjalankan perintah update. Jangan pakai `sudo` dengan
instalasi npm. Ada juga repository apt, dnf, dan apk untuk Linux; lihat
halaman setup di dokumentasi.

### Periksa instalasinya

Buka terminal baru, supaya program barunya terbaca, lalu jalankan:

```bash
claude --version
```

    2.1.348 (Claude Code)

Kalau perintahnya tidak ditemukan, folder yang dipakai installer belum
ada di `PATH`. Installer mencetak folder itu di akhir; tambahkan ke
`PATH` di file startup shell-mu, lalu buka terminal baru.

Untuk pemeriksaan yang lebih lengkap, jalankan:

```bash
claude doctor
```

`claude doctor` memeriksa instalasi dan konfigurasi lalu melaporkan
masalah, tanpa memulai session. Jalankan setiap kali ada yang tampak
salah dengan Claude Code itu sendiri (bukan dengan kodemu).

Instalasi native memperbarui dirinya sendiri. Untuk update sekarang
juga:

```bash
claude update
```

## Login

Jalankan `claude` di folder mana pun untuk login pertama kali. Claude
Code membuka halaman browser tempat kamu login dengan akun Claude-mu,
atau dengan akun Console kalau kamu memakai tagihan API. Setelah itu
terminal menunjukkan bahwa kamu sudah login, dan tab browser-nya boleh
ditutup.

Kredensialnya disimpan di komputermu: di Keychain pada macOS, di file
yang hanya bisa dibaca user-mu pada Linux, dan di file di profil-mu pada
Windows. Kamu tidak perlu login lagi di setiap session.

Perintah untuk mengelola login dari shell:

```bash
claude auth status    # which account is logged in
claude auth logout
claude auth login
```

Di dalam session, `/login` dan `/logout` melakukan hal yang sama.

::: warn
Kalau environment variable `ANTHROPIC_API_KEY` di-set di shell-mu,
Claude Code menawarkan untuk memakai key itu, dan pemakaiannya ditagih
ke akun Console pemilik key tersebut, bukan ke langgananmu. Kalau kamu
berlangganan dan masih punya API key lama di profil shell, hapus key-nya
atau tolak saat Claude Code bertanya.
:::

## Session pertama

Buat folder kosong dan jalankan Claude Code di dalamnya:

```bash
mkdir -p ~/code/hello
cd ~/code/hello
claude
```

### Workspace trust

Pertama kali kamu menjalankan Claude Code di sebuah folder, ia bertanya
apakah kamu memercayai file di dalamnya. Ini penting karena sebuah
proyek bisa berisi konfigurasi yang membuat Claude Code menjalankan
perintah, dan file yang teksnya mencoba memberi instruksi ke Claude.
Untuk folder yang baru saja kamu buat, percayai saja. Untuk repository
yang kamu clone dari orang asing, baca Bab 14 dulu.

### Layarnya

Setelah itu kamu melihat tempat untuk mengetik. Di atasnya, Claude Code
menampilkan folder tempat ia bekerja. Di bawahnya, baris status
menampilkan mode saat ini dan informasi lain. Kamu mengetik permintaan
dengan bahasa biasa dan menekan Enter.

Ketik prompt ini (juga ada di `exercises/03/prompts.txt`):

```text
Create a Go module named example.com/hello in this folder, with a main.go
that prints today's date as YYYY-MM-DD and the number of days left in the
current year. Standard library only. Then run it with go run and show me
the output.
```

Prompt di buku ini ditulis dalam bahasa Inggris supaya sama dengan file
di `exercises/`. Claude juga memahami prompt berbahasa Indonesia.

Untuk mengetik beberapa baris dalam satu prompt, tekan Ctrl+J untuk
baris baru (di banyak terminal Shift+Enter juga bisa). Enter mengirim
prompt-nya.

### Permintaan izin

Sekarang Claude menjalankan loop dari Bab 1. Ia melihat isi folder
(kosong), memutuskan dua file, dan ingin membuatnya. Sebelum menulis
file, Claude Code menunjukkan apa yang ingin ditulis dan meminta izin.
Kata-kata pilihannya bergantung pada versi, tapi intinya:

- **Yes**: izinkan tindakan yang ini saja.
- **Yes, and don't ask again** untuk jenis tindakan ini di proyek ini:
  Claude Code mengingat pilihan itu.
- **No**, bisa disertai catatan yang memberi tahu Claude harus berbuat
  apa.

Untuk sekarang, jawab **Yes** setiap kali, dan baca apa yang kamu
setujui. Lalu ia ingin menjalankan `go run .`: sebuah perintah shell,
yang juga butuh izinmu. Setujui juga.

Setelah selesai, kamu melihat sesuatu seperti ini. Ini contoh yang
dipersingkat; kata-katamu akan berbeda:

> I created `go.mod` and `main.go`. Running it:
>
>     Today is 2026-12-16
>     Days left this year: 15
>
> The program computes the day of the year of December 31 and subtracts
> today's day of the year.

File yang ditulis Claude tidak akan identik dengan yang ada di
`exercises/03/hello/main.go`, tapi seharusnya melakukan hal yang sama.
Periksa sendiri di terminal kedua:

```bash
cd ~/code/hello
go run .
```

    Today is 2026-12-16
    Days left this year: 15

Tanggal dan hitunganmu akan berbeda. Langkah ini bukan formalitas.
Inti buku ini adalah kamu yang memeriksa. Di sini pemeriksaannya adalah
menjalankan program sendiri dan membaca `main.go`. Apakah ia melakukan
apa yang diminta prompt? Adakah bagian yang tidak kamu pahami?

::: try-this
Ajukan pertanyaan lanjutan di session yang sama:

```text
Explain the line that computes the number of days. Could it be off by one
on December 31? Do not change the code.
```

"Do not change the code" membuat ini menjadi pertanyaan, bukan tugas.
Claude menjawab tanpa mengubah apa pun. Bandingkan jawabannya dengan
pendapatmu, lalu coba programnya dengan tanggal palsu kalau ingin yakin.
:::

### Perintah berguna di dalam session

Baris yang diawali `/` adalah perintah untuk Claude Code itu sendiri,
bukan prompt untuk model:

| Perintah | Fungsinya |
|---|---|
| `/help` | Menampilkan perintah yang tersedia di versimu |
| `/exit` | Mengakhiri session (Ctrl+D dua kali sama saja) |
| `/clear` | Memulai percakapan baru yang kosong di session yang sama |
| `/usage` | Menampilkan pemakaian session, dan batas paketmu |
| `/model` | Menampilkan atau mengganti model |

Ketik `/` saja untuk melihat daftar yang bisa kamu saring dengan
mengetik.

Tekan **Esc** saat Claude sedang bekerja untuk menyelanya. Pekerjaan
yang sudah dikerjakan tetap ada; lalu kamu bisa mengetik koreksi. Bab 4
membahas ini dan lebih banyak lagi.

## Keluar dan kembali lagi

Akhiri session dengan `/exit`. Percakapannya tersimpan di komputermu.
Kembali di shell, ada dua cara untuk melanjutkannya:

```bash
claude -c          # continue the most recent conversation in this folder
claude -r          # pick an earlier conversation from a list
```

`claude -c` (bentuk panjang `--continue`) yang paling sering kamu pakai:
kamu menutup terminal, atau pergi makan siang, dan ingin melanjutkan
dari tempat kamu berhenti. `claude -r` (`--resume`) menampilkan daftar
percakapan sebelumnya untuk dipilih. Di dalam session, `/resume`
melakukan hal yang sama.

Melanjutkan percakapan mengembalikan apa yang sudah dibicarakan, bukan
ingatan tentang proyekmu secara umum. Session baru dimulai tanpa
pengetahuan apa pun tentang session sebelumnya, selain yang tertulis di
file seperti `CLAUDE.md` (Bab 12).

## Satu pertanyaan tanpa session

Kadang kamu tidak ingin percakapan, cukup satu jawaban. **Print mode**
mengirim satu prompt, mencetak jawabannya, lalu selesai:

```bash
claude -p "In two sentences: what does main.go in this folder print?"
```

Flag `-p` (`--print`) membuat Claude Code bekerja seperti program
command-line lainnya. Kamu bisa mengalirkan teks ke dalamnya:

```bash
go vet ./... 2>&1 | claude -p "Explain these warnings, one line each."
```

dan mengalirkan jawabannya ke program lain. Bagian 7 memakai print mode
di script dan CI. Untuk pekerjaan interaktif di sebagian besar buku ini,
kamu memakai `claude` biasa.

::: note
Print mode tidak berhenti untuk meminta izin seperti session interaktif.
Pakai untuk pertanyaan dan membaca. Untuk perubahan, pakai session
interaktif, tempat kamu melihat dan menyetujui setiap langkah.
:::

## Yang bisa salah

| Gejala | Kemungkinan penyebab |
|---|---|
| `claude: command not found` | Perlu terminal baru, atau folder instalasi tidak ada di `PATH` |
| Browser tidak terbuka untuk login | Salin sendiri URL yang dicetak terminal ke browser |
| Pemakaian ditagih ke Console, bukan ke langganan | `ANTHROPIC_API_KEY` di-set di shell-mu |
| Di Windows, perintah gagal dengan syntax error Bash | Git for Windows belum ter-install, jadi perintah berjalan di PowerShell |
| Ada yang aneh dengan Claude Code itu sendiri | Jalankan `claude doctor` |

## PR (pekerjaan rumah)

Starter dan jawabannya ada di `exercises/03/homework/`.

::: homework
### Soal 1 — Instalasimu

Jalankan `claude --version` dan `claude doctor`. Catat versinya,
bagaimana kamu meng-install Claude Code, dan apakah ia memperbarui
dirinya sendiri. Kalau `doctor` melaporkan masalah, catat masalahnya dan
cara kamu memperbaikinya.

### Soal 2 — Program kedua

Buat folder kosong baru `reverse`, jalankan Claude Code di dalamnya, dan
minta program Go yang membaca baris dari standard input lalu mencetaknya
dengan urutan terbalik. Tulis prompt-nya sendiri. Lalu periksa programnya
dari terminalmu sendiri dengan:

```bash
printf 'one\ntwo\nthree\n' | go run .
```

Apa yang terjadi dengan input kosong? Baca kodenya dan putuskan apakah
ia menangani error saat membaca.

### Soal 3 — Print mode

Di folder `hello`, tanyakan dengan `claude -p` apa yang dicetak program
itu. Lalu alirkan output `go run .` ke `claude -p` dan tanyakan apakah
jumlah harinya benar untuk tanggal hari ini. Tulis satu perbedaan antara
print mode dan session interaktif.

### Soal 4 — Continue atau resume

Mulai session di `hello`, ajukan satu pertanyaan, lalu `/exit`. Kemudian
jalankan `claude -c` dan tanyakan: "What did I ask you in this
conversation?" Keluar lagi dan jalankan `claude -r`. Jelaskan dalam satu
kalimat masing-masing kapan kamu memakai `-c` dan kapan `-r`.

### Tantangan — Baca sebelum menjalankan

Unduh script instalasi ke sebuah file, bukan dialirkan ke `bash`, lalu
baca. Tulis tiga hal yang dilakukannya (misalnya: di mana ia menaruh
programnya, apa yang diperiksa lebih dulu, apa yang diunduh).
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](03-install-and-first-session-solutions.html).
