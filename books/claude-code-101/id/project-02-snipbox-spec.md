# Mini-proyek Bagian 3: Spec Snipbox

Sebelum Claude menulis kode Snipbox apa pun, tiga file menentukan apa
yang akan ia tulis: spec, `CLAUDE.md`, dan settings proyek. Proyek ini
menghasilkan ketiganya. Bagian 4 dimulai dari sana.

## Apa yang harus dibuat

Di repository git baru yang masih kosong untuk Snipbox (Bagian 2 sudah
menunjukkan cara membuatnya):

1. **`spec.md`**, ditulis dengan Claude mewawancaraimu
   ([Bab 11](11-plan-mode-and-specs.html)), dengan bagian Purpose, Users
   and scope, Behaviour, Data, Technology, Configuration, Acceptance
   criteria, dan Later. Isinya menggambarkan versi 1:
   - snippet dengan judul, isi, dan waktu dibuat; tanpa akun;
   - halaman depan dengan 50 snippet terbaru dan field pencarian `q`;
   - form untuk membuat snippet, halaman untuk melihatnya, dan tampilan
     raw sebagai teks biasa;
   - health check di `/healthz`;
   - Go dengan `net/http`, `html/template`, dan `embed`, SQLite lewat
     `modernc.org/sqlite`, tidak ada yang lain;
   - flag `-addr` dan `-db`, keduanya wajib, tanpa default.
2. **`CLAUDE.md`**, di bawah 50 baris, yang meng-import spec dan
   menambahkan perintah dan aturan ([Bab 12](12-claude-md-and-memory.html)).
3. **`.claude/settings.json`** dengan permission untuk proyek ini
   ([Bab 14](14-permissions-and-settings.html)).
4. Baris `.gitignore` untuk `.claude/settings.local.json`,
   `CLAUDE.local.md`, dan `*.db`.

Lalu commit keempat file itu. Ini commit pertama Snipbox.

## File

Di `projects/02-snipbox-spec/`:

- `projects/02-snipbox-spec/starter/spec-outline.md`: bagian-bagian spec
  yang masih kosong. Salin ke repository-mu.
- `projects/02-snipbox-spec/starter/prompts.txt`: empat prompt, berurutan.
- `projects/02-snipbox-spec/finished/`: hasil yang dipakai buku ini:
  `spec.md`, `CLAUDE.md`, `prompts.txt`, dan `dot-claude/settings.json`,
  yang masuk ke repository-mu sebagai `.claude/settings.json`. Lihat
  file-file itu setelah kamu menulis punyamu sendiri.

## Langkah

1. Salin `spec-outline.md` ke repository dan mulai session di sana.
2. Jalankan prompt 1. Jawab pertanyaannya. Kalau ada yang belum kamu
   putuskan, katakan, lalu putuskan sekarang atau taruh di Later. Jangan
   biarkan Claude yang memutuskan untukmu.
3. Baca `spec.md` dari awal sampai akhir.
4. `/clear`, lalu jalankan prompt 2 di session yang baru. Perbaiki celah
   yang ditemukannya, dengan mengedit file-nya sendiri atau dengan prompt.
5. Jalankan prompt 3 untuk `CLAUDE.md`. Hapus setiap baris yang
   menyatakan hal yang sudah dinyatakan spec atau kode.
6. Jalankan prompt 4 untuk settings. Setujui pemeriksaan
   `python3 -m json.tool`, atau jalankan sendiri.
7. Tambahkan baris `.gitignore`, review `git status` dan
   `git diff --staged`, lalu commit.

## Petunjuk

- Tulis kriteria penerimaan sebagai request dan hasil. "`GET /?q=100%25`
  menampilkan `100% done` dan tidak menampilkan `1000 done`" bisa menjadi
  test di [Bab 18](18-tests.html). "Pencarian berfungsi" tidak bisa.
- Setiap angka di spec (50 snippet, 100 karakter, 20000 karakter) harus
  angka yang kamu pilih. Kalau wawancaranya mengusulkan sebuah angka,
  periksa apakah kamu setuju.
- Bagian *Later* sama pentingnya dengan bagian lain. Akun, snippet
  privat, penghapusan, pagination, kedaluwarsa, dan highlighting semuanya
  masuk ke sana untuk v1.
- Jaga `CLAUDE.md` tetap pendek. File itu dimuat di setiap session dari
  Bagian 4 sampai 7.

## Yang belum bisa kamu pakai

Belum ada kode, jadi belum ada yang bisa dijalankan. `go mod init` dan
file-file pertama datang di [Bab 15](15-scaffolding.html). File settings
sudah mengizinkan `go build` dan `go test` supaya Bagian 4 dimulai tanpa
prompt untuk keduanya.

## Selesai?

Mulai session baru di repository itu dan tanyakan:

```text
Without reading any other file: what are the required flags of Snipbox,
which libraries may you use, and is deleting a snippet part of v1?
```

Kalau jawabannya benar (`-addr` dan `-db` tanpa default; standard library
dan `modernc.org/sqlite`; tidak, penghapusan ada di Later), berarti
`CLAUDE.md` dan spec sudah dimuat dan isinya sesuai. Lanjutkan ke
[Bab 15](15-scaffolding.html).
