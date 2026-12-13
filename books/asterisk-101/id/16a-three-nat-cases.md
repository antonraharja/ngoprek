# 16a. Tiga panggilan melalui router

Bab 16 menjelaskan apa yang dilakukan NAT terhadap SDP. Halaman ini membahas tiga
panggilan, masing-masing dulu dengan pengaturan yang salah lalu dengan yang benar,
supaya kamu bisa mengenali gambarannya di server-mu sendiri.

Keluarannya berasal dari jaringan percobaan dengan alamat-alamat dari Bab 16.
Telepon menghubungi 86, tes echo, dan setelah lima detik kita hitung paketnya.

## Tiga hal yang dilihat

| Pertanyaan | Perintah | Yang dilihat |
|---|---|---|
| Menurut server, di mana teleponnya? | `pjsip show contacts` | alamat setelah `@` |
| Apa yang dijanjikan server? | log SIP, pesan `200 OK` | `Contact:` dan `c=` |
| Ke mana suara sebenarnya pergi? | `rtp set debug on` | alamat setelah `Sent` dan `Got` |

Tulis ketiga jawabannya berdampingan. Di panggilan yang sehat, setiap alamat bisa
dijangkau oleh sisi yang lain.

## Kasus 1: teleponnya di rumah

Server ada di internet dengan alamat publiknya sendiri, 203.0.113.50. Hanya
telepon yang berada di belakang router. Ketiga baris di template dimatikan:

```ini
rtp_symmetric=no
force_rport=no
rewrite_contact=no
```

    Contact:  102/sip:102@10.0.0.5:5060        Unavail

    Sent RTP packet to      10.0.0.5:20028
    Got  RTP packet from    198.51.100.7:48527

    Sent 246, Got 246

Kedua penghitung bertambah. `pjsip show channelstats` terlihat sempurna, tanpa
paket yang hilang. Dan telepon tidak mendengar apa-apa: dari 246 paket itu, tidak
satu pun sampai ke sana. Server mengirimnya ke 10.0.0.5, alamat dari SDP.

::: warn
`Sent` berarti "diserahkan ke jaringan", bukan "sudah sampai". Asterisk tidak
menyadari kalau sebuah paket hilang di jalan keluar. Baca alamatnya, bukan
jumlahnya.
:::

Baris dengan `Contact` menunjukkan masalah kedua. Alamatnya privat, jadi
pemeriksaan dengan `OPTIONS` tidak mendapat jawaban: `Unavail`. Panggilan *ke* 102
gagal dengan `CHANUNAVAIL`. Telepon itu bisa menelepon, tapi tidak ada yang bisa
menghubunginya.

Dengan ketiga baris diisi `yes`, seperti di buku ini:

    Contact:  102/sip:102@198.51.100.7:41759   Avail

    Sent RTP packet to      198.51.100.7:43697
    Got  RTP packet from    198.51.100.7:43697

`Sent` dan `Got` menampilkan alamat dan port yang sama. Itulah tanda bahwa
`rtp_symmetric` bekerja. SDP dari telepon masih berisi 10.0.0.5. Server hanya tidak
lagi mempercayainya.

Kedua port, 41759 dan 43697, dipilih oleh router di rumah: satu untuk SIP dan satu
untuk suara. Teleponnya sendiri memakai port yang lain.

## Kasus 2: server juga di belakang router

Sekarang server ada di kantor, di 192.168.1.12. Router kantor meneruskan 5060 dan
port-port RTP ke sana. Baris-baris untuk telepon sudah benar, tapi baris
`external_` tidak ada. `200 OK` berisi:

    Contact: <sip:192.168.1.12:5060>
    c=IN IP4 192.168.1.12
    m=audio 10178 RTP/AVP 9 0 8 101

    Sent RTP packet to      10.0.0.5:20188
    Sent 1100, Got 0      (at the end of the call)

Telepon di rumah mengirim suaranya ke 192.168.1.12, dan router-nya tidak punya
jalan ke sana. Jadi tidak ada yang sampai ke server: `Got 0`.

Tapi kenapa server mengirim ke 10.0.0.5, padahal `rtp_symmetric=yes` sudah diisi?
Artinya opsi itu: kirim ke tempat *asal datangnya* suara. Tidak ada suara yang
datang, jadi tidak ada yang bisa dipelajari, dan Asterisk tetap memakai alamat dari
SDP. Satu alamat yang salah membuat **kedua** arah tidak bersuara.

```flowchart
N a action 0 0 200 OK berisi|192.168.1.12
N b action 1 0 Telepon mengirim suara|ke tempat yang tidak ada
N c action 2 0 Server tidak mendapat|paket: Got 0
N d action 3 0 rtp_symmetric tidak|belajar apa-apa: 10.0.0.5
E a b
E b c
E c d
```

Perbaiki server lebih dulu. Mengubah pengaturan telepon tidak membantu di sini.

Ada tanda kedua. `ACK` pergi ke alamat di `Contact`, juga 192.168.1.12, dan ikut
hilang. Server mengulangi `200 OK` berkali-kali dan menyerah setelah 32 detik:

    [11:31:40] Executing [86@office:1] Answer("PJSIP/102-00000000", "")
    [11:32:12] Spawn extension (office, 86, 3) exited non-zero on 'PJSIP/102-00000000'

Panggilan yang selalu berakhir setelah 32 detik adalah `ACK` yang hilang. Ingat
angka ini.

Dengan baris-baris `external_` dari Bab 16:

    Contact: <sip:203.0.113.10:5060>
    c=IN IP4 203.0.113.10

    Sent RTP packet to      198.51.100.7:43999
    Got  RTP packet from    198.51.100.7:43999
    Sent 246, Got 246

## Kasus 3: jaringan yang terlupakan

Telepon-telepon di rumah berfungsi. Seminggu kemudian gudang mendapat jaringannya
sendiri, 192.168.2.0/24. Letaknya di gedung yang sama, tanpa NAT di antaranya.
Telepon 104 registrasi, menghubungi 86, dan mendengar bahwa nomor itu tidak boleh
dihubunginya. Itu benar untuk gudang. Tapi suaranya sendiri tidak sampai:

    Contact:  104/sip:104@192.168.2.104:5060   Avail

    Contact: <sip:203.0.113.10:5060>
    c=IN IP4 203.0.113.10

    Sent RTP packet to      192.168.2.104:20126
    Sent 225, Got 0

Server menyuruh telepon *di dalam gedung* mengirim suaranya ke alamat publik.
`local_net` hanya menyebut 192.168.1.0/24, jadi bagi Asterisk gudang itu "di
luar". Paketnya sampai ke router dari sisi yang salah, dan kebanyakan router tidak
membalikkannya. Telepon mendengar server, dan server tidak mendengar telepon.
`ACK` mengambil jalan salah yang sama, jadi panggilan ini juga akan berakhir
setelah 32 detik.

Yang kurang hanya satu baris. `exercises/16/practice/16a-two-networks.conf`:

```ini
; Every network that reaches the server without NAT, one line for each.
local_net=192.168.1.0/24
local_net=192.168.2.0/24
```

Setelah Asterisk di-restart:

    c=IN IP4 192.168.1.12
    Sent 249, Got 250

Jangan lupakan jaringan yang tidak kamu lihat: gedung kedua, VPN, jaringan khusus
telepon. Kalau sebuah perangkat mencapai server tanpa NAT, jaringannya masuk ke
daftar ini.

## Ketiga gambaran

| `Sent` ke | `Got` | `c=` di `200 OK` kita | Yang diperiksa |
|---|---|---|---|
| alamat privat telepon | ada | benar | `rtp_symmetric` |
| alamat privat telepon | tidak | alamat privat server | `external_media_address` |
| benar | tidak | alamat publik, untuk telepon di dalam | `local_net` |
| alamat privat telepon | tidak | benar | port RTP di router dan firewall |
| benar, sama dengan `Got` | ada | benar | Bukan NAT. Uji teleponnya sendiri. |

Baris keempat terlihat seperti baris kedua. Hanya ada satu perbedaan, yaitu alamat
di `200 OK` kita sendiri. Itulah sebabnya kamu membutuhkan log SIP dan juga debug
RTP.

::: note
Untuk kasus 1 kita bisa melihat apa yang sampai di telepon, karena teleponnya
sebuah komputer. Dengan telepon sungguhan tidak bisa. Tapi pemiliknya bisa
memberitahumu: "saya tidak mendengar apa-apa" dan "mereka tidak mendengar saya"
adalah dua kerusakan yang berbeda.
:::

::: try-this
Buat panggilan yang sehat dari sebuah telepon di kantormu dan isi ketiga jawaban
dari awal halaman ini. Simpan catatannya. Kalau nanti ada yang rusak, kamu bisa
membandingkan, bukan menebak.
:::

## PR

::: homework
### Soal 1 — Tiga panggilan

`exercises/16/homework/16a-01-three-calls.txt` menunjukkan tiga panggilan tanpa
suara. Pengaturan mana yang salah di masing-masing? Siapa yang mendengar sesuatu,
dan siapa yang tidak?

### Soal 2 — Jaringan yang mana?

Server beralamat 192.168.1.12 di belakang router. Telepon-telepon ini registrasi:

1. 192.168.1.0/24, kantor.
2. 192.168.5.0/24, Wi-Fi di gedung yang sama, terhubung tanpa NAT.
3. 10.8.0.0/24, rekan-rekan lewat VPN yang berakhir di kantor.
4. Sebuah telepon di rumah, yang router-nya juga membagikan 192.168.1.0/24.

Tulis baris-baris `local_net`-nya. Apakah nomor 4 sebuah masalah?

### Tantangan — 32 detik

Temukan panggilan di log-mu yang berakhir setelah sekitar 32 detik, atau cari
dengan `calls.sh` dari [14a](14a-complaints-and-the-log.html). Bagaimana kamu bisa
membuktikan bahwa `ACK`-nya hilang, dan bukan peneleponnya yang menutup telepon?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](16a-three-nat-cases-solutions.html).
