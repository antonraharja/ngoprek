# 16. Tidak ada suara

Telepon berdering, seseorang menjawab, dan tidak ada yang mendengar apa-apa.
Atau hanya satu sisi yang mendengar sisi lainnya. Penyebabnya hampir selalu
sama: suara dikirim ke alamat yang tidak bisa menerimanya.

## Apa yang dijanjikan SDP

Di Bab 15, setiap sisi menulis di SDP-nya ke mana ia ingin menerima suara. Di
dalam satu jaringan cara itu berhasil, karena setiap perangkat bisa mencapai
semua perangkat lain. Cara itu gagal kalau di antaranya ada router yang
melakukan **NAT** (network address translation).

Sebuah rumah punya banyak perangkat dan satu alamat publik. Di dalam rumah,
perangkat-perangkat itu punya alamat privat seperti 10.0.0.5. Saat sebuah paket
keluar, router mengganti alamat privat dengan alamat publiknya dan mengingat
siapa pengirimnya, supaya jawabannya bisa kembali.

Router mengubah bagian *luar* paket. Teks di dalamnya tidak diubah.
`exercises/16/sdp-outside-phone.txt` berasal dari sebuah telepon di rumah:

    Via: SIP/2.0/UDP 10.0.0.5:5060;branch=z9hG4bK-1f2a;rport
    Contact: <sip:102@10.0.0.5:5060>
    Content-Type: application/sdp

    v=0
    o=- 3921 3921 IN IP4 10.0.0.5
    s=call
    c=IN IP4 10.0.0.5
    t=0 0
    m=audio 7078 RTP/AVP 9 0 8 101
    a=rtpmap:9 G722/8000
    a=rtpmap:0 PCMU/8000
    a=rtpmap:8 PCMA/8000
    a=rtpmap:101 telephone-event/8000
    a=sendrecv

Paketnya datang dari 198.51.100.7. SDP-nya berkata: kirim suara ke 10.0.0.5.
Alamat itu privat. Dari kantor, alamat itu tidak menuju ke mana-mana.

```flowchart
N a oval 0 0 Telepon di rumah|10.0.0.5
N b action 0 1 Router di rumah|198.51.100.7
N c action 0 2 Router kantor|203.0.113.10
N d oval 0 3 Asterisk|192.168.1.12
E a b route=down
E b c route=down
E c d route=down
```

Kedua sisi bisa punya masalah ini. Selesaikan satu per satu.

## Telepon berada di belakang NAT

Tiga baris di template `[phone]` menyelesaikannya. Kamu sudah memilikinya sejak
Bab 11:

- `rtp_symmetric=yes`: kirim suara ke alamat *asal datangnya* suara telepon
  itu, bukan ke alamat yang ada di SDP.
- `force_rport=yes`: kirim jawaban SIP kembali ke tempat asal request-nya.
- `rewrite_contact=yes`: saat telepon registrasi, simpan alamat yang
  sebenarnya, bukan alamat di `Contact`.

Singkatnya: percayai paketnya, bukan teks di dalamnya. Di dalam kantor,
baris-baris ini tidak merugikan.

Lalu `direct_media=no` membuat Asterisk tetap berada di tengah. Dua telepon di
dua rumah yang berbeda tidak bisa saling mengirim suara secara langsung.

## Server berada di belakang NAT

Kalau server-mu punya alamat privat, dan telepon atau provider ada di luar,
maka SDP *milikmu* berisi 192.168.1.12, yang tidak berguna bagi mereka.
Asterisk harus menulis alamat publik router-mu, tapi hanya untuk yang berada di
luar. `exercises/16/pjsip.conf`:

```ini
[transport-udp]
type=transport
protocol=udp
bind=0.0.0.0:5060

; Addresses in this network are inside the office: talk to them directly.
local_net=192.168.1.0/24

; For everyone else, write this address into SIP messages and SDP.
external_signaling_address=203.0.113.10
external_media_address=203.0.113.10
```

- `local_net`: alamat yang berada di dalam. Pakai satu baris untuk setiap
  jaringan.
- `external_signaling_address` dan `external_media_address`: apa yang ditulis
  di pesan untuk semua yang lain.

Perubahan pada transport membutuhkan restart Asterisk. Reload tidak cukup.

Router juga harus meneruskan paket yang masuk ke server. Di halaman
pengaturannya, ini disebut **port forwarding**:

| Port | Protokol | Ke |
|---|---|---|
| 5060 | UDP | 192.168.1.12 |
| 10000 sampai 10200 | UDP | 192.168.1.12 |

::: warn
Jangan teruskan port-port ini sebelum kamu membaca Bagian 7. Dalam hitungan jam
setelah port 5060 dibuka ke internet, akan ada program yang mencoba-coba
password di server-mu.
:::

## Port untuk suara

Setiap leg panggilan memakai dua port UDP, satu port genap untuk RTP dan port
berikutnya untuk statistik (RTCP). `exercises/16/rtp.conf` menentukan
rentangnya:

```ini
[general]
rtpstart=10000
rtpend=10200
```

201 port cukup untuk sekitar 100 leg, atau 50 panggilan. Rentang di `rtp.conf`,
di firewall dan di router harus sama. Kalau berbeda, *sebagian* panggilan tidak
bersuara, tergantung port yang didapatnya. Masalah seperti itu sulit dicari,
jadi catat rentangnya di rencana kantormu.

Pasang:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/16/rtp.conf /etc/asterisk/
sudo systemctl restart asterisk
```

## Lihat suaranya

Input:

```text
rtp set debug on
```

mencetak satu baris untuk setiap paket, sekitar 100 per detik untuk setiap
panggilan:

    Sent RTP packet to      192.168.1.101:17944 (type 09, seq 017291, ts 000160, len 000160)
    Got  RTP packet from    192.168.1.101:17944 (type 09, seq 021190, ts 000320, len 000160)

Matikan dengan `rtp set debug off`. Lalu ajukan dua pertanyaan:

1. Apakah ada baris dengan `Got`? Kalau tidak, suara dari telepon tidak sampai
   ke kita.
2. Apakah alamat setelah `Sent` bisa dipakai telepon untuk menerima suara?
   Kalau tidak, kita mengirimnya ke tempat yang salah.

Untuk ringkasan selama panggilan, pakai `pjsip show channelstats`. Perintah itu
menampilkan jumlah paket di setiap arah, berapa yang hilang, dan codec-nya.

## Mencari penyebabnya

```flowchart
N a oval 0 0 Tidak ada suara
N b decision 1 0 Tes echo 86|berhasil?
N c decision 2 0 "Got RTP"|muncul?
N d action 2 1 Firewall, router atau|mikrofon telepon
N e action 3 0 Alamat setelah "Sent"|salah: pengaturan NAT
N f action 1 1 Masalahnya di telepon|yang lain: uji telepon itu
E a b
E b f label=ya
E b c label=tidak
E c d label=tidak
E c e label=ya
```

| Yang dikatakan orang | Penyebab yang paling mungkin |
|---|---|
| Kedua sisi tidak mendengar apa-apa | Kedua arah diblokir: port RTP di firewall atau router. |
| Kantor mendengar telepon di rumah, tapi tidak sebaliknya | Asterisk mengirim ke alamat privat: `rtp_symmetric`. |
| Telepon di rumah mendengar kantor, tapi tidak sebaliknya | Telepon mengirim ke alamat privat kita: `external_media_address`. |
| Suara berhenti setelah sekitar 30 detik dan panggilan berakhir | `ACK` tidak sampai. Periksa `external_signaling_address`. |
| Suara terputus-putus atau terdengar seperti robot | Ada paket yang hilang. Wi-Fi atau koneksi internet yang penuh. Lihat `pjsip show channelstats`. |

## Matikan "SIP ALG"

Banyak router rumah mencoba membantu dengan mengubah pesan SIP yang lewat.
Fungsi ini disebut **SIP ALG**. Sering kali keadaan justru jadi lebih buruk:
panggilan tanpa suara, atau telepon yang bisa menelepon tapi tidak bisa
dihubungi. Kalau pengaturan NAT sudah benar dan tetap tidak berhasil, cari opsi
ini di router dan matikan.

::: try-this
Hubungi 86 dan jalankan `pjsip show channelstats` dua kali, dengan jeda
beberapa detik. Bertambah berapa jumlah paket yang dikirim dan diterima? Dengan
20 milidetik suara di setiap paket, seharusnya berapa paket per detik?
:::

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [16a Tiga panggilan melalui router](16a-three-nat-cases.html)

## PR

Bab ini tidak punya halaman solusi. Jawabannya bisa diperiksa di server-mu
sendiri.

::: homework
### Soal 1 — Baca sebuah SDP

Lihat `exercises/16/sdp-outside-phone.txt`. Ke alamat dan port mana telepon itu
ingin suaranya dikirim? Ke alamat mana Asterisk akan mengirimnya dengan
`rtp_symmetric=yes`, dan kenapa bukan ke alamat yang sama?

### Soal 2 — Berapa port?

Sebuah kantor memperkirakan ada 80 panggilan bersamaan, semuanya dengan dua
leg. Setiap leg membutuhkan dua port. `rtpend` berapa yang kamu butuhkan dengan
`rtpstart=10000`?

### Tantangan — Sengaja tanpa suara

Blokir port RTP di server latihanmu dan hubungi 86:

    sudo iptables -I INPUT -p udp --dport 10000:10200 -j DROP

Arah mana yang tidak bersuara? Apa yang ditampilkan `rtp set debug on`? Hapus
lagi aturannya dengan `-D` sebagai pengganti `-I`.
:::

Lanjutkan ke [proyek Bagian 4](project-03-broken-office.html).
