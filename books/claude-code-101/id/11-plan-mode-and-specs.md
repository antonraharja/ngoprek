# 11. Plan mode dan spec

Untuk perbaikan satu baris, prompt sudah cukup. Untuk fitur yang
menyentuh beberapa file, saat termurah untuk menemukan kesalahan adalah
sebelum ada kode. Plan mode membuat Claude membaca kode dan menulis
rencana tanpa mengubah file. Spec melakukan hal yang sama untuk seluruh
app: rencana yang kamu sepakati sebelum prompt pertama yang menulis kode.

Bab ini membahas keduanya. Di akhir Bagian 3 kamu menulis spec untuk
Snipbox, dan Bagian 4 membangun app-nya dari spec itu.

## Apa yang dilakukan plan mode

Dalam plan mode, Claude bisa membaca file, mencari di repository, dan
menjalankan perintah read-only. Ia tidak mengedit file. Ia menjelajah,
lalu menyajikan rencana dan menunggu jawabanmu. Perintah shell di luar
kelompok read-only tetap meminta permission (atau, di auto mode, melewati
classifier; lihat [Bab 14](14-permissions-and-settings.html)).

Plan mode adalah salah satu mode permission. Ada empat cara masuk:

- **Shift+Tab** berpindah antar mode selama session. Tekan terus sampai
  baris status di bagian bawah layar menunjukkan plan mode. Di beberapa
  terminal Windows tombolnya Alt+M.
- **Saat start**: `claude --permission-mode plan`.
- **Untuk satu prompt**: `/plan` diikuti tugasnya, misalnya
  `/plan add search to the home page`.
- **Sebagai default untuk satu proyek**: atur `permissions.defaultMode`
  menjadi `"plan"` di settings proyek ([Bab 14](14-permissions-and-settings.html)).

## Rencana untuk pencarian

Misalkan Snipbox sudah menampilkan daftar snippet tetapi belum punya
pencarian. Dalam plan mode:

```text
/plan Add search to the home page: a GET form with field q, matching
title and body case-insensitively. % and _ in q match themselves.
Empty q shows the normal list.
```

Claude membaca `store.go`, `handlers.go`, dan template-nya, lalu menjawab
dengan rencana. Contoh yang dipersingkat:

```text
Plan: search on the home page

1. store.go: add a query parameter to ListSnippets(query string, limit int).
   When query is not empty, add
   WHERE title LIKE ? ESCAPE '\' OR body LIKE ? ESCAPE '\'
   with the pattern "%" + escapeLike(query) + "%".
   SQLite's LIKE is case-insensitive for ASCII only.
2. Add escapeLike(s string) that escapes \, % and _.
3. handlers.go: home reads r.URL.Query().Get("q"), trims it, passes it on.
4. templates/home.html: a form with method="get" and an input named q,
   value set to the current query.
5. store_test.go: tests for a plain match, no match, and "100%"
   not matching "1000".
6. Run go test ./... and go vet ./...
```

Baca rencana itu seperti kamu membaca catatan desain dari rekan kerja:

- **Apakah rencananya melakukan yang kamu minta?** Di sini, ya.
- **Apakah ia memperhatikan sesuatu yang kamu lewatkan?** Langkah 1
  menunjukkan bahwa `LIKE` di SQLite case-insensitive hanya untuk huruf
  ASCII. Pencarian `é` tidak akan menemukan `É`. Itu keputusan untukmu:
  terima, atau minta pendekatan lain.
- **Apakah ia menyentuh sesuatu yang tidak kamu harapkan?** Rencana yang
  mengedit `main.go` untuk fitur pencarian layak dipertanyakan.
- **Apakah ada langkah verifikasi?** Langkah 6.

::: try-this
Mulai session di repository yang kamu kenal baik, pindah ke plan mode,
dan minta rencana untuk perubahan kecil yang pernah kamu kerjakan.
Bandingkan rencananya dengan yang dulu benar-benar kamu lakukan. Di mana
bedanya, dan apakah perbedaan itu salah atau sekadar berbeda?
:::

## Menjawab rencana

Saat rencana siap, Claude bertanya apakah ia boleh lanjut. Pilihannya
antara lain menyetujui dan membiarkan Claude mengedit tanpa bertanya
untuk setiap file, menyetujui dengan persetujuan manual untuk setiap
edit, dan melanjutkan perencanaan. Label persisnya tergantung versimu dan
mode mana yang tersedia untukmu; baca di layar.

Untuk mengubah rencana, pilih melanjutkan perencanaan dan sebutkan apa
yang harus diubah:

```text
Keep the ASCII limitation, but mention it in a comment above
escapeLike. Also add a test for an empty query.
```

Kamu juga bisa mengedit teks rencananya sendiri: tekan **Ctrl+G** untuk
membukanya di editor, ubah, simpan, lalu tutup. Claude melanjutkan dari
versimu.

Untuk keluar dari plan mode tanpa menyetujui, tekan **Esc** dulu, lalu
pindah mode. Menekan Shift+Tab di prompt persetujuan berarti menyetujui
rencananya.

## Kapan membuat rencana

Buat rencana dulu kalau:

- Perubahannya menyentuh lebih dari dua atau tiga file.
- Kamu belum mengenal kodenya dengan baik, atau Claude belum melihatnya
  di session ini.
- Ada pilihan pendekatan (library, perubahan schema, package baru).
- Awal yang salah itu mahal: migrasi database, apa pun yang berkaitan
  dengan keamanan, apa pun yang menghapus data.

Lewati rencana untuk perubahan kecil yang sudah terdefinisi dengan jelas,
ketika prompt-nya sudah menyebutkan semuanya. Rencana untuk "ganti nama
variabel ini" memakan waktu lebih banyak daripada yang dihematnya.

## Spec

Rencana mencakup satu perubahan. **Spec** mencakup seluruh app, atau
sebagian besar darinya: apa yang dilakukannya, apa yang tidak
dilakukannya, teknologinya, aturannya. Untuk proyek baru, spec adalah
file pertama di repository. Claude membacanya di awal setiap tugas, jadi
keputusan yang sudah diambil sekali tetap berlaku.

Spec bukan dokumen panjang. Spec Snipbox sekitar satu halaman. Isinya
bagian-bagian ini:

1. **Tujuan.** Dua atau tiga kalimat.
2. **Pengguna dan cakupan.** Siapa yang memakainya, dan apa yang
   secara eksplisit *di luar* cakupan versi ini.
3. **Perilaku.** Setiap halaman atau endpoint: method, path, apa yang
   dilakukannya, status code.
4. **Data.** Tabel dan kolom, dengan tipe dan batasnya.
5. **Teknologi.** Bahasa, library yang boleh, library yang tidak boleh.
6. **Konfigurasi.** Setiap setting, dan apakah ia punya default.
7. **Kriteria penerimaan.** Daftar pemeriksaan yang menentukan apakah
   versi ini sudah selesai.
8. **Nanti.** Ide-ide yang tidak masuk versi ini, supaya tidak ikut
   menyusup.

Bagian *Nanti* itu penting. Tanpanya, ide bagus yang sekali disebut di
percakapan bisa muncul di kode.

## Kriteria penerimaan

Kriteria penerimaan adalah definisi selesai dari
[Bab 10](10-writing-prompts.html), untuk satu versi utuh. Tulis setiap
kriteria supaya bisa diperiksa dengan satu perintah atau satu tindakan di
browser:

- Lemah: "Pencarian berfungsi."
- Kuat: "`GET /?q=100%25` menampilkan snippet berjudul `100% done` dan
  tidak menampilkan yang berjudul `1000 done`."

- Lemah: "Error ditangani."
- Kuat: "`POST /snippets` dengan judul kosong menjawab 422 dan
  menampilkan form lagi dengan pesan dan isi yang sudah dimasukkan."

- Lemah: "Bisa dikonfigurasi."
- Kuat: "`snipbox` tanpa `-addr` atau `-db` keluar dengan status 2 dan
  mencetak usage."

Banyak kriteria penerimaan langsung menjadi test. Claude bisa mengubah
daftarnya menjadi test `httptest`, dan itu tugas pertama yang bagus di
Bagian 4 ([Bab 18](18-tests.html)).

## Membiarkan Claude mewawancaraimu

Kamu tahu apa yang kamu mau; Claude tahu apa yang biasanya perlu ada di
spec. Biarkan ia bertanya:

```text
I want to build Snipbox, a small web app for saving and sharing text
snippets, in Go with SQLite. Interview me to write spec.md. Ask one
question at a time. Cover purpose, scope, pages and endpoints, data,
technology, configuration, acceptance criteria, and what is out of
scope. Do not suggest values for anything I have not decided; ask.
When we are done, write spec.md and nothing else.
```

Dua kalimat terakhir itu penting. Tanpa "do not suggest values",
wawancaranya berubah menjadi Claude mengusulkan dan kamu menyetujui, dan
akhirnya yang dipakai adalah pilihannya. Tanpa "nothing else", ia bisa
sekalian mulai menulis kode.

Perkirakan lima belas sampai tiga puluh pertanyaan. Jangan ragu menjawab
"tidak di versi ini": jawaban itu masuk ke *Nanti*.

Setelah spec ditulis, baca semuanya. Lalu minta session kedua, yang
dimulai dari awal, untuk mencari celah:

```text
Read @spec.md. List anything that is ambiguous, contradictory or
missing for someone who has to implement it. Do not change the file.
```

Session baru belum melihat wawancaranya, jadi ia membaca spec seperti
yang akan dilakukan implementer: tanpa ingatan tentang apa maksudmu.

## Spec, rencana, prompt

Ketiganya bekerja di ukuran yang berbeda:

| | Mencakup | Disimpan di | Ditulis |
|---|---|---|---|
| Spec | Satu versi | `spec.md` di repository | Sekali, diperbarui saat keputusan berubah |
| Rencana | Satu fitur atau perubahan | Session | Per tugas, di plan mode |
| Prompt | Satu langkah | Session | Setiap kali |

Prompt bisa menunjuk ke spec: "Implement the *Create* section of
@spec.md." Rencananya lalu mengikuti spec, dan kamu me-review rencana itu
terhadap spec.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [11a Membaca plan baris demi baris](11a-a-plan-line-by-line.html)

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Review sebuah rencana

`exercises/11/homework/01-plan.txt` adalah rencana yang ditulis Claude
untuk "let users download a snippet as a file". Temukan tiga masalah di
dalamnya.

### Soal 2 — Kriteria

`exercises/11/homework/02-criteria.txt` berisi enam kriteria penerimaan
yang lemah untuk Snipbox v1. Tulis ulang masing-masing supaya bisa
diperiksa dengan satu perintah atau satu tindakan di browser.

### Soal 3 — Di luar cakupan

Tulis bagian *Nanti* untuk Snipbox v1: minimal lima fitur yang wajar
diharapkan orang dari app snippet dan tidak dimiliki v1. Untuk
masing-masing, satu kalimat tentang kenapa fitur itu menunggu.

### Tantangan — Pencari celah

Jalankan prompt pencari celah dari bab ini pada spec atau dokumen desain
dari pekerjaanmu sendiri (atau pada `exercises/11/homework/04-short-spec.md`).
Berapa banyak celah yang akan menjadi pertanyaan saat implementasi, dan
berapa banyak yang akan menjadi tebakan diam-diam?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](11-plan-mode-and-specs-solutions.html).
