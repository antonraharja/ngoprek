# 03. Ubuntu Server dan alamat tetap — Solusi PR

Coba setiap soal sendiri dulu, lalu bandingkan.

## Soal 1 — Gambar jaringanmu

**Soal.** Gambar jaringanmu dengan alamat setiap perangkat.

**Cara berpikir.** Setiap perangkat mendapat alamatnya dengan salah satu dari
dua cara: seseorang mengetiknya, atau router membagikannya. Windows
menampilkan alamatnya dengan `ipconfig`, ponsel di detail koneksi Wi-Fi.

**Solusi yang dikerjakan.** Untuk jaringan di buku ini:

| Perangkat | Alamat | Cara |
|---|---|---|
| Router | 192.168.1.1 | tetap |
| Mesin virtual `pbx` | 192.168.1.12 | tetap |
| Komputer | 192.168.1.104 | DHCP |
| Ponsel | 192.168.1.101 | DHCP |

**Kesalahan umum.** Menggambar mesin virtual *di belakang* komputer. Dengan
bridged adapter, mesin virtual terhubung ke router seperti perangkat lainnya.

## Soal 2 — Temukan kesalahannya

**Soal.** Temukan empat kesalahan di sebuah file netplan.

**Cara berpikir.** Telusuri file baris demi baris dan ajukan dua pertanyaan:
apakah nilainya benar, dan apakah indentasinya berada di bawah nama yang
benar?

**Solusi yang dikerjakan.**

1. `dhcp4: true` juga meminta alamat dari router. Seharusnya `false`.
2. `192.168.1.12` tidak punya panjang prefix. Seharusnya `192.168.1.12/24`.
3. Gateway `192.168.0.1` ada di jaringan yang berbeda. Seharusnya
   `192.168.1.1`.
4. `addresses` di bawah `nameservers` berada di tingkat yang sama dengan
   `nameservers`. Seharusnya di dalamnya, dua spasi lebih ke kanan.

```yaml
network:
  version: 2
  ethernets:
    enp0s3:
      dhcp4: false
      addresses:
        - 192.168.1.12/24
      routes:
        - to: default
          via: 192.168.1.1
      nameservers:
        addresses:
          - 192.168.1.1
```

**Kesalahan umum.** Melewatkan nomor 4. File-nya terlihat rapi, tapi sekarang
ada dua daftar `addresses` untuk kartu itu, dan `nameservers` yang kosong.

`netplan` menemukan kesalahan kedua dan keempat untukmu, satu per satu. Yang ketiga lebih parah:
file-nya valid, tapi server tidak punya jalan keluar.

## Tantangan — Jaringan yang sama atau bukan?

**Soal.** Alamat mana yang bisa dijangkau 192.168.1.12/24 tanpa router?

**Cara berpikir.** `/24` berarti tiga angka pertama harus sama.

**Solusi yang dikerjakan.** 1 dan 4. Yang lain diawali 192.168.2 dan 10.0.0,
jadi paket ke sana pergi ke router dulu.

**Kesalahan umum.** Tidak menyebut nomor 4 karena itu *memang* router-nya.
Server menjangkau router secara langsung. Tanpa itu, server juga tidak bisa
menjangkau yang lain.

## Selesai?

Kalau `ip -br address` menampilkan alamat tetapmu setelah restart, lanjutkan
ke [Bab 4](04-remote-access-ssh.html).
