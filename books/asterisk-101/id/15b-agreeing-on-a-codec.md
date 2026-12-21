# 15b. Menyepakati codec

Bab 15 mengatakan: satu sisi menawarkan codec, sisi yang lain menjawab. Halaman
ini melihat apa yang sebenarnya disepakati, siapa yang menentukan, dan apa yang
terjadi saat dua telepon dalam satu panggilan tidak punya codec yang sama.

## Empat tawaran

Server punya `allow=g722,ulaw,alaw` dari Bab 11. Sebuah telepon menghubungi 86
dengan berbagai pengaturan. Ini baris-baris `m=audio`, tanpa port-nya:

| Telepon menawarkan | `allow` di server | Server menjawab |
|---|---|---|
| `0 101` | `g722,ulaw,alaw` | `0 101` |
| `0 9 101` | `g722,ulaw,alaw` | `9 0 101` |
| `9 0 101` | `alaw,ulaw` | `0 101` |
| `3 101` | `g722,ulaw,alaw` | `488` |

Sekali lagi nomornya: 0 adalah ulaw, 8 adalah alaw, 9 adalah g722, 3 adalah gsm.
101 bukan codec, melainkan untuk tombol.

- Jawabannya hanya berisi codec yang dimiliki **kedua** sisi.
- Urutannya adalah urutan `allow`, bukan urutan telepon. Lihat baris kedua.

## Mana yang dipakai?

Yang pertama di jawaban, kalau teleponnya mengikuti aturan. Tapi setelah baris
kedua, *kedua* codec sudah disepakati, dan masing-masing sisi boleh mengirim salah
satunya. Kami membuat panggilan ini dengan dua jenis telepon:

| Teleponnya | Yang dikirim telepon | Yang dikirim server |
|---|---|---|
| memakai codec pertama di jawaban | g722 | g722 |
| tetap pada urutannya sendiri | ulaw | g722 pada awalnya, lalu ulaw |

Server mulai dengan codec pertama di jawabannya. Kalau yang datang codec lain,
server mengikuti telepon. Jadi urutan di `allow` adalah keinginan yang dihormati
kebanyakan telepon. Kalau kamu ingin *pasti* sebuah codec dipakai, izinkan hanya
codec itu.

## Dua leg, dua kesepakatan

Dalam panggilan antara dua telepon, server berbicara dengan masing-masing secara
terpisah. Direkam di `exercises/15/practice/15b-two-codecs.txt`: 101 hanya kenal
g722, 104 hanya kenal ulaw.

```flowchart
N a oval 0 0 Telepon 101|g722
N b action 0 1 Asterisk|menerjemahkan
N c oval 0 2 Telepon 104|ulaw
E a b route=down
E b c route=down
```

```bash
grep 'm=audio' exercises/15/practice/15b-two-codecs.txt
```

Output:

    m=audio 20004 RTP/AVP 9 101
    m=audio 20004 RTP/AVP 9 101
    m=audio 12496 RTP/AVP 9 0 8 101
    m=audio 20012 RTP/AVP 0 101
    m=audio 18226 RTP/AVP 9 101

| Baris | Dari | Ke | Arti |
|---|---|---|---|
| 1, 2 | 101 | server | Tawaran: g722. Dua kali, karena ada `401`. |
| 3 | server | 104 | Tawaran: g722, ulaw, alaw. |
| 4 | 104 | server | Jawaban: ulaw. |
| 5 | server | 101 | Jawaban: g722. |

Kedua kesepakatan berhasil, walaupun kedua telepon tidak punya kesamaan. Tanpa
Asterisk di tengah, panggilan ini mustahil.

## Apakah Asterisk menerjemahkan?

Selama panggilan:

```bash
sudo asterisk -rx "pjsip show channelstats"
```

Output:

     BridgeId ChannelId ........ UpTime.. Codec.   Count ...
     3b8879a2 101-00000072       00:00:05 g722      213 ...
     3b8879a2 104-00000073       00:00:05 ulaw      208 ...

Dua leg dari satu bridge dengan dua codec yang berbeda: ya, Asterisk
menerjemahkan. Untuk detailnya, tanyakan salah satu channel:

```bash
sudo asterisk -rx "core show channel PJSIP/104-00000073"
```

Output:

      NativeFormats: (ulaw)
     WriteTranscode: Yes (slin@16000)->(slin@8000)->(ulaw@8000)
      ReadTranscode: Yes (ulaw@8000)->(slin@8000)->(slin@16000)

`slin` adalah suara tanpa kompresi. Asterisk membongkar suaranya, mengubahnya dari
16000 menjadi 8000 nilai per detik, lalu mengemasnya lagi. Kalau kedua telepon
memakai g722, kedua baris itu berisi `No`, dan paketnya hanya diteruskan.

Penerjemahan punya dua biaya:

- **Kerja.** Dengan beberapa panggilan kamu tidak menyadarinya. Dengan ratusan
  panggilan, ya.
- **Kualitas.** g722 membawa lebih banyak bagian suara daripada ulaw. Yang
  didengar 104 adalah kualitas ulaw, dan 101 juga hanya mendengar kualitas ulaw,
  karena suara 104 sudah terpotong saat masuk. Leg yang paling lemah menentukan
  bagaimana panggilannya terdengar.

ulaw dan alaw punya kualitas yang sama. Menerjemahkan di antara keduanya tidak
merugikan.

## Baris-baris lain di SDP

| Baris | Arti |
|---|---|
| `a=rtpmap:9 G722/8000` | Nomor 9 adalah G722. Angka `8000` adalah kesalahan lama di standarnya: g722 punya 16000 nilai per detik. |
| `a=rtpmap:101 telephone-event/8000` | Tombol dikirim sebagai paketnya sendiri, nomor 101. |
| `a=ptime:20` | 20 milidetik suara di setiap paket. |
| `a=sendrecv` | Saya ingin mengirim dan menerima. |

Sebagai ganti `sendrecv` kamu bisa menemukan `sendonly`, `recvonly`, atau
`inactive`. Telepon mengirim `INVITE` baru dengan salah satunya saat kamu menekan
"hold". Kalau sebuah panggilan tidak bersuara di satu arah dan alamatnya sudah
benar, lihat baris ini.

Kalau `telephone-event` tidak ada di salah satu sisi, tombol tidak sampai sebagai
tombol. Menu suara lalu tidak bereaksi, padahal kalian bisa saling mendengar dengan
jelas.

## Berapa jaringan yang dibutuhkan satu panggilan?

ulaw, alaw, dan g722 sama-sama menghasilkan 64 kbit per detik. Dengan 20 ms per
paket, itu 160 byte suara, 50 kali per detik. Setiap paket juga membutuhkan
amplop:

| Bagian | Byte |
|---|---|
| Suara | 160 |
| RTP | 12 |
| UDP | 8 |
| IP | 20 |
| **Jumlah** | **200** |

200 byte kali 8 bit kali 50 paket adalah 80.000 bit per detik: **80 kbit/s di
setiap arah**, untuk setiap leg. Kabel dan Wi-Fi menambah sedikit lagi.

gsm hanya punya 33 byte suara per paket. Dengan amplop yang sama, itu 73 byte atau
29 kbit/s. Amplopnya sekarang lebih besar daripada suratnya. Itulah sebabnya codec
dengan seperempat data tidak membutuhkan seperempat jaringan.

Di jaringan kantor angka-angka ini tidak penting. Yang penting adalah di koneksi
internet, dan di sana untuk *upload*, yang sering jauh lebih kecil daripada
download.

## Daftar mana yang sebaiknya dipakai?

- `g722,ulaw,alaw` untuk telepon, seperti di buku ini. Suara yang bagus di dalam
  kantor, dan dua codec yang dikenal setiap perangkat.
- Untuk provider, apa yang diminta provider, biasanya alaw atau ulaw. Jaringan
  telepon umum tidak membawa g722, jadi menawarkannya tidak ada gunanya.
- Selalu `disallow=all` lebih dulu. Tanpa itu, `allow` menambah ke daftar yang
  sudah ada.
- Jangan mengoleksi codec. Setiap codec tambahan adalah satu kombinasi lagi yang
  harus kamu uji.

::: try-this
Matikan semua codec kecuali alaw di satu telepon, dan biarkan yang lain seperti
semula. Hubungi telepon itu, lalu jalankan `pjsip show channelstats`. Codec mana
yang dipakai setiap leg? Dengarkan: apakah kamu mendengar bedanya dengan panggilan
yang memakai g722 di kedua sisi? Nyalakan lagi semuanya setelah itu.
:::

## PR

::: homework
### Soal 1 — Siapa menjawab apa?

`allow=alaw,g722,ulaw` di server. Apa yang dijawab server, dan codec mana yang
dipakai telepon yang mengikuti aturan, kalau telepon itu menawarkan:

1. `0 8 101`
2. `9 0 101`
3. `3 18 101`

### Soal 2 — Satu koneksi untuk lima panggilan

Sebuah kantor punya koneksi internet dengan download 10 Mbit/s dan upload 1
Mbit/s. Lima orang menelepon ke luar pada saat yang sama, dengan alaw. Berapa
bagian upload yang mereka pakai? Berapa panggilan yang akan memenuhinya?

### Tantangan — Kerja yang tidak perlu

Di `exercises/15/homework/15b-01-call.txt`, 101 menawarkan g722 dan alaw, dan 104
hanya kenal alaw. Keduanya kenal alaw, dan Asterisk tetap menerjemahkan. Kenapa?
Apa yang akan kamu ubah untuk 101, dan apa harganya?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](15b-agreeing-on-a-codec-solutions.html).
