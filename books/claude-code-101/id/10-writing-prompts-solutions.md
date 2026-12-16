# 10. Menulis prompt — Solusi PR

File solusinya ada di `exercises/10/homework/solutions/`. Untuk setiap
soal ada lebih dari satu prompt yang baik. Bandingkan bagian-bagiannya,
bukan kata-katanya.

## Soal 1 — Cari bagian yang hilang

**Cara berpikir.** Periksa lima bagian untuk setiap prompt dan tanyakan:
kalau prompt ini kuberikan ke rekan kerja baru, pertanyaan apa yang akan
ia ajukan pertama kali?

**Solusi yang dikerjakan.**

| Prompt | Yang hilang |
|---|---|
| 1. make the snippet page nicer | Semua kecuali tujuan yang samar. "Nicer" bukan perilaku. Tidak ada context, batasan, syarat selesai, atau verifikasi |
| 2. Add a delete button | Context (siapa yang boleh menghapus? v1 belum punya akun), batasan, definisi selesai, verifikasi |
| 3. The tests are failing | Context (output-nya), batasan (boleh mengubah test-nya?), definisi selesai |
| 4. Add a /healthz endpoint | Tujuannya jelas dan ada perintah verifikasi, tetapi tidak ada definisi apa yang dikembalikan atau kapan gagal, dan tidak ada test untuknya |
| 5. Moving the database | Context-nya bagus. Tujuannya ("update the code") samar, tidak ada batasan, dan tidak ada definisi selesai |

Prompt 5 kebalikan dari prompt 1: context-nya ada, tugasnya tidak ada.
Keduanya butuh putaran tanya jawab kedua sebelum ada yang bisa mulai.

## Soal 2 — Tulis ulang

**Cara berpikir.** Tulis tujuan sebagai perilaku. Tambahkan batasan yang
melindungi hal yang kamu pedulikan. Akhiri dengan perintahnya.

**Solusi yang dikerjakan.** Lihat
`exercises/10/homework/solutions/02-rewrites.txt`. Dua dari hasil tulis
ulang itu layak dikomentari.

Prompt 2 ternyata bukan perubahan kode. Snipbox v1 tidak punya akun, jadi
tombol hapus berarti siapa pun bisa menghapus apa pun. Menulis prompt yang
tepat membuat masalah ini kelihatan sebelum Claude menulis tombolnya. Ini
sering terjadi: kalau kamu tidak bisa menulis definisi selesai, tugasnya
belum siap.

Prompt 3 punya jalan keluar: "If a test itself looks wrong, stop and tell
me why before changing it." Ini memberi ruang untuk kasus ketika test-nya
sendiri yang menjadi bug, sementara keputusannya tetap di tanganmu.

**Kesalahan umum.**

- Definisi selesai yang tidak bisa diperiksa: "kodenya bersih",
  "jalannya bagus".
- Perintah verifikasi yang tidak mengetes perubahannya. `go build`
  membuktikan bahwa kodenya ter-compile, bukan bahwa pencarian menemukan
  sesuatu.

## Soal 3 — Tebakan

**Cara berpikir.** Baca kodenya baris demi baris dan tandai setiap
literal: string, angka, durasi. Untuk masing-masing, tanyakan apakah
prompt-nya menyebutkan nilai itu.

**Solusi yang dikerjakan.** Lihat
`exercises/10/homework/solutions/03-guesses.txt`. Prompt-nya tidak
menyebutkan satu pun nilainya: dua default, dua timeout, dan cara
melaporkan kegagalan saat start. Tidak menulis `ReadHeaderTimeout` juga
merupakan keputusan, dan keputusan yang umum di server Go hasil generate.
Bagian 6 kembali ke soal ini ([Bab 25](25-stability-scan.html)).

Versi tulis ulangnya membuat kedua flag wajib tanpa default, dan
memindahkan timeout ke tugas terpisah, supaya timeout punya prompt dan
review sendiri.

**Kesalahan umum.**

- Hanya mendaftar default dan melewatkan timeout.
- Menulis ulang prompt dengan nilai tebakanmu sendiri ("use port 8080")
  alih-alih bertanya ke orang yang berwenang memutuskan.

## Tantangan — Bertanya dulu

Sebuah prompt:

```text
I want snippets that expire. Before writing code, interview me about
this feature, one question at a time. When you have the answers, write
them as a short section for spec.md and stop.
```

Pertanyaan yang bisa kamu perkirakan, dalam urutan apa pun:

- Apakah kedaluwarsa itu opsional per snippet, atau setiap snippet pasti
  kedaluwarsa?
- Siapa yang mengaturnya: penulis saat membuat, belakangan saat mengedit,
  atau keduanya?
- Pilihan apa saja: durasi tetap (1 jam, 1 hari, 1 minggu) atau tanggal
  bebas?
- Apakah ada batas maksimum?
- Apa yang terjadi saat kedaluwarsa: dihapus dari database, atau
  disembunyikan dan tetap disimpan? Kalau dihapus, oleh apa (job di
  belakang layar, atau saat dibaca berikutnya)?
- Apa yang dilihat pengunjung untuk snippet yang kedaluwarsa: 404 atau
  "expired"?
- Apakah halaman daftar langsung menyembunyikan snippet yang kedaluwarsa?
- Apakah `/raw` mengikuti aturan yang sama?
- Zona waktu mana yang ditampilkan?

Kalau Claude mengajukan kurang dari lima pertanyaan ini, tidak apa-apa;
yang penting ia bertanya sebelum memutuskan. Kalau ia malah mulai menulis
kode, berarti prompt-nya kurang jelas menyuruhnya berhenti. Perbaikannya:
"Do not write code until I say so".
