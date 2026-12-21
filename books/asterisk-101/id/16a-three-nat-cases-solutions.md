# 16a. Tiga panggilan melalui router — Solusi PR

Coba setiap soal sendiri dulu. Buat tabel kecil untuk setiap panggilan: contact,
`c=`, `Sent` ke, `Got` dari.

## Soal 1 — Tiga panggilan

**Soal.** Temukan pengaturan yang salah di tiga panggilan.

**Cara berpikir.** Lihat `c=` lebih dulu. Kalau salah, berhenti di sana, karena itu
bisa menyebabkan semua yang lain. Lalu lihat `Sent`, dan terakhir `Got`.

**Solusi yang dikerjakan.**

| Panggilan | `c=` | `Sent` ke | `Got` | Penyebab |
|---|---|---|---|---|
| A | publik, untuk telepon di 192.168.2.x | benar | 0 | `local_net` kurang |
| B | benar | 10.0.0.5 | 246 | `rtp_symmetric=no`, dan contact-nya menunjukkan `rewrite_contact=no` |
| C | benar | 10.0.0.5 | 0 | port RTP tidak sampai ke server |

Di panggilan A, telepon mendengar server, tapi tidak sebaliknya. Di panggilan B,
server mendengar telepon, tapi tidak sebaliknya. Di panggilan C, tidak ada yang
mendengar apa-apa.

Lihat port di panggilan C: 10198. Saat ini direkam, router hanya meneruskan 10000
sampai 10100. Panggilan yang mendapat port lebih rendah berfungsi. Itulah "sebagian
panggilan tidak bersuara" dari Bab 16.

**Kesalahan umum.** Menyalahkan `rtp_symmetric` di panggilan C, karena `Sent`
menampilkan alamat privat. Contact-nya menampilkan alamat publik, jadi pengaturan
teleponnya benar. Asterisk tidak punya paket yang bisa dipelajarinya.

## Soal 2 — Jaringan yang mana?

**Soal.** Tentukan jaringan mana yang lokal.

**Cara berpikir.** Pertanyaannya bukan "apakah alamatnya privat?" tapi "apakah
telepon itu mencapai 192.168.1.12 secara langsung?"

**Solusi yang dikerjakan.**

    local_net=192.168.1.0/24
    local_net=192.168.5.0/24
    local_net=10.8.0.0/24

Nomor 4 bukan masalah bagi `local_net`. Paketnya datang dengan alamat publik router
di rumah, dan alamat itulah yang dibandingkan Asterisk. 192.168.1.x hanya muncul di
dalam pesan, dan `rtp_symmetric` serta `rewrite_contact` yang mengurusnya.

Itu menjadi masalah kalau rekan ini memakai VPN: alamat yang sama lalu ada di kedua
sisi, dan komputernya tidak tahu yang mana yang dimaksud. Pilih jaringan yang tidak
umum untuk kantor kalau kamu masih bisa.

**Kesalahan umum.** Menulis 192.168.0.0/16 dan 10.0.0.0/8 supaya aman. Itu
berfungsi sampai ada provider atau mitra dengan alamat seperti itu yang terhubung
lewat NAT.

## Tantangan — 32 detik

**Soal.** Buktikan bahwa `ACK`-nya hilang.

**Cara berpikir.** Orang yang menutup telepon mengirim `BYE` ke server. Kalau
`ACK` tidak ada, server yang mengirim `BYE`.

**Solusi yang dikerjakan.** Nyalakan log SIP, buat panggilannya lagi, dan pakai
ladder:

```bash
sudo bash exercises/15/ladder.sh /var/log/asterisk/full.log | tail -n 20
```

Dengan `ACK` yang hilang, kamu melihat `200 OK` berkali-kali dengan nomor yang
sama, tanpa `ACK` setelahnya, dan di akhir `BYE` dengan panah *menjauh* dari
server. Lalu lihat `Contact` di `200 OK`: ke sanalah telepon mengirim `ACK`.

**Kesalahan umum.** Hanya melihat lamanya. Orang juga menutup telepon setelah 32
detik, tapi tidak setiap kali.

## Selesai?

Kamu mengenal alat-alatnya, dan kamu sudah melihat kerusakannya. Sekarang temukan
enam di antaranya di [proyek Bagian 4](project-03-broken-office.html).
