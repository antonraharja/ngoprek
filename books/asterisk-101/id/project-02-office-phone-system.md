# Mini-proyek Bagian 3: Sistem telepon kantor

Kamu membangun sistem telepon internal sebuah kantor dari awal: empat telepon
dalam tiga kelompok, dengan izin, nomor kantor, dan penerusan panggilan.
Kerjakan tanpa melihat file dari bab-bab terakhir. Kalau kamu stuck, lihat di
sana untuk *satu* baris, bukan untuk seluruh file.

## Apa yang harus dibuat

| Telepon | Extension | Kelompok |
|---|---|---|
| 101 Front Desk | 5501 | kantor |
| 102 Office Two | 5502 | kantor |
| 103 Store | 5503 | toko |
| 104 Warehouse | 5504 | gudang |

Persyaratan:

- Semua orang bisa menelepon semua orang.
- Kalau telepon sedang sibuk, penelepon mendengar nada sibuk. Kalau tidak ada
  yang menjawab selama 20 detik, penelepon mendengar sebuah pesan.
- 5500 membuat meja depan berdering dari Senin sampai Jumat, 08:00 sampai
  17:00. Di waktu lain nomor itu memutar sebuah pesan.
- 86 adalah tes echo dan 88 menyebutkan waktu, tapi tidak untuk gudang.
- `*72` dengan sebuah extension meneruskan panggilan milik penelepon, `*73`
  mengakhirinya. Tidak untuk gudang.
- Nomor lain apa pun dengan dua digit atau lebih memutar sebuah pesan.
- Pengaturan yang sama untuk semua telepon tidak ditulis di dalam akun. Pakai
  template.

## File

Di `projects/02-office-phone-system/`:

- `starter/`: kerangka dengan semua file dan komentar TODO. `pjsip.conf` dan
  `extensions.conf` sudah lengkap.
- `finished/`: versi yang sudah jalan.

Buat backup dengan script dari proyek sebelumnya, lalu salin file-filemu ke
server:

    $ sudo sh -c 'rm /etc/asterisk/extensions.d/*.conf /etc/asterisk/pjsip.d/*.conf'
    $ cd projects/02-office-phone-system/starter
    $ sudo install -o asterisk -g asterisk -m 640 *.conf /etc/asterisk/
    $ sudo install -o asterisk -g asterisk -m 640 pjsip.d/*.conf /etc/asterisk/pjsip.d/
    $ sudo install -o asterisk -g asterisk -m 640 extensions.d/*.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "core restart now"

## Petunjuk

- Bangun dengan urutan ini: satu akun dan 86; akun-akun lainnya; panggilan
  antartelepon; pesan untuk nomor yang salah; 5500; penerusan panggilan. Uji
  setelah setiap langkah.
- Beri setiap file satu tugas.
- Untuk menguji 5500 di malam hari, ubah jam kerjanya, bukan jam server.

## Daftar uji

| Dari | Tekan | Yang diharapkan |
|---|---|---|
| 101 | 5503 | toko berdering |
| 103 | 5501, tolak di sana | nada sibuk atau sebuah pesan, tergantung teleponnya (Bab 9) |
| 101 | 5504, jangan dijawab | sebuah pesan setelah 20 detik |
| 104 | 88 | "cannot be completed" |
| 103 | 88 | waktu saat ini |
| 102 | `*725503`, lalu hubungi 5502 dari 101 | toko berdering |
| 102 | `*73`, lalu hubungi 5502 dari 101 | 102 berdering |
| 103 | 5500 | meja depan, atau sebuah pesan |
| 101 | 1234 | "cannot be completed" |

## Yang belum bisa kamu pakai

Voicemail, panggilan keluar, dan ring group. Untuk saat ini, penelepon hanya
mendapat pesan setelah 20 detik.

## Selesai?

Kalau setiap baris di daftar uji sudah sesuai harapan, lanjut ke Bagian 4, di
mana kamu belajar apa yang harus dilakukan kalau tidak sesuai:
[Bab 14](14-log-files.html).
