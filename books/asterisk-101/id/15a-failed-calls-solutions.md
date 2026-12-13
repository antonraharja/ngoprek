# 15a. Panggilan gagal — Solusi PR

Coba setiap soal sendiri dulu. Mulai dari ladder-nya. Buka file aslinya hanya
kalau kamu sudah tahu pesan mana yang ingin kamu baca.

## Soal 1 — Apa yang dikatakan telepon?

**Soal.** Baca sebuah panggilan yang berakhir tanpa percakapan.

**Cara berpikir.** Lewati empat baris pertama. Lihat leg kedua, yang berisi
192.168.1.104.

**Solusi yang dikerjakan.**

    192.168.1.104   <-- server  INVITE 104                  11394 INVITE
    192.168.1.104   --> server  480 Temporarily Unavailable 11394 INVITE
    192.168.1.104   <-- server  ACK 104                     11394 ACK
    192.168.1.101   <-- server  200 OK                      27011 INVITE

Jawabannya `480`, dan datang tanpa `180 Ringing`, jadi teleponnya tidak berdering.
Banyak telepon menjawab seperti ini selama "do not disturb" menyala. `DIALSTATUS`
adalah `NOANSWER`. Penelepon mendengar `vm-nobodyavail`: itulah `200 OK` di leg
pertama.

**Kesalahan umum.** Mengatakan kepada penelepon bahwa tidak ada orang di meja.
`NOANSWER` tidak berarti teleponnya berdering.

## Soal 2 — Sebuah penolakan

**Soal.** Temukan alasan kegagalannya, dan buktinya.

**Cara berpikir.** Telepon menjawab `488 Not Acceptable Here`. Itu tentang suara,
jadi lihat SDP di `INVITE` sebelumnya.

**Solusi yang dikerjakan.** Server menawarkan codec ini ke telepon 104:

    m=audio ... RTP/AVP 9 0 8 101

Itu G722, ulaw, dan alaw. Teleponnya tidak menerima satu pun. Izinkan salah satu
dari ketiganya di pengaturan telepon, atau tambahkan codec yang dikenal telepon ke
`allow` di server.

**Kesalahan umum.** Membaca SDP dari leg pertama. Itu tawaran telepon 101, dan
server menerimanya.

## Tantangan — Sebutkan alasannya

**Soal.** Bedakan "ditolak" dari "tidak terhubung".

**Cara berpikir.** Cetak dulu `HANGUPCAUSE` dan buat kedua panggilan. Ditolak
menghasilkan 21. Telepon yang tidak terdaftar menghasilkan 3, seperti di log
halaman 14a.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3155,1,NoOp(Call 102 and say the reason)
    same = n,Dial(PJSIP/102,15)
    same = n,NoOp(${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n,GotoIf($["${HANGUPCAUSE}" = "21"]?declined)
    same = n,GotoIf($["${DIALSTATUS}" = "CHANUNAVAIL"]?offline)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(declined),Playback(im-sorry)
    same = n,Hangup()
    same = n(offline),Playback(extension&vm-isunavail)
    same = n,Hangup()
```

Kasus yang khusus datang lebih dulu, seperti biasa. Kalau teleponmu mengirim `486`
saat kamu menolak, kamu mendengar `vm-nobodyavail`. Server tidak bisa tahu lebih
banyak daripada yang dikatakan telepon.

**Kesalahan umum.** Memeriksa `HANGUPCAUSE` setelah aplikasi lain. Cetak atau pakai
langsung setelah `Dial`.

## Selesai?

`488` berkaitan dengan codec. Halaman berikutnya menunjukkan bagaimana kedua sisi
menyepakatinya: [15b](15b-agreeing-on-a-codec.html).
