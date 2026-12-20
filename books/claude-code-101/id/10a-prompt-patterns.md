# 10a. Pola prompt

[Bab 10](10-writing-prompts.html) menjelaskan isi satu prompt yang baik.
Setelah beberapa minggu memakai Claude Code, kamu akan melihat bahwa
sebagian besar tugas termasuk salah satu dari beberapa jenis: bug, fitur
baru, bagian kode yang belum dikenal, keputusan, review, atau akhir
session. Setiap jenis punya bentuk prompt yang berhasil, dan bentuk itu
bisa kamu simpan di file lalu pakai lagi.

Halaman ini mengumpulkan tujuh pola. Setiap pola berisi situasi
pemakaiannya, prompt-nya, apa isi balasan yang baik, dan bagaimana pola
itu bisa gagal. Semua prompt ada di `exercises/10/practice/10a-patterns.txt`.

## Setiap pola berakhir dengan pemeriksaan

Dokumentasi Claude Code memberi satu saran di atas yang lain: berikan
Claude sesuatu yang bisa ia jalankan dan hasilnya lulus atau gagal. Itu
bisa berupa test, exit code dari build, linter, script yang membandingkan
output, atau screenshot di samping desain. Tulis perintahnya di
`CLAUDE.md` ([Bab 12](12-claude-md-and-memory.html)) supaya setiap
session mengetahuinya.

Saran kedua adalah sisi lain dari yang pertama: minta bukti, bukan klaim.
"Semua test lulus" di balasan hanyalah sebuah kalimat. Output
`go test ./...` di session adalah bukti. Setiap pola di bawah berakhir
dengan menyebut pemeriksaannya dan meminta hasilnya ditunjukkan.

## 1. Reproduksi, lalu perbaiki

**Kapan:** laporan bug, request yang gagal, hasil yang salah.

Urutannya penting. Perbaikan yang ditulis sebelum bug-nya direproduksi
memperbaiki apa yang *dikira* Claude sebagai bug-nya. Test yang gagal
lebih dulu membuktikan bahwa bug-nya ada dan, setelah diperbaiki, bahwa
bug-nya sudah hilang.

```text
Bug: searching for "  deploy " (with spaces, pasted from a chat) lists
nothing, although a snippet titled "Deploy notes" exists. Searching for
"deploy" works.

1. Write a handler test that reproduces this. Run it and show me that
   it fails.
2. Then fix the cause in the handler. Do not change the test.
3. Run go test ./... and show the output.
```

Balasan yang baik menunjukkan test-nya, run yang gagal, perbaikannya,
dan run yang lulus, dengan urutan itu. Run yang gagal untuk bug ini,
dari salinan Snipbox v1 yang pemangkasan spasi pada `q`-nya dihapus:

```text
--- FAIL: TestSearchIgnoresSurroundingSpaces (0.00s)
    search_spaces_test.go:19: search for "  deploy " did not list "Deploy notes"
FAIL
FAIL	example.com/snipbox	0.004s
FAIL
```

Test-nya adalah `exercises/10/practice/10a-search_spaces_test.go`.
Salin ke module v1 dan test-nya lulus, karena v1 memangkas spasi di
query.

Bagaimana pola ini gagal:

- **Test-nya lulus di run pertama.** Berarti test itu tidak
  mereproduksi bug-nya. Laporannya salah, atau test-nya memeriksa hal
  lain. Berhenti dan cari tahu yang mana sebelum ada yang diperbaiki.
- **Perbaikannya mengubah test.** Prompt-nya melarang itu. Kalau Claude
  menganggap test-nya salah, ia harus mengatakannya dan berhenti.
- **Perbaikannya lebih luas dari penyebabnya.** Memangkas spasi semua
  nilai form di sebuah middleware memang memperbaiki bug ini, tetapi
  juga mengubah perilaku di tempat lain. Minta perubahan terkecil yang
  membuat test-nya lulus.

## 2. Test lebih dulu

**Kapan:** perilaku baru yang hasilnya bisa kamu jelaskan dengan tepat.

Idenya sama untuk fitur: test-nya menggambarkan perilaku, lalu kode
ditulis untuk memenuhinya.

```text
Feature: GET /snippets/{id}/raw sets Content-Disposition so the browser
downloads the snippet as <id>.txt when ?download=1 is given. Without the
parameter nothing changes.

First write the handler tests for both cases and run them; they must
fail. Show me the tests before you write the handler code. Then
implement it and run go test ./... and go vet ./...
```

Jeda setelah test ditulis itu disengaja. Membaca tiga test butuh satu
menit; membacanya setelah kodenya ditulis butuh lebih lama, karena saat
itu kamu juga harus memeriksa apakah test-nya dibentuk agar cocok dengan
kodenya.

Bagaimana pola ini gagal: test yang memeriksa implementasi (sebuah fungsi
dipanggil) alih-alih perilaku (header-nya ada), atau test yang sudah
lulus sebelum kodenya ada karena tidak menguji apa pun.

## 3. Jelajahi, lalu buat plan

**Kapan:** bagian kode yang belum kamu kenal, atau perubahan yang
bentuknya belum terlihat.

```text
I want to add tags to snippets later. Do not change anything now.
Read store.go, handlers.go and the templates, and tell me:
- how a snippet is stored and loaded, and which functions would change
- where the visibility check is and how a new query would get it
- what you would need to decide before writing a plan
Keep the answer under 40 lines.
```

Jalankan di plan mode, atau tulis "do not change anything" seperti di
sini. Baris terakhir menjaga jawabannya cukup pendek untuk dibaca;
balasan penjelajahan cenderung memanjang kalau tidak dibatasi.
Jawabannya adalah bahan untuk plan ([Bab 11](11-plan-mode-and-specs.html)
dan [11a](11a-a-plan-line-by-line.html)), bukan plan itu sendiri.

Bagaimana pola ini gagal: Claude mulai mengusulkan kode. Penjelajahan
hanya berguna kalau ia menjelaskan apa yang sudah ada.

## 4. Pilihan sebelum kode

**Kapan:** ada lebih dari satu pendekatan yang masuk akal dan pilihannya
ada di tanganmu.

```text
Snippets should be able to expire. Give me two or three ways to do it
(for example a column and a filter in every query, a background job
that deletes, both). For each: what changes in the code, what happens to
existing data, what can go wrong. Recommend one and say why. No code.
```

Balasan yang baik membuat biayanya bisa dibandingkan: jumlah file, risiko
terhadap data yang ada, perilaku saat gagal. Minta rekomendasi; kamu
boleh tidak setuju, tetapi balasan tanpa rekomendasi sering menyembunyikan
bahwa pilihan-pilihannya tidak setara.

Bagaimana pola ini gagal: tiga pilihan yang sebenarnya satu pilihan
dengan nama berbeda, atau balasan yang menulis kode untuk ketiganya.

## 5. Wawancara

**Kapan:** kamu tahu kira-kira apa yang kamu mau tetapi belum menentukan
detailnya. [Bab 11](11-plan-mode-and-specs.html) memakainya untuk spec
seluruh app; pola ini juga berlaku untuk satu fitur.

```text
Interview me about snippet expiry until you could write the section of
spec.md for it. One question at a time. Do not propose values for
anything I have not decided. Then write the section to spec.md and
nothing else.
```

Dokumentasi menjelaskan pola yang sama: minta Claude mewawancaraimu
sampai ia bisa menulis spec-nya, lalu tulis ke file. File-nya yang
penting. Session berikutnya, dan prompt berikutnya, membaca keputusan
dari file itu, bukan dari ingatanmu tentang percakapannya.

Bagaimana pola ini gagal: pertanyaan yang sudah membawa jawaban ("Should
the default be 30 days?"). Itu usulan nilai, bukan pertanyaan. Jawab
dengan nilaimu sendiri, atau dengan "tidak ada default".

## 6. Review diff-ku

**Kapan:** sebelum commit, terutama setelah session yang panjang.

```text
Review the uncommitted changes (git diff) as a reviewer who did not
write them. Check: does each change belong to the task "add expiry to
snippets"? Any change to a test that makes it weaker? Any error that is
ignored? Any value that nobody decided? List findings with file and
line. Do not fix anything.
```

Session yang menulis kodenya cenderung setuju dengan kode itu. Session
baru (`/clear`, atau terminal kedua) membaca diff tanpa riwayat itu.
Perintah bawaan `/code-review` juga me-review di subagent terpisah;
[Bab 20](20-reviewing-code.html) membahas keduanya.

Bagaimana pola ini gagal: "do not fix anything" tertinggal, dan review-nya
berubah menjadi putaran perubahan kedua yang tidak di-review siapa pun.

## 7. Catatan serah terima

**Kapan:** context hampir penuh, session sudah melenceng, atau kamu
berhenti untuk hari itu ([Bab 13](13-the-context-window.html)).

```text
Write handoff.md for the next session: the task, what is done (with
commit hashes), what is not done, decisions made and why, open
questions, and the exact command to check the current state. Facts
only; no plans that we did not agree on.
```

Lalu mulai session baru dengan `@handoff.md` dan langkah berikutnya.

Bagaimana pola ini gagal: catatan yang menuliskan niat sebagai hasil
("search is implemented") padahal test-nya tidak pernah dijalankan.
Cocokkan catatannya dengan `git log` sebelum kamu mengandalkannya.

## Screenshot untuk pekerjaan visual

Untuk apa pun yang terlihat, gambar menyampaikan lebih banyak daripada
deskripsi. Tempel screenshot ke prompt dengan Ctrl+V (Cmd+V di iTerm2,
Alt+V di Windows), seret file-nya ke dalam, atau berikan path-nya:

```text
This is the snippet page at 320 px wide. The Delete button overlaps the
title. Fix the CSS so they stack. Change only static/style.css.
Then tell me which widths I should check.
```

Pemeriksaannya di sini adalah screenshot kedua, yang kamu ambil sendiri.
[Bab 23](23-the-interface.html) melakukan ini untuk header Snipbox.

## Effort, bukan kata ajaib

Saran lama tentang prompt menyuruh menambahkan "think step by step" atau
"think hard". Di Claude Code, kata-kata itu teks biasa. Kontrol yang
didokumentasikan untuk seberapa banyak penalaran yang dipakai Claude
adalah tingkat effort: `/effort` dengan `low`, `medium`, `high`, `xhigh`
atau `max`. Naikkan untuk bug yang sulit atau plan yang besar; biarkan
untuk edit rutin. Effort memakai kuota penggunaan, jadi ini setelan yang
diubah dengan sengaja, bukan dibiarkan di tingkat tertinggi.

::: note
Balasan Claude di buku ini adalah contoh yang dipersingkat. Balasanmu akan
memakai kata-kata lain; periksa bagian-bagian yang disebut di setiap pola.
:::

## Menggabungkan pola

Tugas yang lebih besar merangkai pola-pola ini. Masa berlaku snippet,
misalnya: jelajahi (3), pilihan (4), wawancara (5) ke spec.md, plan di
plan mode, lalu untuk setiap langkah test lebih dulu (2), dan review
diff-ku (6) sebelum setiap commit. Catatan serah terima (7) kalau
pekerjaannya lebih dari sehari. Setiap prompt tetap kecil, dan setiap
langkah berakhir dengan pemeriksaan yang bisa kamu lihat.

::: try-this
Salin `exercises/10/practice/10a-patterns.txt` ke proyekmu sendiri dan
ganti detail Snipbox dengan detail proyekmu. Pertahankan baris terakhir
setiap pola, yang menyebut pemeriksaannya.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Pola yang mana

`exercises/10/homework/10a-01-situations.txt` menggambarkan enam
situasi. Untuk masing-masing, sebutkan pola (atau rangkaian pola) yang
akan kamu pakai, dan alasannya.

### Soal 2 — Laporan bug

`exercises/10/homework/10a-02-bug-report.txt` adalah laporan bug dari
pengguna Snipbox. Tulis prompt reproduksi-lalu-perbaiki untuknya.

### Soal 3 — Bukti atau klaim

`exercises/10/homework/10a-03-reply.txt` adalah akhir sebuah balasan dari
Claude. Tandai setiap kalimat sebagai bukti atau klaim, lalu tulis prompt
lanjutan yang mengubah klaim-klaimnya menjadi bukti.

### Tantangan — Polamu sendiri

Cari jenis tugas yang kamu kerjakan setidaknya sekali seminggu dan tidak
tercakup oleh ketujuh pola ini. Tulis prompt-nya lengkap dengan *kapan*,
pemeriksaan, dan dua cara pola itu bisa gagal.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](10a-prompt-patterns-solutions.html).
