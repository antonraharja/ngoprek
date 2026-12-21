# 26. Queue

Tiga pelanggan menelepon bersamaan dan dua orang menjawab telepon. Pelanggan
ketiga sebaiknya menunggu, mendengar musik, dan mendapat orang pertama yang
bebas. Itulah **queue** (antrean).

## Queue-nya

`exercises/26/queues.conf`:

```ini
[general]
persistentmembers=yes

[queue-template](!)
musicclass=company
timeout=15
retry=5
wrapuptime=5
ringinuse=no
joinempty=yes
leavewhenempty=no
announce-frequency=45
announce-position=yes
announce-holdtime=no

[support](queue-template)
strategy=rrmemory
maxlen=4
member=PJSIP/101,0,Front Desk
member=PJSIP/102,0,Office Two
```

Template `[queue-template]` berisi pengaturan umum:

| Pengaturan | Arti |
|---|---|
| `musicclass` | Musik tunggu dari Bab 23. |
| `timeout=15` | Bunyikan telepon satu orang selama 15 detik, |
| `retry=5` | lalu tunggu 5 detik dan coba orang berikutnya. |
| `wrapuptime=5` | Setelah sebuah panggilan, jangan ganggu orang itu selama 5 detik. |
| `ringinuse=no` | Jangan bunyikan telepon yang sedang dipakai bicara. |
| `joinempty=yes` | Penelepon boleh menunggu walaupun tidak ada siapa-siapa. |
| `announce-frequency=45` | Setiap 45 detik, beri tahu penelepon posisinya. |

`[support]` menampung paling banyak empat penelepon yang menunggu (`maxlen`),
dan punya dua anggota. `strategy` menentukan telepon siapa yang dibunyikan
berikutnya. Tempatnya di queue itu sendiri, bukan di template: Asterisk memakai
baris `strategy` pertama yang ditemukannya, jadi sebuah queue tidak bisa
mengganti milik template-nya.

Strategi yang paling berguna:

| `strategy` | Telepon siapa yang dibunyikan |
|---|---|
| `ringall` | semua orang sekaligus |
| `rrmemory` | satu per satu, dan penelepon berikutnya melanjutkan dari posisi terakhir |
| `leastrecent` | orang yang paling lama tidak mendapat panggilan |
| `fewestcalls` | orang dengan panggilan paling sedikit |
| `linear` | selalu menurut urutan daftar |

`rrmemory` membagi panggilan secara merata. *rr* berarti *round robin*.

## Masuk ke queue

```ini
[services]
; 2100: wait for the support team, five minutes at most.
exten = 2100,1,Answer()
    same = n,Queue(support,,,,300)
    same = n,NoOp(Queue ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

`Queue(name,options,URL,announcement,timeout)`. Argumen kelima adalah waktu
tunggu paling lama, 300 detik. Setelah itu, panggilan berlanjut ke baris
berikutnya, dan `QUEUESTATUS` menyebutkan alasannya:

| `QUEUESTATUS` | Arti |
|---|---|
| `TIMEOUT` | Menunggu terlalu lama. |
| `FULL` | Sudah ada penelepon sebanyak `maxlen`. |
| `JOINEMPTY` | Tidak ada siapa-siapa, dan `joinempty=no`. |
| `LEAVEEMPTY` | Anggota terakhir keluar saat penelepon menunggu. |

Asterisk harus menjalankan `Answer()` dulu. Kalau tidak, penelepon tidak
mendengar musik.

## Masuk dan keluar

Anggota yang ditulis di `queues.conf` selalu ada di queue, juga saat mereka
sedang libur. Lebih baik kalau orang login dan logout dengan teleponnya:

```ini
; *80: this phone joins the queue. *81: it leaves again.
exten = *80,1,Answer()
    same = n,AddQueueMember(support,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loginok)
    same = n,Hangup()

exten = *81,1,Answer()
    same = n,RemoveQueueMember(support,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loggedoff)
    same = n,Hangup()
```

`${CHANNEL(endpoint)}` adalah akun telepon yang sedang menelepon, misalnya
`103`. Jadi `*80` menambahkan persis telepon itu. `persistentmembers=yes`
mengingatnya setelah restart.

## Pasang dan amati

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/26/queues.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/26/extensions.d/queues.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "queue reload all"
sudo asterisk -rx "dialplan reload"
```

Hubungi 2100 dari 103 tanpa menjawab di 101 dan 102:

```bash
sudo asterisk -rx "queue show support"
```

Output:

    support has 2 calls (max 4) in 'rrmemory' strategy (0s holdtime, 0s talktime), ...
       Members:
          Office Two (PJSIP/102) (ringinuse disabled) (Ringing) has taken no calls yet
          Front Desk (PJSIP/101) (ringinuse disabled) (Not in use) has taken no calls yet
       Callers:
          1. PJSIP/103-0000000d (wait: 0:11, prio: 0)
          2. PJSIP/103-0000000f (wait: 0:04, prio: 0)

Kamu melihat para anggota dan apa yang sedang mereka lakukan, serta para
penelepon dengan waktu tunggunya.

| Status | Arti |
|---|---|
| `Not in use` | bebas |
| `Ringing` | sedang berdering |
| `In use` | sedang dalam panggilan |
| `Unavailable` | telepon tidak terhubung |
| `paused` | orangnya sedang istirahat |

::: try-this
Tekan `*80` di 103 dan lihat `queue show support`. Kata `dynamic` muncul di
sebelah anggota baru. Tekan `*81` untuk keluar lagi.
:::

## Istirahat

Orang yang mengambil kopi tidak perlu sampai keluar dari queue.
`PauseQueueMember` dan `UnpauseQueueMember` menghentikan panggilan untuk
sementara dan melanjutkannya lagi. Dari console:

```bash
sudo asterisk -rx "queue pause member PJSIP/102 queue support reason coffee"
sudo asterisk -rx "queue unpause member PJSIP/102 queue support"
```

## Berapa orang yang kamu butuhkan?

`queue show` menghitung sejak restart terakhir: `C` panggilan yang selesai,
`A` yang ditinggalkan penelepon, `holdtime` rata-rata waktu tunggu. Kalau `A`
bertambah, orang-orang menyerah. Entah waktu tunggunya terlalu lama, atau
anggotanya kurang pada jam itu. Database dari Bab 21 memberi tahu pada jam
berapa.

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [26a Siapa yang berdering, dan kapan](26a-strategies-and-timing.html)
- [26b Anggota, istirahat dan queue yang penuh](26b-members-and-full-queues.html)

## PR

::: homework
### Soal 1 — Strategi yang mana?

1. Dua mahasiswa membantu. Rekan yang berpengalaman hanya boleh mendapat
   panggilan kalau keduanya sibuk.
2. Lima orang melakukan pekerjaan yang sama, dan semua orang harus mendapat
   jumlah panggilan yang sama.
3. Tidak ada yang duduk di meja. Siapa pun yang paling dekat dengan telepon
   sebaiknya menjawab.

### Soal 2 — Queue untuk penjualan

`sales` tidak punya anggota tetap dan menolak penelepon kalau tidak ada yang
login. `*82` untuk login, `*83` untuk logout, 3262 masuk ke queue.
`exercises/26/homework/01-sales-queue.conf`.

### Tantangan — Pelanggan penting lebih dulu

Pelanggan yang ada dalam daftar di database (family `vip`, key-nya nomor
telepon) harus masuk ke depan queue. Lihat variabel `QUEUE_PRIO` di manual
`Queue`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](26-queues-solutions.html).
