# Mini-proyek Bagian 4: Snipbox v1

Proyek ini membangun Snipbox v1 dari spec, dari module kosong sampai
fitur pencarian yang sudah di-merge, dalam langkah-langkah kecil yang
di-commit. Bab-bab di Bagian 4 sudah menjalani setiap langkah sekali. Di
sini kamu mengerjakan semuanya dalam satu repository, dengan
pertimbanganmu sendiri di setiap review.

## Apa yang dibuat

App yang dijelaskan di `spec.md` dari proyek Bagian 3:

- `GET /`: 50 snippet terbaru, dengan pencarian (`q`).
- `GET /snippets/new` dan `POST /snippets`: membuat snippet, dengan
  validasi (422 dengan form dan pesan) dan 303 ke snippet baru.
- `GET /snippets/{id}`: snippet-nya, dengan HTML di-escape; 404 untuk id
  yang buruk.
- `GET /snippets/{id}/raw`: body sebagai `text/plain`.
- `GET /healthz`.
- Flag `-addr` dan `-db` yang wajib, tanpa default.
- Test store dan handler.

Hasilnya harus lolos setiap acceptance criterion di spec.

## File

Di `projects/03-snipbox-v1/`:

- [`prompts.txt`](../projects/03-snipbox-v1/prompts.txt): prompt-prompt
  secara berurutan, sepuluh langkah, dengan perintah yang kamu jalankan
  sendiri ditandai `(you)`. Pakai sebagai titik awal; kata-katamu sendiri
  juga boleh.
- `starter/`: file dari proyek Bagian 2 dan Bagian 3 (`spec.md`,
  `CLAUDE.md`, `dot-claude/settings.json`, `dot-gitignore`), dengan
  [`readme.md`](../projects/03-snipbox-v1/starter/readme.md) yang
  menjelaskan cara menyiapkan repository dari file-file itu. Kalau kamu
  sudah mengerjakan proyek-proyek tersebut, pakai repository-mu sendiri.
- `finished/`: Snipbox v1 referensi, dengan `CLAUDE.md`, `spec.md`, dan
  [`readme.md`](../projects/03-snipbox-v1/finished/readme.md)-nya.
  `CLAUDE.md` di sana punya susunan seperti setelah bagian ini (dengan
  `app.go`) dan aturan untuk subject commit. Folder `finished/` bukan
  repository Git; riwayat di [Bab 19](19-small-steps.html) menunjukkan
  bagaimana ia dibangun.

## Langkah

Sepuluh langkah di `prompts.txt`:

1. Module-nya (sendiri).
2. Skeleton, di plan mode ([Bab 15](15-scaffolding.html)).
3. Store untuk snippet.
4. Handler dan template.
5. Stylesheet ([Bab 16](16-first-feature.html) untuk 3 sampai 5).
6. Test untuk yang sudah ada ([Bab 18](18-tests.html)).
7. Tampilan raw, dengan test lebih dulu.
8. Pencarian di store, di sebuah branch ([Bab 19](19-small-steps.html)).
9. Pencarian di halaman depan, lalu merge.
10. Pemeriksaan acceptance terhadap spec.

Setelah setiap langkah: `go vet ./...`, `go test ./...` (mulai langkah
6), pemeriksaan yang disebut prompt, `git diff`, setiap baris dibaca,
satu commit. `/clear` di antara langkah yang tidak saling melanjutkan.

## Aturan proyek ini

- **Satu commit per langkah.** Kalau sebuah langkah butuh perbaikan,
  perbaikannya masuk ke commit yang sama sebelum kamu commit, atau ke
  commit tersendiri sesudahnya dengan pesannya sendiri. Bukan ke langkah
  berikutnya.
- **Tidak ada yang melebihi spec.** Kalau Claude menambahkan fitur yang
  tidak ada di `spec.md` (baris "latest", jumlah snippet, syntax
  highlighting), hapus di langkah yang sama. Kalau menurutmu fitur itu
  layak ada, ubah spec-nya dulu, di commit tersendiri.
- **Bug mendapat test.** Apa pun yang salah selama proyek dan bisa
  ditangkap test, mendapatkan test itu, ditulis lebih dulu
  ([Bab 17](17-running-and-debugging.html),
  [Bab 18](18-tests.html)).
- **Spec yang menang.** Kalau kode dan spec tidak sepakat, putuskan mana
  yang salah. Perbaiki kodenya, atau ubah spec di commit tersendiri.
  Jangan biarkan keduanya tidak sepakat.

## Petunjuk

- Mulai setiap langkah dengan `git status`. Tree yang bersih adalah
  satu-satunya cara mendapat diff yang hanya berisi langkah itu.
- Kalau plan mengusulkan file atau dependency yang tidak ada di
  `CLAUDE.md`, tanyakan alasannya sebelum menyetujui.
- Langkah 10 adalah prompt yang hanya membaca dan menjalankan. Perkirakan
  ia akan melaporkan setidaknya satu criterion tanpa test otomatis.
  Referensinya punya satu: criterion 8, batas panjang body, hanya
  diperiksa dengan tangan ([Bab 18](18-tests.html), Soal 1, punya
  test-nya). Putuskan apakah akan menambahkannya; referensinya
  membiarkannya sebagai PR.
- Kalau session-nya jadi panjang, commit yang sudah berjalan, tulis
  beberapa baris tentang apa berikutnya, `/clear`, dan lanjutkan dari
  catatan itu.

## Yang belum bisa kamu pakai

Belum ada akun, snippet privat, penghapusan, atau pagination: semuanya
ada di bagian *Later* di spec dan datang di Bagian 5. Belum ada security
header, rate limit, atau structured logging: Bagian 6. Package `log`
sudah cukup untuk v1.

## Selesai?

Periksa hasilnya terhadap referensi, perilaku lebih dulu:

```bash
go vet ./...
go test -race ./...         # or go test ./... without a C compiler
git log --oneline --graph
```

Lalu jalankan server dan telusuri acceptance criteria di spec sendiri,
dengan `curl` dan browser. Setiap criterion harus terpenuhi. Riwayatmu
seharusnya terbaca seperti yang ada di [Bab 19](19-small-steps.html):
segelintir commit, masing-masing dengan satu tujuan, dan branch pencarian
yang di-merge di akhir. Kodemu tidak akan identik dengan `finished/`;
perilakunya yang harus sama.

Lanjutkan ke [Bab 20](20-reviewing-code.html), yang mulai me-review kode
yang sudah kamu punya.
