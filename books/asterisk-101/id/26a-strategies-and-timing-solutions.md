# 26a. Siapa yang berdering, dan kapan — Solusi PR

Coba dulu setiap soal sendiri. Console dengan `core set verbose 3` dan sebuah jam sudah
cukup untuk memeriksa setiap jawaban.

## Soal 1 — Perkirakan

**Soal.** Kapan penelepon berbicara dengan seseorang?

**Cara berpikir.** Tanyakan untuk setiap strategi: siapa yang berdering lebih dulu? Kalau
A, 20 detik berdering dan 5 detik `retry` terbuang. Siapa yang datang setelah itu?

**Solusi yang dikerjakan.**

1. Setelah sekitar 28 detik: A selama 20, jeda 5, lalu B menjawab setelah 3.
2. Setelah 3 detik. B dan C berdering sejak awal.
3. Tidak pernah, selama A tidak logout. A berdering terus-menerus.
4. Setelah 3 detik. Yang berikutnya setelah A adalah B.

**Kesalahan umum.** Mengira nomor 4 selalu cepat. Untuk penelepon setelah C, giliran A
datang lagi, dan penelepon itu menunggu 28 detik. Dengan `rrmemory`, satu orang yang
tidak ada memakan waktu setiap penelepon ketiga.

## Soal 2 — Pemula dan seorang ahli

**Soal.** Sebuah queue dengan dua pemula, dan seorang ahli yang datang belakangan.

**Cara berpikir.** "Berdering kalau keduanya sedang dalam panggilan" adalah penalty.
"Berdering setelah 40 detik" membutuhkan `Queue` kedua. 40 dan 60 detik menjadi 100.

**Solusi yang dikerjakan.**

```ini
; ---- add to queues.conf ----
[night-team](queue-template)
strategy=rrmemory
timeout=12
retry=3
member=PJSIP/102,0,Office Two
member=PJSIP/103,0,Store
member=PJSIP/104,1,Warehouse

; ---- copy to extensions.d/hw26a-2.conf ----
[services]
exten = 3265,1,Answer()
    same = n,Queue(night-team,,,,40)
    same = n,Set(QUEUE_RAISE_PENALTY=1)
    same = n,Queue(night-team,,,,60,,,,1)
    same = n,NoOp(Queue ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

Pengujian tanpa ada yang menjawab:

    [15:33:43] Called PJSIP/102
    [15:34:05] Called PJSIP/103
    [15:34:20] Called PJSIP/102
    [15:34:23] Nobody picked up in 3000 ms
    [15:34:23] Called PJSIP/103
    [15:34:44] Called PJSIP/104
    [15:34:59] Called PJSIP/102
    [15:35:14] Called PJSIP/103
    [15:35:23] ... NoOp("PJSIP/101-000000c2", "Queue ended with TIMEOUT")

Setelah 40 detik, `Queue` pertama berakhir di tengah dering, dan yang kedua langsung
dimulai. Ia tidak dimulai dengan sang ahli, tapi dengan giliran berikutnya. Sang ahli
berdering 21 detik kemudian.

**Kesalahan umum.** Melupakan posisi di akhir `Queue` kedua. Kalau ada penelepon lain di
queue, yang ini jatuh ke tempat terakhir setelah 40 detik. Dan menambahkan
`autopause=yes`: saat kami mencobanya, ketiga anggota dijeda setelah satu panggilan, sang
ahli bahkan setelah berdering hanya tiga detik.

## Tantangan — Detik yang hilang

**Soal.** Dering penuh dalam 120 detik, dengan dan tanpa pengumuman.

**Cara berpikir.** Tanpa pengumuman, satu percobaan memakan 15 + 5 = 20 detik. Setiap
pengumuman menambah tujuh detik.

**Solusi yang dikerjakan.**

- Dengan 0: 120 / 20 = 6 dering masing-masing 15 detik. Pengukurannya cocok: telepon
  berdering mulai detik 0, 20, 40, 60, 80 dan 100.
- Dengan 45: dering dimulai di detik 0, 27, 47, 74 dan 94. Di detik 114, pengumuman
  ketiga dimulai, dan waktunya habis sebelum pengumuman itu selesai. Jadi 5 dering.

**Kesalahan umum.** Mematikan semua pengumuman karena hal ini. Penelepon yang hanya
mendengar musik selama dua menit lebih cepat menutup telepon. Pilih angka yang lebih
besar, misalnya 90.

## Selesai?

Kamu tahu telepon siapa yang berdering, dan kapan. Berikutnya: orang yang datang, pergi
dan beristirahat, di [26b](26b-members-and-full-queues.html).
