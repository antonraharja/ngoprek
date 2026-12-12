# Asterisk 101

Buku ini menunjukkan cara membangun sistem telepon kantor dengan Asterisk,
perangkat lunak telepon open source. Kamu mulai dari server kosong dan
berakhir dengan sistem yang berfungsi: telepon di beberapa departemen,
panggilan ke dan dari dunia luar, menu suara, queue, voicemail, ruang
konferensi, catatan panggilan, enkripsi, dan firewall. Kamu tidak perlu tahu
apa pun tentang telepon kantor. Pengalaman memakai baris perintah akan
membantu, tapi Bab 2 membahas perintah-perintah yang dipakai buku ini.

Buku ini memakai Asterisk 22, rilis dengan dukungan jangka panjang, yang
diinstal dari paket Ubuntu Server 26.04. Telepon dihubungkan dengan PJSIP,
driver SIP di versi Asterisk saat ini. Tutorial lama memakai file bernama
`sip.conf` dan perintah yang diawali `sip`. Keduanya milik driver yang sudah
dihapus di Asterisk 21, jadi tidak berfungsi di sini.

## Susunan buku ini

Buku ini dibagi menjadi tujuh bagian. Setiap bagian diakhiri dengan sebuah
proyek yang hanya memakai hal-hal yang sudah diajarkan sampai saat itu.

- **Bagian 1.** Persiapan: apa yang dilakukan sistem telepon, baris perintah
  Linux, server dengan alamat tetap, akses jarak jauh dengan SSH.
- **Bagian 2.** Panggilan pertama: menginstal Asterisk, menghubungkan
  telepon, panggilan antartelepon, console Asterisk.
- **Bagian 3.** Dialplan: extension dan priority, pattern dan variabel,
  template dan file yang di-include, izin, dan keputusan yang bergantung pada
  waktu, nilai yang tersimpan, atau hasil sebuah panggilan.
- **Bagian 4.** Mencari masalah: file log, membaca pesan SIP, dan panggilan
  tanpa suara.
- **Bagian 5.** Dunia luar: menghubungkan dua server, registrasi ke provider,
  aturan untuk panggilan keluar, dan saluran analog dengan DAHDI.
- **Bagian 6.** Layanan: catatan panggilan, prompt rekaman, musik tunggu,
  ruang konferensi, ring group, queue, menu suara, voicemail, video.
- **Bagian 7.** Menjalankannya dengan aman: menutup yang tidak dipakai,
  panggilan terenkripsi, memblokir penyerang, FreePBX, dan proyek akhir yang
  menggabungkan semuanya.

## Susunan setiap bab

- Penjelasan singkat tentang satu topik.
- File konfigurasi dari folder `exercises/` yang kamu salin ke server, kamu
  baca, dan kamu ubah.
- Beberapa kotak **Coba ini**, percobaan kecil untuk langsung dilakukan.
- Bagian **PR** dengan beberapa soal dan satu **Tantangan** opsional.
- Halaman terpisah berisi solusi PR yang menjelaskan cara memikirkan setiap
  soal sebelum menunjukkan jawabannya.

## Yang kamu butuhkan

- Komputer dengan Windows 10 atau 11, memori 8 GB, dan ruang disk kosong
  25 GB. Server berjalan di komputer itu sebagai mesin virtual. PC cadangan
  untuk server juga bisa.
- Dua atau tiga perangkat untuk dijadikan telepon: program di komputer,
  aplikasi di ponsel, atau telepon meja yang mendukung SIP.
- Jaringan tempat kamu boleh memasang server dan memilih alamatnya, misalnya
  di rumah.
- Untuk Bagian 5, mesin virtual kedua. Mesin ini berperan sebagai kantor
  cabang dan sebagai perusahaan telepon, jadi kamu tidak butuh akun berbayar.

Semua konfigurasi dan output di buku ini berasal dari server Asterisk 22 yang
benar-benar berjalan, kecuali kalau halamannya menyebutkan lain. Nama dan
nomor telepon adalah karangan, dan alamat diambil dari rentang alamat privat
atau rentang untuk dokumentasi.

::: warn
Jangan menghubungkan server latihan ke saluran telepon sungguhan atau
provider berbayar sebelum Bagian 7. Server yang bisa membuat panggilan
berbayar tapi tidak dilindungi akan ditemukan dan disalahgunakan dalam
hitungan jam, dan kamu yang menanggung tagihannya.
:::

Kalau kamu sudah punya server Linux dan sudah mengenal SSH, langsung saja ke
[Bab 5](05-installing-asterisk.html), yang menginstal Asterisk. Salin dulu file
latihannya ke server, seperti di [Bab 4](04-remote-access-ssh.html).
