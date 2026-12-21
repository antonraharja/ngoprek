# 04. Akses jarak jauh dengan SSH

Jendela mesin virtual itu kecil dan tidak bisa salin-tempel. Server sungguhan
mungkin ada di ruangan terkunci, atau di kota lain. **SSH** (Secure Shell)
memberimu baris perintah server di sebuah jendela di komputermu sendiri.
Semua yang lewat di antara keduanya terenkripsi.

## Login

Windows 10 dan 11, macOS, dan Linux semuanya menyertakan perintah `ssh`. Di
Windows, buka **Terminal** atau **PowerShell** dan ketik:

```bash
ssh budi@192.168.1.12
```

`budi` adalah username di server, 192.168.1.12 alamatnya. Pertama kali,
kamu ditanya apakah kamu memercayai server ini:

    The authenticity of host '192.168.1.12 (192.168.1.12)' can't be established.
    ED25519 key fingerprint is SHA256:...
    Are you sure you want to continue connecting (yes/no/[fingerprint])?

Ketik `yes`. Komputermu mengingat fingerprint itu, dan memperingatkanmu kalau
nanti ada server lain yang menjawab di alamat ini. Lalu ketik password-mu.
Prompt berubah menjadi `budi@pbx`: sekarang perintah berjalan di server.
`exit` menutup koneksi.

::: note
Kalau kamu menginstal ulang server, fingerprint-nya berubah dan `ssh` menolak
terhubung. Hapus yang lama dengan `ssh-keygen -R 192.168.1.12`.
:::

Mulai sekarang, perintah di buku ini diketik di server, lewat SSH.

### Benarkah ini serverku?

Kebanyakan orang mengetik `yes` tanpa melihat. Kamu bisa memeriksanya.
Login di layar mesin virtual dan tampilkan fingerprint-nya di sana:

```bash
ssh-keygen -lf /etc/ssh/ssh_host_ed25519_key.pub
```

Output:

    256 SHA256:HmpUHxmQ62DL3sEKZaDyDQHU60XtH9LkVBZMQydRGx8 root@pbx (ED25519)

Isinya harus sama dengan yang ditampilkan `ssh` sebelum kamu mengetik
`yes`. Kalau nanti berubah, `ssh` menolak terhubung:

    @    WARNING: REMOTE HOST IDENTIFICATION HAS CHANGED!     @
    ...
    The fingerprint for the ED25519 key sent by the remote host is
    SHA256:HmpUHxmQ62DL3sEKZaDyDQHU60XtH9LkVBZMQydRGx8.
    ...
    Host key verification failed.

Ada penyebab yang tidak berbahaya: kamu menginstal ulang server, atau mesin
lain sekarang memakai alamat ini. Kalau bukan keduanya, jangan hapus
fingerprint yang lama dan jangan ketik password-mu. Bandingkan dulu di
layar server itu sendiri.

## Key sebagai pengganti password

Password bisa ditebak. Server di internet menerima percobaan login sepanjang
hari. **Key pair**, sepasang kunci, lebih kuat dan lebih nyaman:

- **Private key** tetap di komputermu. Jangan pernah memberikannya kepada
  siapa pun.
- **Public key** ditaruh di server. Ini bukan rahasia.

Server mengizinkan masuk siapa pun yang bisa membuktikan bahwa dia punya
private key-nya. Buat sepasang key di komputermu sendiri:

    ssh-keygen -t ed25519

Tekan Enter untuk menerima nama file-nya. Lalu ketik **passphrase**, password
yang melindungi key itu kalau ada yang menyalin file-nya.

Taruh public key di server. Di Windows, di PowerShell:

    type $env:USERPROFILE\.ssh\id_ed25519.pub | ssh budi@192.168.1.12 "mkdir -p .ssh && cat >> .ssh/authorized_keys && chmod 700 .ssh && chmod 600 .ssh/authorized_keys"

Di macOS dan Linux:

    ssh-copy-id budi@192.168.1.12

Login lagi. Sekarang `ssh` meminta passphrase milik key, bukan password
server.

## Kalau key tidak berfungsi

Komputermu hanya mengatakan ini, apa pun penyebabnya:

    budi@192.168.1.12: Permission denied (publickey,password).

Server tidak memberi tahu orang asing lebih dari itu. Penyebabnya ada di
log server sendiri. Login dengan password atau di layar server, lalu
jalankan `journalctl -u ssh -n 20`. Contohnya:

    Authentication refused: bad ownership or modes for file /home/budi/.ssh/authorized_keys
    Connection closed by authenticating user budi 192.168.1.101 port 40386 [preauth]

Kami membuat setiap kesalahan ini satu kali:

| Di log server | Kesalahannya |
|---|---|
| `bad ownership or modes for file .../authorized_keys` | Orang lain boleh menulis ke file itu. `chmod 600 .ssh/authorized_keys` |
| `bad ownership or modes for directory /home/budi` | Orang lain boleh menulis ke direktori home. `chmod 750 /home/budi` |
| `Could not open user 'budi' authorized keys ...: Permission denied` | File itu milik `root`, karena dibuat dengan `sudo`. `sudo chown budi:budi .ssh/authorized_keys` |
| `Invalid user bodi` | Username-nya salah ketik. |
| hanya `Connection closed by authenticating user budi` | Server tidak mengenal key itu. Key-nya belum pernah disalin, atau barisnya terpotong menjadi beberapa baris saat ditempel. |

Yang kedua sering mengejutkan: file-nya sudah benar, tapi siapa pun yang boleh
menulis ke direktorinya bisa menaruh file lain sebagai gantinya. Karena itu
`ssh` menolak.

Satu kesalahan ada di sisimu. Kalau orang lain boleh membaca *private* key,
`ssh` menampilkan `UNPROTECTED PRIVATE KEY FILE!` dan tidak memakainya. Di
macOS dan Linux, `chmod 600 ~/.ssh/id_ed25519` memperbaikinya.

Untuk melihat key mana yang ditawarkan komputermu, tambahkan `-v`:

    ssh -v budi@192.168.1.12
    ...
    debug1: Offering public key: /home/budi/.ssh/id_ed25519 ED25519 SHA256:xvq3jTR0...
    debug1: Server accepts key: /home/budi/.ssh/id_ed25519 ED25519 SHA256:xvq3jTR0...

Kalau baris `debug1` yang kedua tidak ada, server tidak menerima key itu.

::: note
Setelah beberapa percobaan gagal, jawabannya berubah menjadi
`Connection closed by 192.168.1.12 port 22`, walaupun kesalahannya sudah kamu
perbaiki. Server membuat alamatmu menunggu. Di pengujian kami 18 detik setelah
kegagalan keempat. Log-nya menyebut `penalty: failed authentication`. Tunggu
satu menit, lalu coba lagi.
:::

## Nama pendek

Kamu tidak perlu mengetik alamatnya setiap kali. Di komputermu sendiri, buat
file `config` (tanpa ekstensi) di folder `.ssh` di dalam folder home kamu,
dengan isi dari `exercises/04/ssh-config.txt` ini:

    Host pbx
        HostName 192.168.1.12
        User budi
        IdentityFile ~/.ssh/id_ed25519

Sekarang `ssh pbx` sudah cukup.

::: warn
Notepad suka menyimpan file itu sebagai `config.txt`, yang diabaikan `ssh`.
Di dialog penyimpanan, pilih *All files* sebagai tipenya.
:::

## Menyalin file

`scp` menyalin file lewat SSH. Bagian sebelum titik dua adalah server, bagian
setelahnya adalah path di sana. Jalankan ini di komputermu sendiri:

    scp pjsip.conf pbx:              (dari komputermu ke server)
    scp pbx:/etc/hostname .          (dari server ke komputermu)
    scp -r exercises pbx:            (satu folder penuh)

Unduh file latihan buku ini dari [halaman pertama](../index.html), ekstrak
file zip-nya, buka terminal di folder itu, dan salin semuanya ke server:

    scp -r exercises projects pbx:

Di server, `ls` sekarang seharusnya menampilkan `exercises` dan `projects`.
Perintah di bab-bab berikutnya dimulai dari direktori home kamu dan memakai
folder-folder ini.

`scp` login sebagai `budi`, yang tidak boleh menulis ke `/etc/asterisk`.
Karena itu file masuk ke direktori home dulu, lalu dari situ dipasang ke
tempatnya dengan `sudo install`.

## Matikan login dengan password

Kalau key sudah berfungsi, password tidak diperlukan lagi. File
`exercises/04/10-keys-only.conf` mematikannya:

```ini
PasswordAuthentication no
KbdInteractiveAuthentication no
PermitRootLogin no
```

Di server:

```bash
sudo install -m 644 exercises/04/10-keys-only.conf /etc/ssh/sshd_config.d/
sudo sshd -t
sudo systemctl reload ssh
```

`sshd -t` memeriksa konfigurasinya. Tidak ada output berarti tidak ada error.

::: warn
Biarkan jendela ini terbuka. Buka jendela kedua dan periksa apakah `ssh pbx`
masih berfungsi. Kalau tidak, pakai jendela pertama untuk menghapus file itu
dan reload lagi. Dengan mesin virtual, kamu selalu bisa login di layarnya
sendiri. Dengan server di kota lain, tidak bisa.
:::

### Mengapa nama file-nya diawali 10

`sshd` membaca file-file di `sshd_config.d` menurut abjad, dan nilai
**pertama** yang ditemukan untuk sebuah opsi yang berlaku. Installer Ubuntu
mungkin sudah menaruh file bernama `50-cloud-init.conf` di sana, dengan baris
`PasswordAuthentication yes`. Kami mencoba kedua urutannya:

| File-mu | Juga ada | Password |
|---|---|---|
| `10-keys-only.conf` | `50-cloud-init.conf` | mati |
| `90-keys-only.conf` | `50-cloud-init.conf` | **aktif** |

Pada kasus kedua, `sshd -t` tidak melaporkan apa pun, karena kedua file-nya
benar. `sshd -T`, dengan T besar, menampilkan nilai yang dipakai:

```bash
sudo sshd -T | grep -E '^(passwordauth|permitroot)'
```

Output:

    permitrootlogin no
    passwordauthentication no

Opsi yang salah ketik adalah error, dan `sshd -t` menyebut file dan barisnya:

```bash
sudo sshd -t
```

Output:

    /etc/ssh/sshd_config.d/20-typo.conf: line 1: Bad configuration option: PasswordAuthentification
    /etc/ssh/sshd_config.d/20-typo.conf: terminating, 1 bad configuration options

Perbaiki dulu sebelum kamu me-reload.

## Lihat siapa yang mencoba masuk

Setiap login dicatat:

```bash
journalctl -u ssh | grep -E 'Accepted|Failed|Invalid'
```

Jalankan perintah itu, lalu coba login dengan username yang salah dan
jalankan lagi. Kamu juga akan membaca log seperti ini untuk Asterisk, di
Bab 14 dan Bab 32.

## PR

Bab ini tidak punya halaman solusi. Kamu tahu hasilnya benar kalau sudah
berfungsi.

::: homework
### Soal 1 — Pergi dan pulang

Tulis file teks di komputermu, salin ke server, tambahkan satu baris di sana
dengan `nano`, lalu salin kembali.

### Soal 2 — Key cadanganmu

Apa yang terjadi kalau komputermu rusak dan key-nya hilang? Cari jalan untuk
kembali masuk ke server *sebelum* kamu membutuhkannya, dan catat caranya.

### Tantangan — Login dari ponselmu

Instal aplikasi SSH di ponselmu, buat key *di aplikasi itu*, dan tambahkan
public key-nya ke `.ssh/authorized_keys` di server. File itu berisi satu key
per baris. Jangan menyalin private key komputermu ke ponsel: kalau ponselnya
hilang, kamu ingin cukup menghapus satu baris, bukan mengganti semua key.
:::

Lanjutkan ke [proyek Bagian 1](project-00-office-plan.html).
