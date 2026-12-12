# 33. FreePBX

Kamu sudah menulis sendiri setiap baris sistem teleponmu. Banyak perusahaan
memakai **FreePBX** sebagai gantinya: antarmuka web yang menulis file-file
Asterisk untukmu. Bab ini menjelaskan apa yang dilakukannya, kapan FreePBX
menjadi pilihan yang baik, dan cara membaca apa yang ditulisnya.

::: note
Perintah di bab ini berasal dari petunjuk proyek FreePBX, per Desember 2026.
Perintah-perintah itu tidak dijalankan untuk buku ini. Baca petunjuk terbaru
di <https://www.freepbx.org> sebelum kamu mulai.
:::

## Apa itu FreePBX

FreePBX menyimpan setelan di database. Saat kamu mengklik **Apply Config**,
FreePBX membuat `pjsip.conf`, `extensions.conf`, dan file lainnya dari setelan
itu, lalu me-reload Asterisk. Asterisk di bawahnya adalah program yang sama
dengan yang kamu kenal.

| Di buku ini | Di FreePBX |
|---|---|
| `[101]` dengan tiga section | *Extensions* |
| `pjsip.d/provider.conf` | *Trunks* |
| `out-local`, `out-mobile` | *Outbound Routes*, dengan dial pattern |
| `incoming.conf` | *Inbound Routes* |
| `GotoIfTime` | *Time Conditions* dan *Time Groups* |
| `ringgroups.conf` | *Ring Groups* |
| `queues.conf` | *Queues* |
| `ivr.conf` | *IVR* |
| 75XX | *System Recordings* |
| `confbridge.conf` | *Conferences* |

Setelah buku ini, kebanyakan halamannya bisa langsung kamu pahami, karena kamu
tahu kegunaannya.

## Perlukah kamu memakainya?

| | File-mu sendiri | FreePBX |
|---|---|---|
| Perubahan oleh orang yang tidak mengenal Asterisk | sulit | mudah |
| Kamu memahami setiap baris | ya | tidak, ada beberapa ribu baris yang dibuat otomatis |
| Keinginan yang tidak biasa | tanpa batas | sebatas yang ditawarkan module |
| Riwayat perubahan | dengan Git, sederhana | backup |
| Permukaan serangan | Asterisk dan SSH | ditambah server web, PHP, database |
| Pembaruan | `apt upgrade` | `apt upgrade`, dan module FreePBX |

FreePBX adalah pilihan yang baik kalau beberapa orang mengubah setelan, atau
kalau kamu menyerahkan sistemnya kepada pelanggan. File-mu sendiri adalah
pilihan yang baik untuk sistem kecil yang jarang berubah, dan untuk semua
kebutuhan khusus.

Jangan mencampur keduanya. FreePBX menimpa file yang kamu edit dengan tangan.

## Pakai mesin terpisah

FreePBX 17 diinstal oleh script yang membutuhkan server **Debian 12 yang
masih baru** di PC 64-bit. Script itu tidak mendukung Ubuntu, dan menginstal
Asterisk, server web, dan database-nya sendiri. Jadi jangan menjalankannya di
server yang sudah kamu bangun. Buat mesin virtual baru:

| Setelan | Nilai |
|---|---|
| Sistem | Debian 12, tanpa desktop |
| Memori | 4096 MB |
| Disk | 40 GB |
| Jaringan | bridged adapter, alamat tetap yang masih bebas |

Debian 12 memakai `/etc/network/interfaces` untuk alamatnya, bukan netplan.
Beri server nama lengkap dengan domain saat instalasi, misalnya
`freepbx.example.com`. Script-nya berhenti kalau nama itu tidak ada.

## Menginstal

Login sebagai root di server baru. Unduh script-nya, **baca**, lalu jalankan:

    # wget https://github.com/FreePBX/sng_freepbx_debian_install/raw/master/sng_freepbx_debian_install.sh -O /tmp/sng_freepbx_debian_install.sh
    # less /tmp/sng_freepbx_debian_install.sh
    # bash /tmp/sng_freepbx_debian_install.sh

Script ini menambahkan sumber paket, menginstal Asterisk 22 beserta semua
pendukungnya, dan butuh waktu setengah jam sampai satu jam. Log-nya ada di
`/var/log/pbx/`.

::: warn
Script yang berjalan sebagai root bisa melakukan apa saja. Itu berlaku untuk
script ini dan untuk setiap script lain yang kamu temukan. Lihat apa yang
diunduhnya dan dari mana, dan jalankan hanya di mesin yang tidak berisi hal
lain.
:::

Lalu buka `http://` diikuti alamat server di browser, dan buat administrator
dengan password yang panjang.

## Langkah pertama

Urutannya sama seperti di buku ini:

1. *Extensions*: buat dua extension PJSIP, hubungkan dua telepon, lalu
   menelepon.
2. *Trunks*: satu trunk berjenis `pjsip`, dengan data dari provider-mu.
3. *Outbound Routes*: satu untuk setiap jenis nomor. *Prefix* adalah angka 9
   yang dihilangkan, *match pattern* adalah sisanya, misalnya `NXXXXX.`.
4. *Inbound Routes*: nomormu, dan ke mana panggilannya diarahkan.

**Apply Config** berwarna merah di bagian atas berarti sebuah perubahan sudah
disimpan, tapi Asterisk belum mengetahuinya. Lupa mengkliknya adalah kesalahan
yang paling umum.

## Lihat di balik permukaan

Semua alatmu tetap berfungsi. FreePBX tidak punya Asterisk yang berbeda:

    # asterisk -rvvv
    # asterisk -rx "pjsip show endpoints"
    # asterisk -rx "dialplan show from-internal"

Panggilan dari telepon dimulai di `from-internal`, dan panggilan dari trunk di
`from-trunk`. Sebagian besar file yang dibuat otomatis punya `_additional` di
namanya, tapi tidak semuanya, misalnya `pjsip.endpoint.conf`. Yang menentukan
adalah teks di bagian atas, yang menyebutkan bahwa kamu tidak boleh mengedit
file itu. File yang
berakhiran `_custom.conf` disediakan untuk tambahanmu sendiri dan tidak
ditimpa. Extension buatanmu sendiri ditaruh di `extensions_custom.conf`, di
context `[from-internal-custom]`.

## Lindungi

Bab 30 berlaku dua kali lipat, karena ada antarmuka web:

- Jangan pernah membuat antarmuka web bisa dijangkau dari internet. Izinkan
  hanya jaringan kantor atau VPN.
- Nyalakan module *Firewall* milik FreePBX. Jangan memakai `ufw` pada saat
  yang sama.
- Instal pembaruan module: *Admin, Module Admin*, atau di baris perintah
  `fwconsole ma upgradeall`.
- Hapus module yang tidak kamu pakai.

::: try-this
Buat ring group di FreePBX. Lalu temukan di dialplan dengan `dialplan show`
dan bandingkan dengan milikmu sendiri dari Bab 25. Ada berapa baris, dan apa
yang dilakukan baris-baris tambahannya?
:::

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Tentukan

Sebuah sekolah dengan 15 telepon, sebuah hotel dengan 80 kamar yang
resepsionisnya mengganti nama setiap hari, dan sebuah bengkel dengan tiga
telepon. FreePBX atau file-mu sendiri? Beri satu alasan untuk masing-masing.

### Soal 2 — Terjemahkan

Tulis bagaimana kamu akan menyiapkan meja dukungan dari proyek Bagian 6 di
FreePBX: halaman mana saja, dan dalam urutan apa?

### Tantangan — Dua dunia

Di FreePBX, tambahkan extension yang menyebutkan waktu, di
`extensions_custom.conf`. Apakah extension itu tetap ada setelah **Apply
Config**? Apakah tetap ada setelah pembaruan?
:::

Kamu sudah sampai di proyek terakhir:
[PBX kantor](project-06-office-pbx.html).
