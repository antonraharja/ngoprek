# 15. Membaca SIP

Log menunjukkan apa yang diputuskan Asterisk. Pesan SIP menunjukkan apa yang
diterimanya dan apa jawabannya. Pesan-pesan itu berupa teks biasa, jadi kamu
bisa membacanya. Bab ini menunjukkan tiga cara untuk melihatnya dan
menjelaskan bagian-bagian yang penting.

## Nyalakan log SIP

Input:

```text
pjsip set logger on
```

Sekarang setiap pesan muncul di console. Di server yang sibuk, pilih satu
telepon saja. Matikan dulu log-nya, karena kalau tidak, semuanya tetap
ditampilkan:

Input:

```text
pjsip set logger off
pjsip set logger host 192.168.1.101
```

dan matikan kalau sudah selesai:

Input:

```text
pjsip set logger off
```

## Request dan response

SIP bekerja seperti situs web: satu sisi mengirim **request** (permintaan),
sisi lain membalas dengan **response** (jawaban). Kata pertama sebuah request
adalah tujuannya:

| Request | Arti |
|---|---|
| `REGISTER` | "Di sini kamu bisa menghubungi saya." |
| `INVITE` | "Saya ingin memulai panggilan." |
| `ACK` | "Jawaban akhirmu sudah saya terima." Hanya setelah INVITE. |
| `BYE` | "Saya menutup telepon." |
| `CANCEL` | "Berhenti berdering, saya berubah pikiran." |
| `OPTIONS` | "Kamu ada di sana?" |
| `NOTIFY` | "Ada yang berubah", misalnya voicemail baru. |

Response dimulai dengan angka. Digit pertamanya menunjukkan kelasnya:

| Response | Arti |
|---|---|
| `100 Trying`, `180 Ringing`, `183 Session Progress` | 1xx: masih diproses. |
| `200 OK` | 2xx: berhasil. |
| `302 Moved Temporarily` | 3xx: coba di tempat lain. |
| `401 Unauthorized`, `403 Forbidden`, `404 Not Found` | 4xx: request-mu tidak diterima. |
| `408 Request Timeout`, `480 Temporarily Unavailable`, `486 Busy Here`, `487 Request Terminated`, `488 Not Acceptable Here` | 4xx: waktu habis, tidak bisa dihubungi, sibuk, dibatalkan, tidak ada codec yang sama. |
| `503 Service Unavailable` | 5xx: server sedang bermasalah. |
| `603 Decline` | 6xx: orangnya tidak mau menerima panggilan ini. |

## Sebuah registrasi

File `exercises/15/register.txt` berisi satu registrasi yang direkam dengan
log SIP. Isinya empat pesan:

```flowchart
N a action 0 0 1. REGISTER|tanpa password
N b action 1 0 2. 401 Unauthorized|ini nonce-nya
N c action 2 0 3. REGISTER|dengan bukti
N d action 3 0 4. 200 OK
E a b
E b c
E c d
```

Pesan kedua bukan error. Server menjawab dengan teks acak, yaitu **nonce**.
Telepon menghitung sebuah nilai dari nonce dan password, lalu mengirim nilai
itu. Password-nya sendiri tidak pernah lewat di jaringan.

Ini pesan ketiga:

    REGISTER sip:192.168.1.12 SIP/2.0
    Via: SIP/2.0/UDP 192.168.1.101:5060;rport;branch=z9hG4bK...
    From: <sip:104@192.168.1.12>;tag=...
    To: <sip:104@192.168.1.12>
    Call-ID: 070c9c87-e01e-4438-a06b-9f8a99d94ae1
    CSeq: 9894 REGISTER
    Contact: <sip:ph104@192.168.1.101:5060>
    Expires: 120
    Authorization: Digest username="104", realm="asterisk", nonce="...", response="...", ...

| Header | Arti |
|---|---|
| `Via` | Jalan kembali untuk jawabannya. |
| `From`, `To` | Ini tentang siapa? |
| `Call-ID` | Sama di semua pesan yang saling berkaitan. |
| `CSeq` | Menghitung request. Jawaban mengulang nomor request-nya. |
| `Contact` | Alamat tempat telepon ini bisa dihubungi. |
| `Expires` | Berlaku untuk berapa detik. |

Kalau pesan keempat adalah `401` lagi, buktinya salah: password atau username
keliru.

::: note
Telepon di file-file ini disimulasikan oleh Asterisk kedua. Karena itu semuanya
punya alamat yang sama dan memperkenalkan diri sebagai "Asterisk PBX".
Telepon sungguhan menulis namanya sendiri di `User-Agent`.
:::

## Sebuah panggilan

`exercises/15/call.txt` berisi panggilan dari 101 ke 1000:

| Pesan | Arah | Arti |
|---|---|---|
| `INVITE` | telepon ke server | Saya ingin menghubungi 1000. |
| `401 Unauthorized` | server ke telepon | Buktikan siapa kamu. |
| `ACK` | telepon ke server | Dimengerti. |
| `INVITE` dengan `Authorization` | telepon ke server | Ini buktinya. |
| `100 Trying` | server ke telepon | Sedang diproses. |
| `200 OK` | server ke telepon | Dijawab. |
| `ACK` | telepon ke server | Dimengerti. |
| `BYE` | server ke telepon | Pesannya selesai, saya menutup telepon. |
| `200 OK` | telepon ke server | Baik. |

## Suara ada di bagian isi: SDP

`INVITE` dan `200 OK` punya bagian kedua setelah sebuah baris kosong. Bagian
ini disebut **SDP** dan menjelaskan ke mana suara harus dikirim:

    v=0
    o=- 2044360072 2044360072 IN IP4 192.168.1.101
    s=Asterisk
    c=IN IP4 192.168.1.101
    t=0 0
    m=audio 17944 RTP/AVP 0 9 101
    a=rtpmap:0 PCMU/8000
    a=rtpmap:9 G722/8000
    a=rtpmap:101 telephone-event/8000
    a=sendrecv

Tiga jenis baris sudah cukup untuk sebagian besar masalah:

- `c=` adalah alamatnya: "kirim suaranya ke 192.168.1.101".
- `m=audio` adalah port-nya, 17944, dan nomor codec-nya, urut dari yang paling
  disukai: 0 dan 9. 101 adalah untuk tombol yang ditekan.
- `a=rtpmap` menjelaskan nomor-nomor itu: 0 adalah PCMU (disebut `ulaw` di
  Asterisk), 9 adalah G722.

Penelepon mengajukan penawaran. Sisi lain menjawab dengan alamatnya sendiri,
port-nya, dan codec yang diterimanya dari penawaran itu. Kalau tidak ada codec
yang sama, jawabannya `488 Not Acceptable Here`.

## sngrep

Membaca teks panjang di console itu melelahkan. `sngrep` menampilkan SIP
sebagai daftar panggilan dengan tanda panah:

```bash
sudo apt install sngrep
sudo sngrep
```

Setiap baris adalah satu percakapan. Pilih sebuah `INVITE` dengan tombol panah
lalu tekan Enter. Kamu melihat pesan-pesannya sebagai panah di antara dua
alamat, dan teks pesan yang dipilih di sebelah kanan. `Esc` untuk kembali,
dan untuk keluar kalau kamu berada di daftar. `F1` menampilkan daftar tombol.

`sngrep` membaca langsung dari kartu jaringan. Jadi pesan yang tidak pernah
dilihat atau diabaikan oleh Asterisk juga ditampilkan.

## Simpan untuk nanti

`tcpdump` menulis lalu lintas jaringan ke sebuah file:

```bash
sudo apt install tcpdump
sudo tcpdump -i any -w call.pcap udp port 5060
```

Lakukan panggilan, lalu tekan Ctrl+C untuk menghentikan `tcpdump`. Buka file-nya:

```bash
sudo sngrep -I call.pcap
```

Program Wireshark di komputermu sendiri bisa membuka file yang sama. Format ini
juga yang diminta provider saat kamu melaporkan masalah.

::: try-this
Jalankan `sngrep`, lalu hubungi 102 dari 101. Kamu melihat *dua* percakapan.
Cari header yang menunjukkan bahwa keduanya adalah panggilan yang berbeda,
meskipun bagimu keduanya satu panggilan yang sama. Ingat dua leg dari Bab 1.
:::

## Di mana masalahnya?

| Yang kamu lihat | Arti |
|---|---|
| Tidak ada pesan sama sekali | Telepon tidak mencapai server: alamat, jaringan, firewall. |
| `REGISTER`, `401`, `REGISTER`, `401` | Username atau password salah. |
| `INVITE` dijawab dengan `404` | Nomornya tidak ada di context telepon itu. |
| `INVITE` dijawab dengan `488` | Tidak ada codec yang sama, atau enkripsi hanya di satu sisi. |
| `200 OK` dikirim berulang kali, lalu panggilan berakhir | `ACK` tidak sampai: alamat di `Contact` salah, biasanya karena NAT. |
| Semuanya benar dan tidak ada suara | Bab 16. |

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [15a Panggilan gagal, pesan demi pesan](15a-failed-calls.html)
- [15b Menyepakati codec](15b-agreeing-on-a-codec.html)

## PR

Setiap file adalah potongan log SIP. Jawab di kertas.

::: homework
### Soal 1 — Sebuah registrasi

Baca `exercises/15/homework/01-registration.txt`. Akun mana yang mencoba
registrasi? Apakah berhasil? Apa penyebabnya?

### Soal 2 — Panggilan yang gagal

Baca `exercises/15/homework/02-call.txt`. Siapa menghubungi nomor berapa? Codec
apa yang ditawarkan telepon? Kenapa server menolak?

### Soal 3 — Satu lagi

Baca `exercises/15/homework/03-call.txt`. Siapa yang mengirim `INVITE` kali
ini? Apa yang akhirnya didengar penelepon?

### Tantangan — Teleponmu sendiri

Rekam sebuah panggilan dari teleponmu sendiri dengan `tcpdump`. Codec apa saja
yang ditawarkannya, dan dengan urutan apa? Mana yang dipakai? Bandingkan
`INVITE` pertama dengan `200 OK`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](15-reading-sip-solutions.html).
