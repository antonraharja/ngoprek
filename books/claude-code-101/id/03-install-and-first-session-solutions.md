# 03. Instalasi dan session pertama — Solusi PR

Jawaban Soal 1 dan 4 bergantung pada komputermu. Solusinya menjelaskan
apa isi jawaban yang baik.

## Soal 1 — Instalasimu

**Cara berpikir.** Gunanya mencatat ini adalah kamu akan membutuhkannya
nanti: saat ada yang rusak setelah update, atau saat rekan bertanya
bagaimana kamu menyiapkannya.

**Solusi yang dikerjakan.** Jawaban yang lengkap seperti ini:

    Version: 2.1.348 (Claude Code)
    Installed with: native installer (curl ... install.sh | bash)
    Updates: by itself in the background; claude update to update now
    claude doctor: no problems

Kalau kamu memakai Homebrew atau WinGet, baris ketiganya menjadi "tidak,
aku menjalankan brew upgrade claude-code" (atau `winget upgrade
Anthropic.ClaudeCode`).

**Kesalahan umum.** Meng-install dua kali, sekali dengan installer
native dan sekali dengan package manager, lalu tidak tahu `claude` mana
yang berjalan. `which claude` (atau `where claude` di Windows)
menunjukkan yang ditemukan shell-mu lebih dulu. Hapus yang lain.

## Soal 2 — Program kedua

**Cara berpikir.** Prompt-nya butuh tiga hal: apa yang dibaca program
(standard input, baris per baris), apa yang ditulisnya (baris yang sama,
yang terakhir lebih dulu), dan batasan apa pun yang kamu pedulikan
(hanya standard library). Lalu pemeriksaannya tugasmu: jalankan dengan
input yang kamu ketahui dan baca kodenya.

**Solusi yang dikerjakan.** Prompt yang berhasil:

```text
Create a Go module named example.com/reverse in this folder. main.go reads
lines from standard input until EOF and prints them in reverse order.
Standard library only. If reading fails, print the error to stderr and
exit with status 1. Run it with: printf 'one\ntwo\nthree\n' | go run .
```

Program yang melakukan ini ada di
`exercises/03/homework/solutions/02-reverse/main.go`:

```go
var lines []string
sc := bufio.NewScanner(os.Stdin)
for sc.Scan() {
	lines = append(lines, sc.Text())
}
if err := sc.Err(); err != nil {
	fmt.Fprintln(os.Stderr, "reverse:", err)
	os.Exit(1)
}
slices.Reverse(lines)
```

Menjalankannya:

```bash
printf 'one\ntwo\nthree\n' | go run .
```

    three
    two
    one

Dengan input kosong program ini tidak mencetak apa pun dan keluar dengan
status 0, sesuai yang seharusnya dilakukan sebuah filter Unix.

**Kesalahan umum.** Tidak memeriksa `sc.Err()` setelah loop. Loop
berhenti baik di akhir input maupun saat terjadi error, dan hanya `Err`
yang membedakan keduanya. Kalau prompt-mu tidak meminta penanganan error
dan Claude tidak menambahkannya, itulah pelajarannya: yang tidak kamu
minta, mungkin tidak kamu dapat. Hal kedua: secara default
`bufio.Scanner` menolak baris yang lebih panjang dari 64 KB. Untuk
program PR itu tidak masalah; untuk tool sungguhan kamu akan
menanyakannya.

## Soal 3 — Print mode

**Cara berpikir.** Print mode artinya satu prompt masuk, satu jawaban
keluar. Perintah kedua menggabungkannya dengan pipe, jadi Claude melihat
output program sebagai bagian dari prompt.

**Solusi yang dikerjakan.**

```bash
claude -p "In two sentences: what does main.go in this folder print?"
go run . | claude -p "Today is the date on the first line. Is the number of days left in the year right?"
```

Perbedaan yang bisa kamu tulis (satu saja cukup):

- Print mode selesai setelah satu jawaban; tidak ada percakapan untuk
  dilanjutkan dengan pertanyaan susulan.
- Print mode tidak berhenti untuk meminta izin; ia untuk pertanyaan,
  bukan untuk perubahan yang ingin kamu setujui langkah demi langkah.
- Print mode bisa dipakai di pipe atau script, seperti `grep` atau `jq`.

**Kesalahan umum.** Meminta print mode untuk "memperbaiki" sesuatu dan
berharap ada persetujuan interaktif. Pakai session interaktif untuk
perubahan.

## Soal 4 — Continue atau resume

**Cara berpikir.** Kedua perintah mengembalikan percakapan yang
tersimpan. Bedanya ada pada percakapan yang mana.

**Solusi yang dikerjakan.**

- `claude -c` melanjutkan percakapan **terakhir** di folder saat ini.
  Pakai saat kamu baru saja keluar dan ingin melanjutkan dari tempat
  berhenti.
- `claude -r` menampilkan **daftar** percakapan sebelumnya untuk
  dipilih. Pakai saat kamu menginginkan yang lebih lama, misalnya
  percakapan kemarin tentang bug login, bukan percakapan pagi ini
  tentang CSS.

Setelah `claude -c`, pertanyaan "What did I ask you in this
conversation?" mendapat jawaban yang mengutip pertanyaanmu sebelumnya.
Di session baru (`claude` biasa), pertanyaan yang sama mendapat jawaban
bahwa belum ada pertanyaan sebelumnya.

## Tantangan — Baca sebelum menjalankan

**Cara berpikir.** Baca script dari atas. Cari apa yang diperiksanya,
apa yang diunduh dan dari mana, apa yang diverifikasi, dan di mana ia
menulis.

**Solusi yang dikerjakan.** Installer Linux dan macOS (Desember 2026)
melakukan hal-hal ini, di antaranya:

1. Ia menolak berjalan dengan `sudo`, karena Claude Code ter-install di
   folder home-mu dan tidak butuh akses root.
2. Ia butuh `curl` atau `wget`, dan berhenti kalau keduanya tidak ada.
3. Ia mendeteksi sistem dengan `uname` (macOS atau Linux, x64 atau
   ARM64, dan di Linux apakah library C-nya musl, seperti di Alpine).
   Ia berhenti di Windows dan menunjuk ke dokumentasi.
4. Ia menanyakan versi terbaru ke server unduhan, lalu mengunduh manifest
   berisi checksum SHA-256 untuk setiap platform.
5. Ia mengunduh programnya ke `~/.claude/downloads`, membandingkan
   checksum SHA-256-nya dengan manifest, lalu menghapus file dan berhenti
   kalau berbeda.
6. Ia menjalankan program yang diunduh dengan `install`, yang menyiapkan
   perintah `claude` dan integrasi shell, lalu menghapus file unduhan.

Daftarmu mungkin menyebut langkah lain; tiga mana saja yang kamu temukan
di script itu adalah jawaban yang benar. Yang penting kebiasaannya:
script yang dialirkan ke `bash` berjalan dengan hak user-mu, jadi
mengetahui apa yang dilakukannya adalah bagian dari meng-install-nya.
