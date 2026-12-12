# 24. Ruang konferensi — Solusi PR

Coba setiap soal sendiri dulu. `confbridge show profile user guest`
menampilkan semua pengaturan sebuah profil, termasuk yang tidak kamu tulis.

## Soal 1 — Baca profilnya

**Soal.** Perkirakan tiga situasi berdasarkan profilnya.

**Cara berpikir.** Cari pengaturan yang berkaitan dengan situasinya, lalu
baca apa yang dikatakannya tentang jenis pengguna *ini*.

**Solusi yang dikerjakan.**

1. Tidak. Dengan `wait_marked=yes`, setiap tamu menunggu sendirian, dengan
   musik, sampai host datang.
2. Sambungan para tamu diputus, karena `end_marked=yes`. Asterisk tidak tahu
   apakah host menutup telepon atau kehilangan koneksi.
3. Tidak ada. Ruang yang terkunci hanya menerima administrator. Host harus
   menekan 2 lagi untuk membukanya.

**Kesalahan umum.** Mengira PIN host hanya melindungi hak-hak host. Siapa pun
yang mengetahuinya bisa memulai rapat kapan saja.

## Soal 2 — Ruang yang merekam

**Soal.** Ruang untuk paling banyak lima orang yang merekam dirinya sendiri.

**Cara berpikir.** Perekaman adalah sifat ruangnya, jadi tempatnya di profil
bridge. Pengumumannya ada sebelum baris `ConfBridge`.

**Solusi yang dikerjakan.**

```ini
; ---- add to confbridge.conf ----
[recorded-room]
type=bridge
max_members=5
record_conference=yes
record_file=/var/spool/asterisk/monitor/training.wav
record_file_timestamp=yes

; ---- copy to extensions.d/hw24-2.conf ----
[services]
exten = 3242,1,Answer()
    same = n,Wait(1)
    same = n,Playback(conf-now-recording)
    same = n,ConfBridge(training,recorded-room,open-user,guest-menu)
    same = n,Hangup()
```

Dengan `record_file_timestamp=yes`, setiap rekaman mendapat waktu di namanya,
dan rekaman baru tidak menimpa yang sebelumnya.

**Kesalahan umum.** Memilih direktori yang tidak boleh ditulisi Asterisk.
Konferensinya berjalan, tapi tidak ada rekaman. Error-nya ada di `messages.log`.

Di banyak negara kamu harus meminta izin sebelum merekam. Dengan memberi tahu
orang-orang, mereka punya kesempatan untuk keluar.

## Tantangan — Undang seseorang

**Soal.** Panggil telepon 103 dan masukkan ke ruang 6105.

**Cara berpikir.** `Originate` perlu tahu siapa yang dipanggil dan apa yang
dilakukan saat panggilan dijawab. Untuk bagian kedua, sebuah aplikasi dengan
argumennya sudah cukup.

**Solusi yang dikerjakan.**

    [services]
    exten = 3243,1,Originate(PJSIP/103,app,ConfBridge,"6105,small-room,open-user,guest-menu",,20)
        same = n,Goto(6105,1)

Baris kedua membawa host masuk ke ruang itu juga.

**Kesalahan umum.** Menulis argumen `ConfBridge` tanpa tanda kutip.
Akibatnya `Originate` menganggap setiap koma sebagai awal argumen berikutnya
untuk dirinya sendiri.

## Selesai?

Soal banyak orang dalam satu panggilan sudah beres. Bab-bab berikutnya
membahas kebalikannya: satu panggilan yang bisa dijawab banyak orang.
Lanjutkan ke [Bab 25](25-ring-groups.html).
