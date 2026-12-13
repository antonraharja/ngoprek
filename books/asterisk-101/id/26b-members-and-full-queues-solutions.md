# 26b. Anggota, istirahat dan queue yang penuh — Solusi PR

Coba dulu setiap soal sendiri. `queue show helpdesk` menunjukkan keadaan sekarang,
`queue_log` yang sudah lewat.

## Soal 1 — Baca buku hariannya

**Soal.** Ceritakan isi 18 baris.

**Cara berpikir.** Urutkan menurut kolom kedua, bukan menurut waktu. Setiap `ENTERQUEUE`
adalah satu penelepon. `NONE` di kolom ini berarti barisnya milik seorang anggota, bukan
milik sebuah panggilan.

**Solusi yang dikerjakan.** Lima penelepon:

1. `...966.396`: 102 (Office Two) berdering 15 detik tanpa dijawab. Toko sedang minum
   kopi. Penelepon menyerah setelah 20 detik.
2. `...994.401`: toko sudah kembali, menjawab setelah 4 detik dan berbicara selama 31.
3. `...034.404`: Office Two menjawab setelah 4 detik dan berbicara selama 11.
4. `...036.406`: datang dua detik kemudian, sebagai yang kedua di antrean, dan menyerah
   setelah 9 detik. Pada akhirnya ia yang pertama.
5. `...070.410`: di Office Two, `RINGNOANSWER` dengan 0 milidetik: teleponnya langsung
   menolak karena sibuk. Toko berdering 5,5 detik, lalu penelepon menutup telepon.

Dua dari lima berbicara dengan seseorang.

**Kesalahan umum.** Menghitung dua baris `CONNECT` dan `COMPLETEAGENT` sebagai dua
penelepon. Dan menyalahkan Office Two untuk penelepon pertama. 102 memang berdering, tapi
masalah sebenarnya adalah istirahat di toko: hanya satu anggota yang tersisa.

## Soal 2 — Ketua tim

**Soal.** Tiga angka tentang queue, diucapkan dan ditulis ke log.

**Cara berpikir.** `core show function QUEUE_MEMBER` menampilkan pilihannya: `count` untuk
semua anggota, `free` untuk yang bisa menerima panggilan sekarang.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3266,1,Answer()
    same = n,Wait(1)
    same = n,Set(LOGGED=${QUEUE_MEMBER(helpdesk,count)})
    same = n,Set(FREE=${QUEUE_MEMBER(helpdesk,free)})
    same = n,Set(WAITING=${QUEUE_WAITING_COUNT(helpdesk)})
    same = n,Log(NOTICE,helpdesk: ${LOGGED} logged in, ${FREE} free, ${WAITING} waiting)
    same = n,SayNumber(${LOGGED})
    same = n,Wait(1)
    same = n,SayNumber(${FREE})
    same = n,Wait(1)
    same = n,SayNumber(${WAITING})
    same = n,Hangup()
```

Kami menghubunginya dari 103, dengan tiga penelepon di queue dan 102 sedang berdering:

    NOTICE[4772][C-00000052] Ext. 3266: helpdesk: 2 logged in, 0 free, 3 waiting

**Kesalahan umum.** Heran melihat `0 free`. Kalau kamu menekan 3266 dari telepon seorang
anggota, anggota itu sedang dalam panggilan, yaitu dengan server.

## Tantangan — Lampu dimatikan

**Soal.** Keluarkan semua orang.

**Cara berpikir.** Sebuah daftar dengan koma dan sebuah loop: fungsi `SHIFT` memberikan
elemen pertama dan menghapusnya dari daftar. Kalau daftarnya kosong, loop-nya berakhir.

**Solusi yang dikerjakan.**

```ini
exten = 3267,1,Answer()
    same = n,Wait(1)
    same = n,Set(LIST=${QUEUE_MEMBER_LIST(helpdesk)})
    same = n(next),GotoIf($["${LIST}" = ""]?done)
    same = n,Set(MEMBER=${SHIFT(LIST)})
    same = n,RemoveQueueMember(helpdesk,${MEMBER})
    same = n,Log(NOTICE,${MEMBER} logged out of helpdesk by ${CALLERID(num)})
    same = n,Goto(next)
    same = n(done),Playback(agent-loggedoff)
    same = n,Hangup()
```

**Kesalahan umum.** Mencobanya dengan `support`. Anggotanya ditulis di `queues.conf`, dan
`RemoveQueueMember` menolak: `is not a dynamic member`. Dan pikirkan siapa yang boleh
menekan nomor ini: `[services]` terbuka untuk setiap telepon di kantor dan toko.

## Selesai?

Queue-mu tahu siapa yang ada. Untuk mengarahkan penelepon ke sana, kamu membutuhkan menu:
[Bab 27](27-voice-menu.html).
