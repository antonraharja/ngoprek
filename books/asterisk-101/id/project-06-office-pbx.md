# Proyek akhir: PBX kantor

Kamu membangun server telepon yang lengkap dari mesin kosong, menurut
rencanamu sendiri, dan menyerahkannya dalam keadaan yang memungkinkan orang
lain merawatnya.

## Apa yang harus dibuat

Mulai dengan Ubuntu Server yang masih baru. Ambil rencana yang kamu tulis di
[proyek Bagian 1](project-00-office-plan.html), perbaiki hal-hal yang sekarang
kamu lihat secara berbeda, lalu bangun. Sistemnya harus punya:

**Telepon dan izin**

- Minimal empat telepon dalam tiga kelompok, dengan template.
- Tabel siapa boleh menelepon apa, dan context yang sesuai dengan tabel itu.
- Nomor darurat dari setiap telepon.

**Dunia luar**

- Sebuah trunk. Provider latihan dari Bab 18 sudah cukup.
- Panggilan masuk yang sampai ke menu atau meja dukungan.
- Panggilan keluar dengan batas, dan PIN atau blokir untuk negara lain.

**Layanan**

- Voicemail untuk setiap orang.
- Queue atau ring group, ruang konferensi, serta prompt dan musik tunggumu
  sendiri.

**Keamanan**

- Hanya module yang kamu butuhkan, dan firewall.
- Panggilan terenkripsi antara telepon dan server.
- Fail2ban, dengan jaringanmu sendiri di `ignoreip`.
- Tidak ada `CHANGE-ME` di mana pun.

**Operasional**

- File log yang dirotasi.
- Backup setiap malam, dengan salinan di komputer lain, yang pernah kamu
  restore sekali.
- Satu halaman dokumentasi.

## File

Di `projects/06-office-pbx/`:

- `projects/06-office-pbx/check.sh`: menguji server dan mencetak sebuah
  daftar.
- `projects/06-office-pbx/finished/etc-asterisk/`: konfigurasi lengkap untuk
  kantor contoh, disusun dari semua bab. Pakai sebagai pembanding.

Jalankan pemeriksaannya di server:

```bash
sudo bash projects/06-office-pbx/check.sh
```

Output:

    --- Services
    ok    asterisk is running
    ok    asterisk starts after a reboot
    ok    fail2ban is running
    ok    the asterisk jail is on
    ok    the firewall is on
    --- Configuration
    ok    no CHANGE-ME is left in /etc/asterisk
    ok    configuration files are not readable by everyone
    ok    the security log is being written
    --- Network
    ok    listening: tcp 0.0.0.0:5061
    ok    listening: udp 0.0.0.0:5060
    ok    port 4569 is closed
    ok    port 2727 is closed
    ok    port 4520 is closed
    ok    port 5000 is closed
    --- Phones and trunks
    ok    2 phones can be reached
    ok    registered with the provider

    All checks passed.

`FAIL` bukan bencana. Hasil itu memberitahumu apa yang perlu dibaca lagi.

## Urutan yang baik

Uji setelah setiap langkah dan buat snapshot saat berhasil.

1. Ubuntu, alamat tetap, SSH dengan kunci (Bab 3 dan 4).
2. Asterisk, `logger.conf`, `modules.conf`, `rtp.conf` (5, 14, 16, 30).
3. Firewall (30). Dari awal, bukan di akhir.
4. Sertifikat dan telepon (31, 11).
5. Dialplan internal (12, 13).
6. Trunk, panggilan masuk dan keluar (18, 19).
7. Prompt, musik, queue, konferensi, voicemail (22 sampai 28).
8. Meja dukungan (proyek Bagian 6).
9. Catatan panggilan (21), kalau kamu ingin laporan.
10. Fail2ban (32), backup (proyek Bagian 2), script pemeriksaan.

## Halaman dokumentasi

Tulis untuk orang yang belum pernah melihat server-nya:

- Alamatnya, cara login, dan siapa yang punya kunci.
- Tabel extension.
- Nama provider, nomor teleponnya untuk melaporkan masalah, dan nomor
  pelanggan. **Bukan** password-nya.
- Cara menambahkan telepon, langkah demi langkah.
- Di mana backup disimpan, dan cara me-restore salah satunya.
- Apa yang harus dilakukan saat tidak ada yang bisa menelepon: tiga perintah
  pertama.

## Petunjuk

- Salin sebuah file hanya kalau kamu tahu apa yang dilakukannya. Kalau kamu
  menyalin semuanya sekaligus dan gagal, kamu tidak akan tahu harus mencari di
  mana.
- `/var/log/asterisk/messages.log` setelah setiap restart.
- Kalau pemeriksaan mengatakan tidak ada telepon yang bisa dijangkau, lihat
  firewall dulu: 5061/tcp.
- Di konfigurasi yang sudah jadi, `res_odbc.conf` dan `cdr_adaptive_odbc.conf`
  membutuhkan database dari Bab 21. Jangan sertakan keduanya kalau kamu tidak
  memakainya.

## Nilai tambah

- Tambahkan kantor cabang dengan trunk dari Bab 17 lewat VPN WireGuard.
- Simpan `/etc/asterisk` di version control dengan Git, *tanpa* password.
  Bagaimana kamu memisahkannya?
- Pantau server dari luar: script di mesin kedua yang memanggil
  `pjsip show registrations` lewat SSH dan mengirim pesan saat provider tidak
  terhubung.

## Selesai?

Berikan dokumentasinya kepada seorang teman dan matikan server-nya. Bisakah
mereka menghidupkannya kembali tanpa bertanya kepadamu? Kalau bisa, kamu tidak
hanya membangun sistem telepon, tapi sistem telepon yang bisa dipakai.

Mulai dari sini, sumber terbaik adalah dokumentasi resmi di
<https://docs.asterisk.org>. Setelah buku ini kamu bisa membacanya: kamu tahu
apa itu endpoint, context, dan channel, dan cara mencari tahu apa yang sedang
dilakukan server-mu.
