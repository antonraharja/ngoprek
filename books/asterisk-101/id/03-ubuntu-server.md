# 03. Ubuntu Server dan alamat tetap

Sistem telepon butuh komputer yang selalu menyala dan alamatnya selalu sama.
Di bab ini kamu menginstal Ubuntu Server 26.04 di mesin virtual, memberinya
alamat 192.168.1.12, dan mengatur jamnya.

**Mesin virtual** adalah komputer yang disimulasikan oleh sebuah program.
Mesin ini punya disk, memori, dan kartu jaringan sendiri. Kalau kamu
merusaknya, hapus saja dan mulai lagi. Instalasi di PC cadangan caranya sama
mulai dari "Instal Ubuntu Server": tulis file ISO ke USB stick dan nyalakan PC
dari situ.

## Unduh dua hal

1. **VirtualBox** dari <https://www.virtualbox.org/wiki/Downloads>. Pilih
   paket untuk Windows dan instal dengan jawaban default.
2. **Ubuntu Server 26.04 LTS** dari <https://ubuntu.com/download/server>.
   Hasilnya adalah file ISO, yaitu image sebuah disc instalasi.

LTS berarti long-term support, dukungan jangka panjang: rilis ini mendapat
perbaikan keamanan selama lima tahun.

## Buat mesin virtual

Di VirtualBox, klik **New** dan isi:

| Pengaturan | Nilai |
|---|---|
| Name | `pbx` |
| ISO image | file yang kamu unduh |
| Unattended installation | nonaktif, kalau ditawarkan |
| Memory | 2048 MB |
| Processors | 2 |
| Disk | 20 GB |

Lalu buka **Settings**, masuk ke **Network**, dan ubah *Attached to* dari
**NAT** menjadi **Bridged Adapter**. Pilih kartu jaringan yang dipakai
komputermu untuk internet.

::: warn
Jangan lewatkan pengaturan jaringan ini. Dengan NAT, mesin virtual
bersembunyi di belakang komputermu, dan telepon tidak bisa menjangkaunya.
Dengan bridged adapter, mesin virtual menjadi perangkat di jaringanmu seperti
perangkat lainnya.
:::

## Instal Ubuntu Server

Nyalakan mesinnya. Installer-nya memakai keyboard: tombol panah untuk
berpindah, Spasi untuk memilih, Enter untuk mengonfirmasi. Terima yang
disarankan, kecuali:

- **Your name, server name, username, password.** Buku ini memakai `pbx`
  sebagai nama server dan `budi` sebagai username. Pakai username-mu sendiri
  di setiap tempat kamu melihat `budi`.
- **Install OpenSSH server.** Pilih ini. Bab 4 membutuhkannya.
- **Featured server snaps.** Jangan pilih apa pun.

Setelah selesai, pilih **Reboot Now**. Kalau kamu diminta mengeluarkan media
instalasi, tekan Enter. Lalu login dengan username dan password-mu. Password
tidak terlihat saat kamu mengetiknya.

Instal pembaruannya:

```bash
sudo apt update
sudo apt upgrade
```

## Lihat jaringannya

```bash
ip -br address
```

Output:

    lo               UNKNOWN        127.0.0.1/8 ::1/128
    enp0s3           UP             192.168.1.107/24 ...

`lo` adalah server yang berbicara dengan dirinya sendiri. `enp0s3` adalah
kartu jaringannya. Nama dan alamat di tempatmu bisa berbeda. Alamat itu
datang dari router, lewat layanan bernama **DHCP**, dan bisa berubah setelah
restart. Telepon harus tahu di mana server-nya, jadi server butuh alamat yang
tetap sama.

Cari alamat router:

```bash
ip route | grep default
```

Output:

    default via 192.168.1.1 dev enp0s3 proto dhcp src 192.168.1.107 metric 100

Angka setelah `via` adalah **gateway**, jalan keluar dari jaringanmu.

`/24` berarti 24 bit pertama, yaitu tiga angka pertama, sama untuk setiap
perangkat di jaringan ini: 192.168.1.*apa saja*. Perangkat dengan tiga angka
pertama yang sama saling terhubung secara langsung.

## Pilih alamat

Kamu butuh alamat kosong yang tidak dibagikan router ke perangkat lain:

1. Buka halaman pengaturan router di browser, biasanya `http://` diikuti
   alamat gateway. Pengaturan DHCP menampilkan rentangnya, misalnya
   192.168.1.100 sampai 192.168.1.200.
2. Pilih alamat di luar rentang itu dengan tiga angka pertama yang sama. Buku
   ini memakai **192.168.1.12**.
3. Pastikan tidak ada yang menjawab di alamat itu: `ping -c 3 192.168.1.12`
   seharusnya melaporkan `100% packet loss`.

Kalau jaringanmu misalnya 192.168.0.x, pilih 192.168.0.12 dan ganti alamatnya
di seluruh buku ini.

## Atur alamat tetap

Ubuntu menyimpan pengaturan jaringannya di `/etc/netplan/`. File di sana
dibaca menurut urutan abjad, dan file yang belakangan menimpa file
sebelumnya. Installer sudah menulis satu file yang diawali `50-cloud-init`.
Buat file kedua:

```bash
sudo nano /etc/netplan/50-office.yaml
```

Ketik ini, dengan nama kartu dan alamatmu sendiri. File ini juga ada di
`exercises/03/50-office.yaml`.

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

Indentasi berpengaruh di file YAML. Pakai dua spasi untuk setiap tingkat dan
jangan pernah memakai tombol Tab. `nameservers` adalah server yang
menerjemahkan nama seperti `ubuntu.com` menjadi alamat. Di rumah, router yang
melakukannya.

Hanya root yang boleh membaca file ini, kalau tidak `netplan` akan mengeluh.
Setelah itu coba:

```bash
sudo chmod 600 /etc/netplan/50-office.yaml
sudo netplan try
```

`netplan try` beralih ke pengaturan baru dan menunggu 120 detik. Tekan Enter
untuk mempertahankannya. Kalau kamu tidak melakukan apa-apa, misalnya karena
koneksinya putus, pengaturan lama dikembalikan.

Periksa hasilnya:

```bash
ip -br address
ping -c 3 192.168.1.1
ping -c 3 ubuntu.com
```

`ping` pertama menguji jaringanmu sendiri, yang kedua menguji jalan ke
internet dan penerjemahan nama.

::: note
Kalau `ip -br address` menampilkan dua alamat di kartu itu, yang lama adalah
sisa dari sebelumnya. Alamat itu hilang setelah `sudo reboot`.
:::

## Atur jam

Jam server muncul di catatan panggilan, pesan voicemail, dan file log, dan
dialplan memakainya untuk menentukan apakah kantor sedang buka. Atur zona
waktumu:

```bash
timedatectl list-timezones | grep Asia
sudo timedatectl set-timezone Asia/Jakarta
timedatectl
```

Cari `System clock synchronized: yes` di output-nya. Server mencocokkan
jamnya dengan server waktu di internet, jadi kamu tidak perlu mengaturnya
secara manual.

## Ambil snapshot

VirtualBox bisa menyimpan keadaan mesin. Matikan mesinnya dengan
`sudo poweroff`, pilih mesinnya, buka **Snapshots**, dan klik **Take**. Beri
nama `clean server`. Kalau nanti ada yang salah, kamu bisa kembali ke titik
ini dalam satu menit.

::: try-this
Buat file di direktori home dengan `touch test.txt`, ambil snapshot kedua,
hapus file itu, lalu pulihkan snapshot-nya. Apakah file itu kembali?
:::

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| Mesin virtual tidak mau menyala dan menyebut VT-x atau AMD-V | Aktifkan virtualisasi di pengaturan BIOS komputer. |
| `ip -br address` tidak menampilkan alamat | Pengaturan jaringan di VirtualBox, dan kabel atau Wi-Fi komputer. |
| `ping 192.168.1.1` berhasil, `ping ubuntu.com` tidak | `nameservers` dan `via` di file netplan. |
| `netplan try` mencetak error dengan nomor baris | Indentasi baris itu, dan `/24`. |
| Jaringan bridged lewat Wi-Fi tidak memberi koneksi | Sebagian driver Wi-Fi tidak mendukungnya. Pakai kabel. |

## PR

::: homework
### Soal 1 — Gambar jaringanmu

Di atas kertas, gambar router, komputermu, mesin virtual, dan teleponmu.
Tulis alamat masing-masing di sebelahnya. Tandai alamat mana yang tetap dan
mana yang berasal dari DHCP.

### Soal 2 — Temukan kesalahannya

File `exercises/03/homework/01-find-the-mistakes.yaml` seharusnya memberi
sebuah server alamat 192.168.1.12 dengan router 192.168.1.1. Ada empat
kesalahan di dalamnya. Temukan dengan membaca, tanpa mencoba file itu.

### Tantangan — Jaringan yang sama atau bukan?

Mana dari alamat berikut yang bisa dijangkau server di 192.168.1.12/24 tanpa
router?

1. 192.168.1.200
2. 192.168.2.12
3. 10.0.0.12
4. 192.168.1.1
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](03-ubuntu-server-solutions.html).
