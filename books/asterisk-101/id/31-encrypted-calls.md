# 31. Panggilan terenkripsi

SIP dan RTP dikirim apa adanya, tanpa enkripsi. Siapa pun yang bisa membaca
lalu lintas datanya, di Wi-Fi kafe atau di switch kantor, bisa melihat siapa
menelepon siapa dan mendengarkan panggilannya. Di bab ini kamu mengenkripsi
keduanya.

## Lagi-lagi dua bagian

| Lalu lintas data | Versi terenkripsi | Yang disembunyikan |
|---|---|---|
| SIP | **TLS**, sama seperti untuk `https://` | nomor, nama, siapa menelepon siapa |
| RTP | **SRTP** | suaranya |

Kamu butuh keduanya. SRTP memakai sebuah kunci, dan kunci itu ada di SDP di
dalam pesan SIP. Kalau SIP tidak dienkripsi, semua orang bisa membaca
kuncinya.

## Sertifikat

Dengan TLS, server membuktikan identitasnya dengan **sertifikat**. Telepon
memeriksa apakah sertifikat itu ditandatangani oleh sebuah **certificate
authority** (CA). Server di jaringan kantor dengan alamat seperti 192.168.1.12
tidak bisa mendapat sertifikat dari CA publik, jadi kamu membuatnya sendiri:

1. Sebuah CA dengan kunci yang kamu rahasiakan. Sertifikatnya, `ca.crt`,
   dipasang di setiap telepon.
2. Sertifikat untuk server, ditandatangani oleh CA-mu.

`exercises/31/make-certs.sh` mengerjakan keduanya dengan `openssl`:

```bash
sudo bash exercises/31/make-certs.sh 192.168.1.12
sudo openssl x509 -in /etc/asterisk/keys/asterisk.crt -noout -subject -issuer -ext subjectAltName
```

Output:

    subject=CN=192.168.1.12
    issuer=CN=Office Phone CA
    X509v3 Subject Alternative Name:
        IP Address:192.168.1.12

Alamat di sertifikat harus persis sama dengan alamat server yang dipakai
telepon. Kalau telepon memakai nama, jalankan script-nya dengan nama itu.

::: warn
Siapa pun yang punya `ca.key` bisa membuat sertifikat yang dipercaya
telepon-teleponmu. Salin file itu ke USB stick, simpan di laci, dan hapus
file-nya dari server. Kamu hanya membutuhkannya saat membuat sertifikat baru.
Sertifikat untuk server berlaku 825 hari. Catat tanggalnya di kalendermu.
Untuk memperbaruinya, salin `ca.key` kembali dan jalankan script-nya lagi.
CA-nya tetap sama, jadi telepon tidak butuh file baru. Lalu restart Asterisk
dan hapus `ca.key` lagi.
:::

Kalau server-mu punya nama publik, sertifikat dari CA publik seperti Let's
Encrypt lebih sederhana, karena telepon sudah mengenalnya.

## Asterisk

`exercises/31/pjsip.conf` punya transport kedua:

```ini
[transport-tls]
type=transport
protocol=tls
bind=0.0.0.0:5061
cert_file=/etc/asterisk/keys/asterisk.crt
priv_key_file=/etc/asterisk/keys/asterisk.key
method=tlsv1_2
```

dan dua baris baru di template `[phone]`:

    transport=transport-tls
    media_encryption=sdes

`sdes` adalah cara bertukar kunci di dalam SDP. Telepon yang tidak memakai
enkripsi tidak bisa lagi melakukan panggilan. Trunk ke provider tidak
didasarkan pada `[phone]` dan tetap memakai UDP.

Firewall belum mengenal port baru ini:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/31/pjsip.conf /etc/asterisk/
sudo ufw allow from 192.168.1.0/24 to any port 5061 proto tcp comment 'SIP over TLS from the office'
sudo systemctl restart asterisk
```

Kalau kamu pernah menambahkan setelan ke `pjsip.conf` milikmu sendiri, untuk
NAT atau video, masukkan juga setelan itu ke file yang baru.

## Telepon

Salin `ca.crt` ke komputermu. File ini bukan rahasia:

    ssh pbx "cat /etc/asterisk/keys/ca.crt" > ca.crt

Perintah ini gagal kalau `budi` tidak boleh masuk ke direktori itu. Kalau
begitu, jalankan dulu `sudo cp /etc/asterisk/keys/ca.crt /home/budi/` di
server, lalu salin dari sana dengan `scp`.

Di setiap telepon:

1. Pasang `ca.crt` sebagai sertifikat tepercaya. Tempatnya tergantung
   teleponnya: di telepon meja, ada di halaman web-nya di bawah *security*
   atau *trusted certificates*. Linphone di komputer memakai file yang disebut
   di setelannya atau sertifikat dari sistem operasi.
2. Transport: **TLS**, port 5061.
3. Enkripsi media: **SRTP**, dan *mandatory* kalau ada opsi seperti itu.

Periksa di server:

```bash
sudo asterisk -rx "pjsip show contacts"
```

Output:

      Contact:  101/sip:ph101@192.168.1.101:48505;transport=TL e722db11f9 Avail        10.678

`transport=TLS` (terpotong di sini) menunjukkan bahwa telepon masuk lewat
pintu yang terenkripsi.

Saat semua telepon sudah memakai TLS, tutup pintu lama untuk telepon-telepon
itu. Provider tetap punya aturannya sendiri:

```bash
sudo ufw delete allow from 192.168.1.0/24 to any port 5060 proto udp
```

::: note
`transport=transport-tls` di endpoint tidak melarang telepon melakukan
*registrasi* lewat UDP. Telepon itu tetap bisa registrasi, tapi panggilan ke
sana gagal dan contact-nya ditampilkan sebagai `Unavail`. Yang benar-benar
menutup pintunya adalah aturan firewall.
:::

## Apakah benar-benar terenkripsi?

Lihat sebuah panggilan dengan `pjsip set logger on`. Asterisk mencetak pesan
sebelum dienkripsi, jadi kamu bisa membacanya:

    <--- Received SIP request (1080 bytes) from TLS:192.168.1.101:48505 --->
    ...
    m=audio 16274 RTP/SAVP 0 9 101
    a=crypto:1 AES_CM_128_HMAC_SHA1_80 inline:...

- `from TLS`: SIP terenkripsi di jaringan.
- `RTP/SAVP`, bukan `RTP/AVP`: huruf **S** adalah singkatan dari *secure*.
- `a=crypto` adalah kunci untuk suaranya.

Sekarang lihat dari luar dengan `sudo sngrep`. Program itu tidak lagi melihat
apa pun dari panggilan ini, karena membacanya dari jaringan.

::: try-this
Rekam sebuah panggilan dengan `tcpdump` (Bab 15), sekali tanpa enkripsi dan
sekali dengan enkripsi. Buka kedua file di Wireshark dan coba *Telephony, VoIP
Calls, Play*. Apa yang kamu dengar?
:::

## Yang tidak dilindungi

- Asterisk mendekripsi setiap leg. Siapa pun yang menguasai server bisa
  mendengar semuanya. Panggilan terenkripsi antara telepon dan server, bukan
  dari orang ke orang.
- Leg kedua mungkin tidak terlindungi. Panggilan ke nomor biasa melewati
  provider, sering kali tanpa enkripsi, dan selalu tanpa enkripsi saat
  melewati jaringan telepon.
- Enkripsi tidak menggantikan password yang bagus.

Kalau provider-mu menawarkan TLS, pakai: `transport=transport-tls` dan
`media_encryption=sdes` di endpoint-nya, `transport=transport-tls` di section
`type=registration`-nya, dan `sip:address:5061\;transport=tls` di `server_uri`
dan `contact`. Backslash dibutuhkan karena titik koma memulai komentar.
Asterisk tidak memeriksa sertifikat provider, kecuali kalau kamu menambahkan
`verify_server=yes` dan `ca_list_file` ke transport-nya.

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| Telepon tidak terhubung, tidak ada apa-apa di log | Port 5061/tcp di firewall. |
| Telepon mengatakan sertifikatnya tidak tepercaya | `ca.crt` di telepon, dan apakah alamat server di telepon sama dengan yang ada di sertifikat. |
| `Error loading certificate` saat Asterisk mulai | `asterisk.key` harus bisa dibaca pengguna `asterisk`. |
| Sudah registrasi, dan panggilan berakhir dengan `488` | SRTP mati di telepon. |

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Apa yang bisa mereka lihat?

Seseorang merekam semua lalu lintas data di Wi-Fi kantor. Apa yang mereka
ketahui tentang panggilan dari 101 ke nomor ponsel, dengan dan tanpa bab ini?
Bagaimana dengan bagian antara server-mu dan provider?

### Soal 2 — Sertifikat yang kedaluwarsa

`sudo openssl x509 -in /etc/asterisk/keys/asterisk.crt -noout -enddate`
mencetak hari terakhirnya. Tulis satu baris untuk `cron` yang mencatat
peringatan di log 30 hari sebelumnya. Lihat opsi `-checkend`.

### Tantangan — Satu per satu

Dengan dua puluh telepon, kamu tidak bisa mengubah semuanya pada menit yang
sama. Buat template kedua `[phone-tls]` yang didasarkan pada `[phone]`,
sehingga kedua jenis bisa berjalan berdampingan, lalu pindahkan telepon 101 ke
sana.
:::

Lanjutkan dengan [Bab 32](32-fail2ban.html).
