# 29. Panggilan video

Linphone dan banyak telepon lain punya kamera. Asterisk bisa meneruskan
gambarnya. Yang dibutuhkan hanya satu baris konfigurasi, dan ada batasan yang
jelas.

::: note
Konfigurasinya sudah dimuat di server sungguhan. Panggilan dengan kamera
sungguhan belum diuji.
:::

## Aktifkan

Tambahkan codec video ke template `[phone]`. `exercises/29/pjsip.conf` adalah
file utama dari Bab 11 dengan satu baris yang diubah:

    allow=g722,ulaw,alaw,h264,vp8

H.264 dan VP8 adalah dua codec yang dikenal hampir semua telepon video. Yang
dipakai adalah codec pertama yang didukung kedua pihak.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/29/pjsip.conf /etc/asterisk/
sudo asterisk -rx "pjsip reload"
sudo asterisk -rx "pjsip show endpoint 101" | grep ' allow '
```

Output:

     allow                              : (g722|ulaw|alaw|h264|vp8)

::: note
Kalau kamu memakai setelan untuk server di belakang NAT dari Bab 16, jangan
ganti file-mu. Ubah baris `allow` di `pjsip.conf` milikmu sendiri.
:::

Di setelan telepon, aktifkan video dan salah satu dari kedua codec itu. Lalu
hubungi satu telepon dari telepon yang lain, dan nyalakan kameranya.

## Asterisk tidak mengonversi gambar

Asterisk mengonversi suara antar-codec: satu telepon memakai G.722, yang lain
G.711, dan keduanya tetap saling mengerti. Untuk video, Asterisk **tidak**
melakukannya. Asterisk hanya meneruskan paketnya. Jadi:

- Kedua telepon harus mendukung codec video yang **sama**. Kalau tidak,
  panggilan punya suara tapi tidak punya gambar.
- Voicemail, menu suara, dan waktu menunggu di queue tidak punya gambar.
- Jaringan telepon juga tidak punya gambar. Panggilan lewat provider hanya
  berisi suara.

Di SDP (Bab 15) kamu melihat baris `m=` kedua:

    m=audio 17944 RTP/AVP 9 0 101
    m=video 17946 RTP/AVP 96
    a=rtpmap:96 H264/90000

Kalau jawabannya berisi `m=video 0`, pihak lain menolak videonya.

## Apa yang dijawab server

Sebuah program uji mengirim panggilan dengan berbagai tawaran video ke server. Bagian ini bisa diuji tanpa kamera:

| Yang ditawarkan telepon | `allow` di server | Jawaban |
|---|---|---|
| H.264 | `g722,ulaw,alaw` | `m=video 0`: tanpa video |
| H.264 | dengan `h264,vp8` | `m=video 10142`, H.264 |
| VP8 | dengan `h264,vp8` | `m=video 10178`, VP8 |
| VP9 | dengan `h264,vp8` | `m=video 0`: tanpa video |
| VP8, lalu H.264 | dengan `h264,vp8` | `m=video 10196`, H.264 dulu, lalu VP8 |

Di kelima kasus itu panggilannya sendiri berfungsi, dengan suara. Karena itu gambar yang hilang tidak pernah muncul di
log sebagai error. Kamu hanya melihatnya di SDP. Jawaban lengkap untuk video:

    m=video 10142 RTP/AVP 96
    a=rtpmap:96 H264/90000
    a=fmtp:96 packetization-mode=1;profile-level-id=42801F

Baris terakhir menjelaskan **profile** H.264, sekumpulan fitur yang harus dikenal oleh decoder. Dua telepon bisa
sama-sama mendukung H.264 dan tetap tidak menampilkan gambar, karena yang satu mengirim profile yang tidak dikenal
yang lain. VP8 tidak punya profile seperti itu. Kalau H.264 bermasalah di antara dua merek, coba VP8 saja di kedua
telepon.

Ingat bahwa ada dua leg, masing-masing dengan SDP-nya sendiri. 101 bisa sepakat memakai H.264 dengan server, dan 102
memakai VP8. Kedua jawaban terlihat benar, dan tidak ada gambar, karena tidak ada yang mengonversi. Bandingkan bagian
`m=video` dari **kedua** leg.

## Berapa besar kebutuhannya?

| | Laju data di setiap arah |
|---|---|
| Panggilan suara dengan G.711 | sekitar 90 kbit/s |
| Panggilan video kecil | sekitar 500 kbit/s |
| Panggilan video besar (720p) | sekitar 1500 kbit/s |

Suara dan gambar dari setiap panggilan melewati server, sekali masuk dan
sekali keluar untuk setiap telepon. Lewat Wi-Fi dengan sinyal lemah, gambarnya
macet lebih dulu, sedangkan suaranya tetap berjalan.

Video juga memakai lebih banyak port: empat per leg, bukan dua. Kalau kamu
memakai banyak panggilan video, perbesar rentang di `rtp.conf`, dan juga
rentang di firewall.

## Pintu depan

Penerapan yang paling berguna di kantor adalah interkom pintu dengan kamera.
Perangkat ini adalah telepon SIP dengan satu tombol. Beri akun dan context
yang hanya bisa menelepon meja depan, seperti telepon lobi di Bab 12. Saat
tamu menekan tombolnya, telepon di meja depan berdering dan menampilkan
gambarnya. Banyak interkom pintu membuka pintu saat tombol tertentu ditekan
selama panggilan.

## Konferensi dengan video

ConfBridge bisa menampilkan video dengan dua cara, lewat setelan `video_mode`
di profil bridge:

- `follow_talker`: semua orang melihat orang yang sedang berbicara.
- `sfu`: semua orang menerima gambar dari semua peserta lain dan telepon yang
  mengatur tampilannya. Ini membutuhkan telepon yang mampu melakukannya,
  misalnya browser dengan WebRTC, dan bandwidth yang jauh lebih besar.

Untuk rapat dengan banyak kamera, program terpisah seperti Jitsi Meet adalah
alat yang lebih cocok. Asterisk adalah sistem telepon.

::: try-this
Jalankan `pjsip set logger on` di console. Hubungi 86 satu kali dengan video
dimatikan di telepon dan satu kali dengan video dinyalakan. Temukan baris
`m=video` milik telepon dan milik server di kedua panggilan. Nomor port apa yang
kamu lihat? (`pjsip show channelstats` tidak membantu di sini: perintah itu hanya
menampilkan suaranya.)
:::

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Apakah cukup?

Koneksi internetmu punya kecepatan upload 10 Mbit/s. Tiga rekan kerja bekerja
dari rumah dan melakukan panggilan video besar dengan tiga orang di kantor
pada waktu yang sama. Berapa besar data yang harus dilewatkan koneksi kantor
di setiap arah?

### Soal 2 — Ada suara, tidak ada gambar

Dua telepon melakukan panggilan dengan suara tapi tanpa gambar. Tulis daftar
tempat yang akan kamu periksa, secara berurutan, dengan perintah untuk
masing-masing.

### Tantangan — Interkom pintu

Tulis akun dan context untuk interkom pintu: perangkat ini hanya bisa
menelepon 5501, dan tidak ada yang bisa meneleponnya kecuali meja depan.
:::

Lanjutkan dengan [proyek Bagian 6](project-05-support-desk.html).
