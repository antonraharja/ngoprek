# 30. Mengamankan server

Server telepon bisa menghabiskan uang. Karena itu, server telepon menjadi
sasaran yang menarik. Ada program yang mencari server SIP di seluruh internet,
mencoba berbagai password, dan beberapa menit setelah berhasil mulai menelepon
nomor-nomor mahal, biasanya pada malam hari atau akhir pekan. Bab ini menutup
setiap pintu yang tidak kamu butuhkan.

## Tiga lapisan

| Lapisan | Pertanyaan | Di mana |
|---|---|---|
| Firewall | Siapa yang bisa menjangkau server? | `ufw` |
| Asterisk | Apa yang ditawarkan, dan kepada siapa? | module, password, context |
| Uang | Berapa kerugian paling besar? | batas, juga di provider-mu |

Tidak ada lapisan yang sempurna. Bersama-sama, ketiganya cukup baik untuk
membuat penyerang mencari sasaran lain.

## Apa yang sedang mendengarkan?

```bash
sudo ss -lntup | grep asterisk
```

Setiap baris adalah port tempat Asterisk menerima lalu lintas data. Setelah
instalasi, ada satu yang tidak pernah kamu minta:

| Port | Protokol |
|---|---|
| 5060/udp | SIP. Dibutuhkan. |
| 4569/udp | IAX2, cara lama untuk menghubungkan server Asterisk. Tidak dibutuhkan. |
| 127.0.0.1:5038 | Antarmuka manager. Hanya bisa dijangkau dari server itu sendiri. |

Masing-masing berasal dari sebuah **module**, bagian dari Asterisk yang dimuat
saat mulai. Module lain menunggu file konfigurasi sebelum membuka port. Yang
tidak dimuat tidak bisa diserang. `exercises/30/modules.conf`:

```ini
[modules]
autoload=yes

; Other phone protocols. Each one opens a network port.
noload = chan_iax2.so
noload = chan_unistim.so
noload = chan_ooh323.so
noload = chan_motif.so
noload = pbx_dundi.so

; Other dialplan languages. Their sample files add contexts we never wrote.
noload = pbx_ael.so
noload = pbx_lua.so

; The same voicemail application twice: keep app_voicemail.so.
noload = app_voicemail_odbc.so
noload = app_voicemail_imap.so

; Sound cards: a server has no headset.
noload = chan_alsa.so
noload = chan_console.so

; Packet capture export and databases that are not set up.
noload = res_hep.so
noload = res_hep_pjsip.so
noload = res_hep_rtcp.so
noload = cdr_pgsql.so
noload = cdr_radius.so
noload = cdr_tds.so
noload = cel_pgsql.so
noload = cel_radius.so
noload = cel_tds.so
noload = cdr_sqlite3_custom.so
noload = cel_sqlite3_custom.so
noload = res_config_pgsql.so
noload = res_config_ldap.so
```

`autoload=yes` memuat semuanya, dan `noload` membuat pengecualian.
Tidak semuanya tentang port. `pbx_ael` dan `pbx_lua` memuat contoh dialplan
bawaan paket, dengan context yang tidak pernah kamu tulis.
`app_voicemail_odbc` adalah baris dari Bab 28.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/30/modules.conf /etc/asterisk/
sudo systemctl restart asterisk
sudo ss -lntup | grep asterisk
```

Bandingkan dengan daftar yang kamu buat di Bab 5. 5060 dan 5038 tetap ada.
Satu atau dua port UDP dengan nomor acak yang besar juga tetap ada. Asterisk
memakainya untuk *mengirim* permintaan, misalnya untuk mencari nama. Firewall
menutupnya dari luar.

::: note
Kalau kamu memakai kartu DAHDI atau IAX2, hapus baris yang mematikan
module-nya.
:::

## Firewall

`ufw` adalah firewall sederhana milik Ubuntu. `exercises/30/firewall.sh`
menyiapkannya:

```bash
set -eu

LAN=192.168.1.0/24
PROVIDER=192.168.1.22

ufw default deny incoming
ufw default allow outgoing

# SSH, only from the office.
ufw allow from "$LAN" to any port 22 proto tcp comment 'SSH from the office'

# SIP, from the office phones and from the provider.
ufw allow from "$LAN" to any port 5060 proto udp comment 'SIP from the office'
ufw allow from "$PROVIDER" to any port 5060 proto udp comment 'SIP from the provider'

# Audio. The ports are the ones in rtp.conf (Chapter 16).
ufw allow 10000:10200/udp comment 'RTP'

ufw logging low
ufw enable
ufw status verbose
```

Aturan pertama melarang semua yang masuk. Aturan lainnya adalah pengecualian:

- SSH dan SIP hanya dari jaringan kantor.
- SIP dari provider. Kalau provider memakai beberapa alamat, tambahkan satu
  aturan untuk masing-masing.
- Port audio dari mana saja, karena provider sering mengirim suara dari alamat
  yang berbeda dengan SIP. Port ini hanya mendengarkan selama ada panggilan
  yang berjalan.

Sesuaikan kedua alamat di bagian atas, lalu jalankan:

```bash
nano exercises/30/firewall.sh
```

```bash
sudo bash exercises/30/firewall.sh
```

::: warn
Kalau kamu terhubung dengan SSH dari luar `LAN`, script ini membuatmu tidak
bisa masuk lagi. Periksa alamatnya dua kali. Biarkan jendela SSH kedua tetap
terbuka sampai kamu sudah mencoba login baru.
:::

`sudo ufw status numbered` menampilkan daftar aturan, `sudo ufw delete 3`
menghapus nomor 3. Paket yang ditolak ada di log:
`sudo journalctl -k | grep UFW`.

## Telepon di luar kantor

Rekan kerja di rumah punya alamat yang berubah-ubah. Ada dua pilihan:

1. **VPN**, misalnya WireGuard. Telepon atau laptop menjadi bagian dari
   jaringan kantor, dan firewall tetap tertutup. Utamakan yang ini.
2. Buka port untuk SIP terenkripsi, 5061, bagi semua orang, dan lindungi
   dengan dua bab berikutnya.

Jangan pernah membuka 5060/udp ke seluruh internet.

## Password

```bash
sudo grep -rnE '^[^;]*CHANGE-ME' /etc/asterisk
```

Hasilnya harus kosong. Untuk setiap akun:

- minimal 16 karakter acak: `openssl rand -base64 18`
- berbeda untuk setiap telepon
- tidak disimpan di dokumen bersama

Tidak ada yang harus mengingat password ini. Password cukup diketik sekali di
telepon.

Periksa juga siapa yang boleh membaca konfigurasi. Semua password ada di sana:

```bash
sudo chmod -R o-rwx /etc/asterisk
```

## Dialplan adalah bagian dari keamanan

Ajukan pertanyaan-pertanyaan ini tentang dialplan-mu sendiri:

1. Context mana yang bisa dijangkau panggilan dari luar? `from-provider`, menu
   suara, dan semua yang di-include di dalamnya tidak boleh berisi context
   yang dimulai dengan `out-`.
2. Telepon mana yang bisa menelepon ke luar negeri? Apakah memang perlu?
3. Berapa panggilan keluar yang bisa berjalan bersamaan? `MAX_OUTSIDE_CALLS`
   adalah batas kerugianmu per menit.
4. Bisakah seseorang meneruskan telepon ke nomor luar? Di Bab 13, pattern-nya
   mencegah hal itu.
5. Apa yang bisa dilakukan telepon di lobi?

## Batasi kerugian

Beberapa hal hanya bisa dilakukan provider-mu:

- Memblokir negara lain, atau hanya mengizinkan negara yang kamu butuhkan.
- Menetapkan batas jumlah uang per hari.
- Memakai pulsa prabayar. Kalau habis, panggilan berhenti.
- Mengirim pesan saat batas tercapai.

Siapkan semuanya walaupun kamu percaya pada konfigurasimu.

## Jaga agar tetap terbaru

```bash
sudo apt update
sudo apt upgrade
```

Ubuntu menginstal pembaruan keamanan untuk paket-paket utamanya sendiri setiap
hari (`unattended-upgrades`). Jangan mengandalkan ini untuk Asterisk. Asterisk
ada di bagian Ubuntu yang bernama *universe*, yang dirawat oleh komunitas, dan
perbaikannya bisa datang terlambat atau hanya lewat Ubuntu Pro. Jadi jalankan
kedua perintah itu secara rutin, dan baca pengumuman keamanan proyek Asterisk
di <https://github.com/asterisk/asterisk/security/advisories> sebulan sekali.
Kalau salah satunya menyangkut module yang tidak kamu pakai, matikan module
itu.

Pembaruan Asterisk me-restart Asterisk dan memutus panggilan yang sedang
berjalan. Pilih jam yang sepi, dan reboot kalau `/var/run/reboot-required` ada.

::: try-this
Matikan firewall sebentar dengan `sudo ufw disable` dan lihat server-mu dari
komputer lain di jaringan. Instal `nmap` di sana, lalu jalankan
`sudo nmap -sU -p 4569,5060 192.168.1.12`.
Nyalakan lagi dan ulangi. Pindai hanya komputer milikmu sendiri.
:::

## PR

::: homework
### Soal 1 — Baca aturannya

`firewall.sh` dijalankan tanpa perubahan. Tentukan untuk masing-masing apakah
diizinkan:

1. Telepon dengan alamat 192.168.1.101 melakukan registrasi di 5060/udp.
2. Seseorang di kafe mencoba SSH.
3. Provider di 192.168.1.22 mengirim panggilan masuk.
4. Telepon di kantor membuka halaman web router.

### Soal 2 — Temukan celahnya

Seorang rekan kerja menulis context ini. Apa yang bisa dilakukan penelepon
dari luar, dan bagaimana kamu memperbaikinya?

    [from-provider]
    include = office
    exten = 02100001000,1,Goto(ivr-main,s,1)

### Tantangan — Daftarmu sendiri

Tulis daftar periksa berisi sepuluh baris untuk server-mu yang bisa kamu
selesaikan dalam sepuluh menit. Untuk setiap baris, catat perintahnya dan
hasil yang kamu harapkan. Kamu akan membutuhkannya untuk proyek akhir.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](30-securing-the-server-solutions.html).
