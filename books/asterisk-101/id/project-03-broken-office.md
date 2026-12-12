# Mini-proyek Bagian 4: Kantor yang rusak

Seseorang mengubah konfigurasi kantor lalu pergi berlibur. Tidak ada yang
bekerja sebagaimana mestinya. Tugasmu adalah mencari tahu penyebabnya, dengan
alat-alat dari bagian ini, dan memperbaikinya.

## Apa yang harus dibuat

Tidak ada yang baru. Enam kerusakan tersembunyi di file-file dalam
`projects/03-broken-office/broken/`. Perbaiki sampai setiap baris di daftar
ini benar:

| Dari | Tekan | Yang diharapkan |
|---|---|---|
| 102 | | teleponnya sudah registrasi |
| 101 | 86 | tes echo, dengan penjelasan lebih dulu |
| 101 | 5504 | gudang berdering |
| 103 | 5501 | meja depan berdering |
| 103 | 88 | waktu saat ini |
| 101 | 5500, di hari kerja jam 10:00 | meja depan berdering |
| 101 | 5500, di hari kerja jam 20:00 | sebuah pesan |

Ini keluhan dari orang-orang yang bekerja di sana:

1. "Aplikasi saya bilang login-nya gagal." (102)
2. "Saya tidak bisa menelepon siapa pun. Tidak satu nomor pun bisa." (103)
3. "Orang bilang mereka menelepon saya, tapi telepon saya tidak berdering."
   (104)
4. "Setiap nomor layanan bilang panggilannya tidak bisa diselesaikan." (101)
5. "Pelanggan mengeluh kita tutup sepanjang hari." (5500)
6. "Tes echo-nya jalan, tapi dulu ada ucapan lebih dulu." (Ini baru bisa
   kamu dengar setelah nomor 4 diperbaiki.)

## File

Di `projects/03-broken-office/`:

- `broken/`: konfigurasi dengan kerusakannya.
- `fixed/`: yang sudah diperbaiki. Bandingkan di akhir, jangan di tengah
  jalan.

Pasang file-file yang rusak dengan cara yang sama seperti di
[proyek Bagian 3](project-02-office-phone-system.html). Isi password
teleponmu dulu. Hati-hati: salah satu kerusakan ada di sebuah akun, jadi ubah
hanya baris yang diawali `password`.

## Aturan

- Untuk setiap kerusakan, tulis tiga hal: apa yang kamu lihat, di mana kamu
  mencari, dan apa penyebabnya.
- Jangan membaca file dari atas ke bawah. Mulai dari sebuah keluhan, lihat
  log-nya, dan biarkan log menuntunmu ke barisnya.
- Ubah satu hal setiap kali, reload, lalu uji.

## Petunjuk

Baca satu per satu, dan hanya kalau kamu stuck.

- Kerusakan 1: `messages.log` memberi tahu bahwa login-nya gagal, bukan
  mengapa. Bandingkan username di telepon dengan `pjsip show auths`.
- Kerusakan 2: baca notice-nya dengan teliti. Isinya memuat nama sebuah
  context.
- Kerusakan 3: `Everyone is busy/congested` punya tiga angka dalam tanda
  kurung. Apa kata log SIP tentang leg kedua?
- Kerusakan 4: `dialplan show 86@office`.
- Kerusakan 5: apa arti baris pertama 5500 kalau diucapkan dengan kata-kata?
- Kerusakan 6: cari warning pada saat panggilan terjadi.

## Yang belum bisa kamu pakai

Membandingkan kedua direktori dengan `diff -r broken fixed` itu curang.
Sebagai pemeriksaan terakhir, itulah alat yang tepat.

## Selesai?

Kamu sudah menemukan enam kerusakan dengan log, trace SIP, dan perintah
dialplan. Di server sungguhan, kamu tidak membutuhkan yang lain untuk sembilan
dari sepuluh masalah.

Kantor kecil ini tidak punya penerusan panggilan. Pasang lagi file dari Bab 13
sebelum melanjutkan:

    $ sudo install -o asterisk -g asterisk -m 640 ~/exercises/13/extensions.d/*.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

Bagian 5 keluar dari kantor:
[Bab 17](17-trunk-between-two-servers.html).
