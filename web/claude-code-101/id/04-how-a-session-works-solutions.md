# 04. Cara kerja session — Solusi PR

## Soal 1 — Sebutkan tool-nya

**Cara berpikir.** Tanyakan untuk setiap baris: apakah ia hanya melihat,
atau mengubah sesuatu atau menjangkau keluar folder kerja? Melihat
diperbolehkan; mengubah dan menjangkau keluar bertanya dulu.

**Solusi yang dikerjakan.** Juga ada di
`exercises/04/homework/solutions/01-session.txt`.

| Baris | Tool | Bertanya di mode default? |
|---|---|---|
| 1 Read main.go | Baca | Tidak |
| 2 Searched for "ParseFloat" | Cari | Tidak |
| 3 Ran `go test ./...` | Shell | Ya |
| 4 Updated main.go | Ubah | Ya |
| 5 Created README.md | Tulis | Ya |
| 6 Fetched pkg.go.dev | Web | Ya |
| 7 Ran `git status` | Shell | Mungkin tidak: beberapa perintah yang hanya membaca berjalan tanpa bertanya |
| 8 Listed the files | Baca | Tidak |

**Kesalahan umum.** Mengira `go test` tidak berbahaya sehingga tidak
pernah bertanya. Claude Code tidak bisa tahu apa yang dilakukan sebuah
perintah di proyekmu; sebuah test suite bisa menghapus file atau
memanggil server. Perintah tetap bertanya kecuali ada di daftar perintah
yang hanya membaca atau sudah kamu izinkan (Bab 14).

## Soal 2 — Rewind

**Cara berpikir.** Urutannya: ubah, periksa bahwa perubahannya berhasil,
rewind, periksa bahwa perubahannya sudah hilang. Memeriksa di kedua kali
itulah bagian yang sering dilewati orang.

**Solusi yang dikerjakan.**

1. Prompt: "Add Kelvin as a third input unit: `300K` converts to
   Celsius. Update the tests. Run go test."
2. Setujui perubahan file dan eksekusi test-nya. Lalu, di terminalmu
   sendiri:

   ```bash
   go run . 300K
   ```

       26.9C

3. Saat prompt kosong, tekan Esc dua kali, pilih prompt Kelvin, dan
   kembalikan kodenya.
4. Periksa lagi:

   ```bash
   go run . 300K
   ```

       temps: "300K": unit must be C or F
       exit status 1

Ada yang patut diperhatikan di langkah 2: test aslinya menyatakan bahwa
`12K` harus error. Menambahkan Kelvin membuat test itu gagal:

    --- FAIL: TestConvert (0.00s)
        main_test.go:21: convert(12K): want an error

Claude harus mengganti contoh satuan yang salah dengan huruf yang tetap
tidak valid, misalnya `12X`. Kalau Claude malah menghapus pemeriksaan
itu, test-nya tidak lagi menguji bahwa satuan yang salah ditolak. Itu
perubahan yang harus dibaca teliti di diff: test yang dilemahkan supaya
lolos.

## Soal 3 — Shell mode atau prompt

**Cara berpikir.** Keduanya menjalankan perintah yang sama. Bedanya ada
pada siapa yang menjalankan dan apa yang masuk ke percakapan.

**Solusi yang dikerjakan.** Dua mana saja dari ini:

- `!` langsung berjalan, tanpa permintaan izin; "run the tests" membuat
  Claude meminta izin untuk menjalankan perintahnya.
- `!` tidak memakai model untuk memutuskan apa yang dijalankan, jadi
  lebih cepat dan memakai lebih sedikit token.
- Dengan prompt, Claude yang memilih perintahnya (mungkin menambahkan
  `-v`, atau ikut menjalankan `go vet`) dan mengomentari hasilnya.
  Dengan `!` kamu hanya mendapat output-nya.
- Di kedua cara output-nya masuk ke percakapan, jadi prompt berikutnya
  bisa merujuk ke sana.

## Soal 4 — Menyela

**Cara berpikir.** Esc menghentikan langkah berikutnya, bukan langkah
yang sudah lewat.

**Solusi yang dikerjakan.** Prompt untuk mengarahkan ulang:

```text
Stop. Do not use cobra or any other library. Keep the program as it is and
add one flag, -precision, for the number of decimals in the output. Update
the tests and run them.
```

Apa pun yang diubah Claude sebelum kamu menekan Esc tetap berubah. Kalau
ia sudah mengubah `go.mod` atau sebuah file, kamu melihatnya di jawaban
berikutnya atau dengan `git status` nanti. Pakai rewind untuk membuang
perubahan itu, atau minta Claude mengembalikannya.

**Kesalahan umum.** Menekan Esc lalu menganggap tidak ada yang terjadi.
Periksa file-nya, atau lakukan rewind.

## Tantangan — Saat rewind tidak bisa menolong

**Cara berpikir.** Pikirkan apa yang dicatat sebuah checkpoint
(perubahan yang dibuat Claude di session ini, di komputer ini) dan apa
yang tidak.

**Solusi yang dikerjakan.** Tiga mana saja dari ini, beserta alasannya:

1. **Perintah shell menghapus atau menulis ulang file** (`rm`,
   `go mod tidy`, code generator). Checkpoint melacak perubahan file
   oleh Claude, bukan apa yang dilakukan perintah. Commit menyimpan
   file-nya.
2. **Kamu sendiri mengubah file** di editor di antara prompt. Perubahan
   itu bukan perubahan Claude. Commit mencatatnya.
3. **Perubahannya dari minggu lalu**, di session yang sudah lama
   selesai. Riwayat Git mundur sampai commit pertama.
4. **Orang lain butuh versi lama**: rekan kerja, server CI, rollback di
   production. Checkpoint hanya ada di session-mu; commit bisa di-push
   dan dibagikan.
5. **Kamu perlu tahu kenapa sesuatu berubah.** Checkpoint tidak punya
   pesan; commit punya.
