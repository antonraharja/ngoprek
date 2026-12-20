# 13. Context window

Claude membaca seluruh percakapan setiap kali menjawab: prompt-mu,
balasannya sendiri, setiap file yang ia buka, setiap output perintah.
Semua itu bersama-sama disebut **context**, dan jumlah yang bisa diterima
model sekaligus disebut **context window**. Ukurannya besar, tetapi tidak
tak terbatas, dan cara kamu memakainya mengubah kualitas hasil kerjanya.

Bab ini tentang menjaga context tetap berguna: apa yang mengisinya,
cara melihatnya, dan kapan mengosongkannya.

## Apa yang mengisi context

Di awal session, sebelum prompt pertamamu, context sudah berisi:

- Instruksi Claude Code sendiri dan deskripsi tool-tool-nya.
- File memorimu: `~/.claude/CLAUDE.md`, `CLAUDE.md` proyek, aturan tanpa
  `paths:`, bagian awal auto memory ([Bab 12](12-claude-md-and-memory.html)).
- Deskripsi skill, subagent, dan tool MCP yang ter-install
  ([Bab 33](33-extending-claude-code.html)).

Lalu, selama kamu bekerja, setiap giliran menambahkan:

- prompt-mu,
- setiap file yang dibaca Claude, utuh atau bagian yang ia baca,
- setiap perintah dan output-nya: satu run `go test -v` dengan output
  300 baris berarti 300 baris context,
- setiap edit,
- balasan Claude.

Tidak ada yang terhapus dengan sendirinya sampai window-nya hampir
penuh. Session tempat Claude membaca dua puluh file, menjalankan test
sepuluh kali, dan mencoba tiga pendekatan untuk satu bug membawa semua
itu ke prompt berikutnya, termasuk pendekatan yang gagal.

## Kenapa ini penting

Context yang penuh bukan hanya soal biaya. Ia mengubah jawabannya:

- **Informasi lama bersaing dengan yang baru.** Kalau Claude membaca
  `store.go` sejam lalu dan sejak itu kamu mengubahnya, kedua versi bisa
  ada di context. Biasanya ia tahu mana yang terbaru; tidak selalu.
- **Percobaan yang gagal tetap tinggal.** Setelah tiga pendekatan yang
  salah, pendekatan keempat ditulis di samping catatan tiga yang pertama.
- **Instruksi jadi encer.** Satu aturan di `CLAUDE.md` hanyalah satu
  paragraf di antara ribuan baris output tool.
- **Biayanya lebih mahal.** Setiap giliran mengirim seluruh context.
  Session yang panjang memakai lebih banyak batas pemakaian plan-mu, atau,
  dengan billing API, lebih banyak token. `/usage` menunjukkan berapa
  banyak.

## Melihatnya: /context

```text
/context
```

menampilkan grid context window, diwarnai menurut pemakainya: system
prompt dan tool, file memori, percakapan, ruang kosong. Jalankan setelah
beberapa tugas dan kamu akan melihat bagian percakapan membesar.

```text
/context all
```

menambahkan detailnya, termasuk daftar file memori yang dimuat.

## Mengosongkannya: /clear

```text
/clear
```

memulai percakapan baru di terminal yang sama. Context kembali ke keadaan
awal: system prompt, tool, file memori. File-mu di disk tidak tersentuh;
hanya percakapannya yang hilang. Kamu bisa memberi nama percakapan lama
untuk dipakai nanti: `/clear search-work`.

Pakai `/clear` di antara tugas yang tidak berhubungan. Fitur pencarian
sudah selesai dan sudah di-commit; tugas berikutnya adalah format
tanggal. Tidak ada dari pekerjaan pencarian yang membantu urusan tanggal,
jadi mulai dari bersih.

Ini kebiasaan paling berguna di bab ini, dan yang paling sering
dilewatkan orang. Tugas baru di context yang segar dimulai hanya dengan
`CLAUDE.md`, spec, dan prompt-mu, dan memang dari situlah kamu mau
Claude bekerja.

## Memadatkannya: /compact

Kadang kamu sedang di tengah tugas dan context-nya sudah besar, tetapi
kamu tidak mau kehilangan alurnya. `/compact` mengganti percakapan sejauh
ini dengan ringkasan:

```text
/compact
```

Kamu bisa menyebutkan apa yang harus dipertahankan ringkasan itu:

```text
/compact Keep the decision to escape LIKE wildcards, the list of files
changed, and the failing test name. Drop the test output.
```

Ringkasan kehilangan detail. Teks error yang persis, urutan percobaan,
komentar yang kamu ucapkan sambil lalu: semua itu bisa hilang. Kalau
sebuah detail penting, sebutkan di instruksinya, atau tulis ke file
sebelum memadatkan.

Saat session menjadi panjang, Claude Code juga memadatkan dengan
sendirinya. Ringkasan itu ditulis tanpa instruksimu. Kalau kamu melihat
session mendekati batas, memadatkan sendiri dengan instruksi, atau
melakukan clear, memberimu kendali atas apa yang dipertahankan.

## Kembali: /resume dan --continue

Percakapan disimpan. Untuk kembali ke salah satunya:

```bash
claude -c                 # continue the most recent conversation in this directory
claude -r                 # pick one from a list
claude -r search-work     # resume one by name or ID
```

Di dalam session, `/resume` membuka daftar yang sama, atau menerima nama.

Melanjutkan session membawa kembali seluruh context lama, sebesar apa
pun. Itu tepat kalau kamu berhenti di tengah tugas (akhir hari, rapat)
dan mau melanjutkan. Tidak tepat kalau percakapan lama itu tentang hal
lain.

## Menjaga context utama tetap kecil

### Minta output lebih sedikit

Output perintah sering menjadi bagian terbesar. Minta yang kamu
butuhkan saja:

```text
Run go test ./... and show me only the failing tests.
```

Claude bisa menjalankan perintah dengan output lebih sedikit dengan
sendirinya (`go test ./...` alih-alih `go test -v ./...`) kalau
`CLAUDE.md` menyebutkannya, atau kalau kamu memintanya.

### Biarkan subagent yang mencari

**Subagent** adalah Claude kedua dengan context-nya sendiri yang
terpisah. Claude Code bisa menyerahkan tugas ke subagent, yang
mengerjakannya dan hanya mengembalikan kesimpulannya. Subagent bawaan
**Explore** dibuat untuk mencari di codebase: ia bisa membaca tiga puluh
file, dan percakapan utama mendapat satu paragraf yang menyebutkan di
mana letak hal yang dicari.

Kamu bisa memintanya langsung:

```text
Use a subagent to find every place where Snipbox writes to the
database, and report the function names and files. Do not read the
files into this conversation.
```

Total token-nya sama atau lebih tinggi, tetapi context utama, yang
menjadi dasar prompt-prompt berikutnya, tetap kecil. Subagent buatanmu
sendiri dibahas di [Bab 33](33-extending-claude-code.html).

### Pertanyaan sampingan

`/btw` mengajukan pertanyaan singkat tanpa menambahkannya ke percakapan:

```text
/btw what does SQLite's LIKE do with non-ASCII letters?
```

Jawabannya ditampilkan, dan percakapan berlanjut seolah-olah kamu tidak
bertanya.

## Tanda session sudah melenceng

Mulai dari awal kalau kamu melihat:

- Claude mengulangi perbaikan yang sudah gagal.
- Ia merujuk ke kode yang sudah kamu ubah atau hapus.
- Ia lupa aturan yang tadi ia ikuti.
- Jawabannya makin panjang dan makin banyak keraguan.
- Kamu sudah menghabiskan lebih banyak prompt untuk mengoreksi daripada
  yang seharusnya dibutuhkan tugas itu.

Godaannya adalah terus mengoreksi. Setiap koreksi menambah context yang
justru menyebabkan masalahnya. Satu awal baru dengan prompt yang baik
biasanya lebih cepat daripada lima koreksi lagi.

## Catatan serah terima

Sebelum `/clear` di tengah tugas, tuliskan apa yang dibutuhkan session
berikutnya. Minta Claude yang melakukannya:

```text
Write a handoff note to notes/handoff.md for someone who continues this
task in a new session: the goal, what is done, what was tried and did
not work (and why), the current failing test with its exact output,
and the next step. Under 40 lines.
```

Lalu `/clear`, dan mulai session baru dengan:

```text
Read @notes/handoff.md and continue from the next step.
```

Session baru mendapat kesimpulannya tanpa jalan yang menuju ke sana.
File itu juga menjadi catatan untukmu. Jangan di-commit kecuali berguna
bagi tim; satu baris `notes/` di `.gitignore`, atau instruksi di
`CLAUDE.local.md`, menjaganya tetap lokal.

`exercises/13/handoff-example.md` adalah contoh dari fitur pencarian.

::: try-this
Di session tempat kamu sudah mengerjakan beberapa tugas, jalankan
`/context`. Lalu jalankan `/clear` dan `/context` lagi. Bandingkan ukuran
bagian percakapannya. Selisih itulah yang akan dikirim bersama setiap
prompt yang akan kamu tulis di session lama.
:::

## Ritme kerja

Kalau digabungkan, sehari bekerja dengan Claude Code terlihat seperti
ini:

1. Mulai session untuk satu tugas. `CLAUDE.md` dan spec dimuat.
2. Buat rencana kalau tugasnya lebih dari beberapa baris
   ([Bab 11](11-plan-mode-and-specs.html)).
3. Implementasi, test, review diff, commit ([Bab 19](19-small-steps.html)).
4. `/clear`.
5. Tugas berikutnya.

Session yang panjang tidak salah, tetapi panjangnya harus karena satu
tugasnya besar, bukan karena beberapa tugas tidak pernah dipisahkan.

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [13a Bekerja paralel](13a-working-in-parallel.html)
- [13b Beberapa terminal, satu repository](13b-several-terminals.html)

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Clear, compact, atau lanjutkan?

`exercises/13/homework/01-situations.txt` menggambarkan enam situasi.
Untuk masing-masing, pilih `/clear`, `/compact` (dengan instruksi apa),
`claude -c` / `/resume`, atau lanjut saja, dan jelaskan alasannya.

### Soal 2 — Serah terima

`exercises/13/homework/02-session-log.txt` adalah log ringkas dari session
panjang yang berjalan salah. Tulis catatan serah terima yang dibutuhkan
session baru. Di bawah 30 baris.

### Soal 3 — Output lebih sedikit

Tulis ulang tiga prompt ini supaya memasukkan lebih sedikit ke context
tanpa kehilangan yang kamu butuhkan:

1. "Run the tests with -v and tell me what you see."
2. "Read all the files in the repository and explain the architecture."
3. "Show me the whole log file."

### Tantangan — Ukur

Di proyekmu sendiri, kerjakan tugas kecil yang sama dua kali: sekali di
akhir session yang panjang, sekali setelah `/clear`. Bandingkan `/usage`
sebelum dan sesudah masing-masing, dan bandingkan diff-nya. Apakah ada
perbedaan kualitas?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13-the-context-window-solutions.html).
