# 15. Scaffolding proyek — Solusi PR

File untuk soal-soal ini ada di `exercises/15/homework/`. Bandingkan
setiap jawaban dengan `spec.md` dan `CLAUDE.md` dari
`projects/02-snipbox-spec/finished/`: kedua file itulah ukurannya, bukan
apa yang terlihat masuk akal.

## Soal 1 — Review sebuah plan

**Soal.** Temukan setidaknya empat tempat di plan
`exercises/15/homework/01-plan.txt` yang tidak mengikuti spec,
`CLAUDE.md`, atau prompt.

**Cara berpikir.** Telusuri plan langkah demi langkah dan bandingkan
setiap langkah dengan tiga dokumen: prompt (apa yang diminta sekarang),
spec (apa yang harus dilakukan app), `CLAUDE.md` (bagaimana proyek
bekerja).

**Solusi yang dikerjakan.** Plan ini punya lebih dari empat masalah:

1. **Dependency kedua.** `github.com/joho/godotenv` tidak diizinkan:
   `CLAUDE.md` hanya mengizinkan standard library dan `modernc.org/sqlite`,
   dan meminta izin sebelum module lain apa pun.
2. **Konfigurasi dari file `.env`.** Spec bilang hanya flag
   command-line. Environment variable tidak pernah disebut.
3. **Nilai default.** `":8080"` dan `"snipbox.db"` adalah default
   karangan. Spec bilang kedua flag wajib, tanpa default, dan exit status
   2 kalau salah satunya kosong. Plan ini sama sekali tidak punya jalur
   keluar.
4. **Schema.** Tidak ada `NOT NULL`, dan `created_at INTEGER` padahal
   bagian Data di spec bilang `created TEXT NOT NULL` dalam UTC
   `YYYY-MM-DD HH:MM:SS`. Tidak ada `IF NOT EXISTS`, jadi start kedua gagal
   dengan "table snippets already exists".
5. **Health check.** Spec bilang `ok` dan newline sebagai `text/plain`,
   bukan JSON.
6. **Halaman depan.** Prompt bilang tanpa template dan tanpa route lain.
7. **CDN.** `CLAUDE.md` melarang memuat apa pun dari CDN, dan spec bilang
   halaman tidak memuat file dari host lain.
8. **Pemeriksaannya.** `go build` saja tidak memeriksa apa yang diminta
   prompt: `go vet`, exit status 2 tanpa flag, dan `/healthz`.

**Kesalahan umum.** Berhenti setelah empat. Dalam review sungguhan,
masalah pertama yang kamu temukan adalah yang paling jelas; detail
schema (6 dan 4) adalah yang memakan waktu nanti, ketika data sudah ada
dalam format yang salah.

**Apa yang dikirim.** Jangan perbaiki plan ini poin per poin. Plan ini
tidak sepakat dengan proyek dalam terlalu banyak hal, yang biasanya
berarti `CLAUDE.md` atau spec tidak dibaca. Tanyakan: "Which files did
you read before writing this plan?" lalu mulai lagi dengan prompt dari
bab.

## Soal 2 — Skeleton bermasalah

**Soal.** Daftar apa yang salah dengan `exercises/15/homework/02-main.go`
dan tulis prompt untuk memperbaikinya.

**Cara berpikir.** Compile, lalu jalankan dengan cara-cara yang dijelaskan
spec: tanpa flag, dengan flag, dan dengan path database yang salah. File
ini bisa di-compile dan `go vet` lolos, jadi masalahnya ada di perilaku,
bukan sintaks.

**Solusi yang dikerjakan.** Menjalankannya tanpa flag apa pun tidak
membuatnya keluar. Ia start:

    2026/12/16 12:05:24 listening on localhost:4000

dan `/healthz` menjawab `ok`. Dengan `-db` kosong, SQLite membuka
database sementara privat yang dihapus ketika koneksi ditutup: server
berjalan, dan setiap snippet yang disimpan akan hilang saat restart
berikutnya, tanpa error di mana pun.

Dengan path yang tidak bisa dibuka (`-db missing/x.db`), ia mencatat error
ke log, tetap start, lalu crash pada request pertama:

    2026/12/16 12:07:41 could not open database: apply schema: unable to open database file (14)
    2026/12/16 12:07:41 listening on localhost:4105
    2026/12/16 12:07:42 http: panic serving 127.0.0.1:36502: runtime error: invalid memory address or nil pointer dereference

Daftarnya:

1. `-addr` punya default (`localhost:4000`). Spec bilang wajib, tanpa
   default.
2. `-db` tidak diperiksa kalau kosong. Kedua flag harus diperiksa, dengan
   usage dicetak ke stderr dan exit status 2.
3. Error dari `OpenStore` hanya di-log, dan program lanjut dengan store
   nil. Program harus berhenti.
4. Teks usage tidak menyebut "(required)".
5. Error dari `ListenAndServe` diabaikan. Kalau port-nya sudah terpakai,
   program keluar diam-diam dengan status 0.
6. `defer store.Close()` tidak ada. Dengan `log.Fatal` di akhir, defer itu
   tetap tidak akan jalan (`log.Fatal` memanggil `os.Exit`, yang melewati
   pemanggilan deferred), jadi yang ini minor; sebutkan, jangan
   diperdebatkan.

Prompt yang memperbaikinya:

```text
main.go does not follow the Configuration section of spec.md:
- -addr has a default; both flags must be required with no default,
  and an empty value prints the usage to stderr and exits with 2.
- An OpenStore error is only logged; the program must stop with the
  error.
- The ListenAndServe error is ignored.
Fix these three in main.go only. Then run go vet ./..., go run . with
no flags (expect exit status 2), and go run . -addr localhost:4000
-db missing/x.db (expect an error and a non-zero exit).
```

Prompt ini menyebut sumber kebenarannya (bagian spec), mendaftar
masalahnya, membatasi perubahan ke satu file, dan menyebutkan cara
memeriksanya.

## Soal 3 — Checklist-mu

**Soal.** Checklist yang dijalankan setelah prompt scaffolding.

**Solusi yang dikerjakan.** Salah satu daftar yang mungkin:

1. `git status --short`: hanya file yang disebut plan. Tidak ada yang di
   luar repository, tidak ada binary, tidak ada file `.db` yang
   di-stage.
2. `go.mod`: path module dan baris `go` sesuai harapan, dan hanya
   dependency yang diizinkan di `require`.
3. `go vet ./...` tidak mencetak apa-apa.
4. `go build ./...` berhasil.
5. Jalankan tanpa flag: usage di stderr, exit status 2.
6. Jalankan dengan flag yang valid: baris log saat start, `curl` ke
   `/healthz` memberi `ok`.
7. Jalankan dengan path `-db` yang salah: error dan exit bukan nol, tanpa
   server.
8. `sqlite3 snipbox.db .schema` (kalau ter-install) cocok dengan bagian
   Data di spec.
9. `git add .` lalu `git diff --staged`: setiap baris dibaca.
10. `grep -rn "http" --include=*.go .` (atau menelusuri kodenya): tidak
    ada URL host lain, tidak ada CDN.

**Kesalahan umum.** Item yang butuh penilaian ("kodenya bersih") bukan
item checklist. Item checklist punya perintah atau satu hal untuk dilihat,
dan hasil lolos atau gagal yang jelas.

## Tantangan — Path yang salah

**Soal.** Jalankan skeleton dengan `-db missing/snipbox.db`.

**Solusi yang dikerjakan.**

```bash
go run . -addr localhost:4000 -db missing/snipbox.db
```

    2026/12/16 12:05:10 apply schema: unable to open database file (14)
    exit status 1

Pesannya berasal dari `OpenStore`, tetapi dari langkah schema, bukan dari
`sql.Open`. `sql.Open` tidak membuat koneksi: ia hanya memeriksa
argumennya dan menyiapkan pool. Statement pertama yang butuh koneksi
adalah `db.Exec(schema)`, dan di situlah SQLite mendapati bahwa
direktorinya tidak ada. `(14)` adalah result code SQLite
`SQLITE_CANTOPEN`. `log.Fatal` di `main` mencetak error dan keluar dengan
status 1.

Perilaku ini bisa diterima untuk v1: program berhenti sebelum melayani
apa pun, dengan pesan yang menyebut masalahnya. Tetapi kata-katanya
("apply schema") menunjuk ke langkah yang salah. Kalau kamu ingin lebih
jelas, perubahannya satu pemanggilan: `db.Ping()` tepat setelah
`sql.Open`, dengan pesannya sendiri ("open database: ..."). Itu prompt
kecil yang masuk akal, dan membiarkannya seperti sekarang juga masuk
akal. Apa pun pilihannya, putuskan sendiri, dan jangan biarkan perubahan
ini ikut masuk diam-diam dalam perubahan yang lebih besar.
