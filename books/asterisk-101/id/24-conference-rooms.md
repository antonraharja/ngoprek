# 24. Ruang konferensi

Di ruang konferensi, berapa pun jumlah orangnya bisa saling berbicara. Semua
orang menghubungi nomor yang sama. Aplikasinya bernama **ConfBridge**.

::: note
Petunjuk lama memakai `MeetMe`. Aplikasi itu membutuhkan driver DAHDI dan
sudah tidak ada di paket Ubuntu. Semua yang dulu dilakukannya bisa dilakukan
ConfBridge juga.
:::

## Ruang terbuka

    exten = _61XX,1,Answer()
        same = n,ConfBridge(${EXTEN},small-room,open-user,guest-menu)
        same = n,Hangup()

6105 adalah ruang 5. Sebuah ruang ada begitu seseorang masuk, dan hilang saat
orang terakhir keluar. Kamu tidak perlu membuatnya.

Keempat argumennya adalah nama ruang dan tiga **profil**:

| Argumen | Profil | Menentukan |
|---|---|---|
| `small-room` | bridge | tentang ruangnya: berapa orang, perekaman |
| `open-user` | user | tentang satu orang: PIN, pengumuman, hak |
| `guest-menu` | menu | tombol mana yang berfungsi selama konferensi |

Profilnya ada di `exercises/24/confbridge.conf`:

```ini
[small-room]
type=bridge
max_members=10
mixing_interval=20

; ---- User profiles: settings for one person in a room ----

; Anyone in an open room. Music plays while they are alone.
[open-user]
type=user
music_on_hold_when_empty=yes
announce_user_count=yes
```

Selama kamu sendirian, kamu mendengar musik. Saat seseorang masuk, sebuah
suara diputar, dan orang itu diberi tahu ada berapa orang di dalam.

## Ruang rapat dengan host

Untuk rapat dengan orang luar, ruangnya sebaiknya punya PIN dan seseorang
yang memimpin. Keduanya masuk ke ruang yang sama, `meeting`, dengan profil
yang berbeda:

```ini
[services]
; 6000: the meeting room, for guests. 6001: the same room, for the host.
exten = 6000,1,Answer()
    same = n,ConfBridge(meeting,small-room,guest,guest-menu)
    same = n,Hangup()

exten = 6001,1,Answer()
    same = n,ConfBridge(meeting,small-room,host,host-menu)
    same = n,Hangup()
```

```ini
[guest]
type=user
pin=CHANGE-ME-guest
wait_marked=yes
end_marked=yes
music_on_hold_when_empty=yes

; The host: the meeting starts when they join and ends when they leave.
[host]
type=user
pin=CHANGE-ME-host
admin=yes
marked=yes
```

- Host adalah pengguna yang ditandai, atau **marked** (`marked=yes`).
- `wait_marked=yes`: tamu mendengar musik sampai seorang pengguna marked
  datang.
- `end_marked=yes`: saat pengguna marked terakhir keluar, sambungan para tamu
  diputus. Tidak ada yang terus memakai ruang itu tanpa sengaja.
- `admin=yes`: host bisa mengunci ruang dan mengeluarkan orang.

Tombol selama konferensi:

| Tombol | Tamu | Host |
|---|---|---|
| 1 | mikrofon mati dan hidup | mikrofon mati dan hidup |
| 2 | | mengunci ruang |
| 3 | | mengeluarkan orang yang terakhir masuk |
| 4, 6 | lebih pelan, lebih keras | lebih pelan, lebih keras |

## Pasang

Pilih dua PIN yang berbeda, hanya angka:

```bash
nano exercises/24/confbridge.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/24/confbridge.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/24/extensions.d/conference.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "module reload app_confbridge.so"
sudo asterisk -rx "dialplan reload"
```

Hubungi 6105 dari dua telepon, lalu lihat ruangnya:

```bash
sudo asterisk -rx "confbridge list"
```

Output:

    Conference Bridge Name           Users  Marked Locked Muted
    ================================ ====== ====== ====== =====
    6105                                  2      0 No     No

`confbridge list 6105` menampilkan orang-orangnya. `confbridge kick 6105 all`
mengakhiri konferensi dari console.

::: try-this
Masuk ke 6000 sebagai tamu dengan telepon pertama. Lalu masuk ke 6001 sebagai
host dengan telepon kedua. Apa yang didengar tamu pada saat host datang?
Tutup telepon host. Apa yang terjadi pada tamu?
:::

## Sebuah rapat, dilihat dari console

102 menekan 6000 dan memasukkan PIN. Host belum ada:

```bash
sudo asterisk -rx "confbridge list meeting"
```

Output:

    Channel                        Flags  User Profile     Bridge Profile   Menu             CallerID
    ============================== ====== ================ ================ ================ ================
    PJSIP/102-00000043             WEw    guest            small-room       guest-menu       5502

Huruf di bawah `Flags` menunjukkan keadaan setiap orang:

| Huruf | Arti |
|---|---|
| `W` | harus menunggu pengguna marked |
| `w` | sedang menunggu sekarang |
| `E` | diputus saat pengguna marked terakhir keluar |
| `M` | pengguna marked |
| `A` | administrator |
| `m` | mikrofonnya mati |

Lalu 101 menekan 6001. Huruf `w` hilang, dan rapatnya dimulai:

    PJSIP/101-00000044             AM     host             small-room       host-menu        5501
    PJSIP/102-00000043             WE     guest            small-room       guest-menu       5502

Kalau seseorang berkata "saya hanya mendengar musik", cari huruf `w`: host-nya tidak ada, atau masuk lewat 6000.
Kalau seseorang berkata "tidak ada yang mendengar saya", cari huruf `m`: ia menekan 1.

## Siapa yang tidak bisa masuk

| Alasan | Yang didengar penelepon |
|---|---|
| Host mengunci ruangnya dengan 2. | "the conference is locked" |
| Sudah ada `max_members` orang di dalam. | sama |
| PIN-nya salah tiga kali. | "invalid PIN", lalu panggilannya berakhir |

Asterisk tidak punya pesan sendiri untuk ruang yang penuh. Kalau seseorang melaporkan ruang yang terkunci dan tidak
ada yang menguncinya, hitung orangnya.

Kasus ketiga tidak ada di log. Seseorang bisa mencoba PIN sepanjang malam tanpa meninggalkan jejak.
`exercises/24/practice/24-wrong-pin.conf` menambahkannya. 4241 adalah pintu kedua ke ruang yang sama, untuk tamu:

```ini
[meeting-door]
exten = s,1,Answer()
    same = n,ConfBridge(meeting,small-room,guest,guest-menu)
    same = n,Hangup()

; h runs when the call is over, however it ended.
exten = h,1,ExecIf($["${CONFBRIDGE_RESULT}" = "FAILED"]?Log(WARNING,Meeting room: ${CALLERID(num)} did not get in))
```

    WARNING[...] Ext. h: Meeting room: 5502 did not get in

`h` adalah extension yang berjalan di akhir setiap panggilan di context-nya. `ConfBridge` meninggalkan hasilnya di
`CONFBRIDGE_RESULT`. Barisnya juga muncul kalau seseorang menutup telepon saat ditanya PIN, jadi satu baris tidak
berarti banyak, dan dua puluh baris berturut-turut berarti banyak. Kalau ini cocok untukmu, arahkan juga 6000 ke `meeting-door`. Dan pilih PIN dengan enam digit atau
lebih untuk ruang yang bisa dihubungi dari luar.

## Suara dalam konferensi

Asterisk mencampur suara semua orang 50 kali per detik dan mengirimkan
campuran itu ke setiap orang tanpa suaranya sendiri. Itu membutuhkan daya
komputasi. Untuk ruang dengan sepuluh orang, bebannya bisa diabaikan. Dengan
ratusan orang, tidak.

Masalah yang paling umum adalah **gema**: seseorang memakai pengeras suara,
dan mikrofonnya menangkap suara orang lain. Temukan orangnya dengan
membisukan peserta satu per satu:

```bash
sudo asterisk -rx "confbridge mute 6105 PJSIP/102-00000005"
```

## PR

::: homework
### Soal 1 — Baca profilnya

Jawab tanpa mencobanya:

1. Seorang tamu menekan 6000 dan memasukkan PIN yang benar. Host belum
   datang. Bisakah dua tamu saling berbicara?
2. Koneksi host terputus. Apa yang terjadi pada yang lain?
3. Nomor mana yang dibutuhkan tamu yang baru akan masuk belakangan, setelah
   host menekan 2?

### Soal 2 — Ruang yang merekam

3242 membuka ruang bernama `training` yang merekam dirinya sendiri. Beri tahu
orang-orang sebelum mereka masuk. `exercises/24/homework/01-recorded-room.conf`.

### Tantangan — Undang seseorang

Tulis extension `3243` untuk host: extension ini memanggil telepon 103 dan
memasukkannya ke ruang 6105 tanpa PIN. Aplikasi `Originate` memulai panggilan
baru dari dialplan.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](24-conference-rooms-solutions.html).
