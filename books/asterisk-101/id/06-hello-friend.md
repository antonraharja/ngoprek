# 06. Halo, Teman

Di bab ini sebuah telepon melakukan panggilan pertamanya. Kamu membuat satu
akun, menulis dialplan dengan satu extension, menyambungkan telepon, dan
menekan 1000. Server menjawab dan mengucapkan "Hello, world".

## Akunnya

`exercises/06/pjsip.conf` berisi satu akun telepon:

```ini
[transport-udp]
type=transport
protocol=udp
bind=0.0.0.0:5060

; Account 101 is made of three sections with the same name.

; 1. The endpoint: how Asterisk talks to the phone, and where its calls go.
[101]
type=endpoint
context=office
disallow=all
allow=g722,ulaw,alaw
auth=101
aors=101
callerid="Front Desk" <101>

; 2. The auth: the username and password the phone must send.
[101]
type=auth
auth_type=userpass
username=101
password=CHANGE-ME-101

; 3. The aor (address of record): where the phone is right now.
[101]
type=aor
max_contacts=1
remove_existing=yes
qualify_frequency=60
```

Bagian pertama membuka port 5060 untuk SIP. `0.0.0.0` berarti: di semua alamat
server ini.

Setelah itu, satu akun membutuhkan tiga bagian. Namanya sama, 101, tapi
`type`-nya berbeda:

- **endpoint**: cara Asterisk berbicara dengan telepon ini.
    - `context=office`: panggilan dari telepon ini dimulai di bagian
      dialplan yang bernama `office`.
    - `disallow=all`, lalu `allow=g722,ulaw,alaw`: codec-nya. Pertama
      larang semuanya, lalu izinkan tiga. G.722 terdengar lebih bagus
      daripada saluran telepon biasa. Dua lainnya dimengerti oleh semua
      perangkat.
    - `auth` dan `aors` menyebut nama dua bagian lainnya.
    - `callerid`: nama dan nomor yang dilihat telepon lain.
- **auth**: username dan password.
- **aor**, *address of record*: tempat telepon itu bisa dihubungi.
    - `max_contacts=1`: satu perangkat pada satu waktu.
    - `remove_existing=yes`: perangkat baru menggantikan yang lama.
    - `qualify_frequency=60`: tanyakan ke telepon setiap 60 detik apakah
      telepon itu masih ada.

## Dialplan-nya

`exercises/06/extensions.conf`:

```ini
[general]
static=yes
writeprotect=no
clearglobalvars=no

[office]
exten = 1000,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,Hangup()
```

Abaikan `[general]` untuk sekarang. `[office]` adalah context dari akun tadi.
Di dalamnya, extension `1000` punya empat langkah: jawab panggilan, tunggu satu
detik, putar file suara, tutup telepon. Bab 9 menjelaskan setiap katanya.

## Salin file ke tempatnya

Pilih password dulu. Buka file yang ada di direktori home-mu dan ganti
`CHANGE-ME-101`:

```bash
nano exercises/06/pjsip.conf
```

::: warn
Jangan pernah memakai password yang pendek atau seperti `101` untuk akun
telepon. Program-program di internet mencoba password semacam itu di setiap
server SIP yang mereka temukan, dan siapa pun yang berhasil masuk bisa
menelepon dengan biayamu. Biarkan komputer yang memilihnya:
`openssl rand -base64 18`.
:::

Setiap password di file-file buku ini dimulai dengan `CHANGE-ME`. Dengan begitu
kamu bisa mencari yang terlupa dengan satu perintah:

```bash
sudo grep -rn CHANGE-ME /etc/asterisk
```

Sekarang pasang kedua file dan restart Asterisk. Restart adalah pilihan
yang aman kalau port dan transport berubah:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/06/*.conf /etc/asterisk/
sudo asterisk -rx "core restart now"
```

Periksa apakah akunnya ada:

```bash
sudo asterisk -rx "pjsip show endpoints"
```

Di bawah header yang panjang, tertulis:

     Endpoint:  101/101                                  Unavailable   0 of inf
         InAuth:  101/101
            Aor:  101                                    1

`Unavailable` memang benar: belum ada telepon yang tersambung.

## Sambungkan telepon

Kamu butuh program atau perangkat yang mengerti SIP. Buku ini memakai
**Linphone**, yang open source dan tersedia untuk Windows, macOS, Linux,
Android, dan iOS. Ambil dari <https://www.linphone.org> atau dari toko aplikasi
di ponselmu. Telepon SIP lainnya juga bisa dipakai.

Di Linphone, pilih login dengan **akun SIP pihak ketiga** (third-party SIP
account), bukan akun Linphone, lalu isi:

| Kolom | Nilai |
|---|---|
| Username | `101` |
| Password | password yang kamu pilih |
| Domain | `192.168.1.12` |
| Transport | UDP |

Telepon meja punya kolom yang sama di halaman pengaturannya di browser.
*Domain* kadang disebut *server*, *registrar*, atau *proxy*.

::: note
Ponsel harus memakai Wi-Fi jaringanmu, bukan data seluler. 192.168.1.12 adalah
alamat privat yang tidak ada di luar jaringan itu.
:::

Telepon seharusnya menampilkan bahwa ia sudah tersambung atau terdaftar.
Tanyakan ke server:

```bash
sudo asterisk -rx "pjsip show contacts"
```

Output:

      Contact:  101/sip:101@192.168.1.101:5060     0cd72af27e Avail         0.550

Sekarang Asterisk tahu di mana 101 berada. `Avail` berarti telepon itu
menjawab, dan 0.550 adalah waktu yang dibutuhkan dalam milidetik.

## Panggilan pertama

Buka console Asterisk, supaya kamu bisa melihat apa yang terjadi:

```bash
sudo asterisk -rvvv
```

Tekan **1000** di telepon. Kamu mendengar "Hello, world", dan console
menampilkan setiap langkahnya:

    -- Executing [1000@office:1] Answer("PJSIP/101-00000000", "") in new stack
    -- Executing [1000@office:2] Wait("PJSIP/101-00000000", "1") in new stack
    -- Executing [1000@office:3] Playback("PJSIP/101-00000000", "hello-world") in new stack
    -- <PJSIP/101-00000000> Playing 'hello-world.gsm' (language 'en')
    -- Executing [1000@office:4] Hangup("PJSIP/101-00000000", "") in new stack
      == Spawn extension (office, 1000, 4) exited non-zero on 'PJSIP/101-00000000'

`[1000@office:3]` dibaca: extension 1000, context `office`, langkah 3.
`PJSIP/101-00000000` adalah channel, yaitu leg antara Asterisk dan telepon 101.
Baris terakhir terlihat seperti error, padahal bukan. Begitulah cara Asterisk
mengatakan bahwa panggilan sudah berakhir.

Ketik `exit` untuk keluar dari console. Asterisk tetap berjalan.

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| Telepon mengatakan tidak bisa tersambung, console tidak menampilkan apa-apa | Apakah telepon berada di jaringan yang sama? Apakah `ping 192.168.1.12` berhasil dari perangkat lain di sana? |
| `No matching endpoint found` | Username di telepon, dan apakah `pjsip show endpoints` menampilkan 101. |
| `Failed to authenticate` | Password-nya. |
| `pjsip show endpoints` tidak menemukan objek apa pun | Kesalahan di `pjsip.conf`. Baca bagian akhir `/var/log/asterisk/messages.log`. |
| `rejected because extension not found in context 'office'` | Apakah `extensions.conf` sudah disalin? Apakah `dialplan show office` menampilkan 1000? |
| Panggilan tersambung tapi tidak ada suara | Volume telepon. Di jaringan rumah, penyebabnya jarang Asterisk. Kalau bukan itu, lihat Bab 16. |

Kalau username-nya tidak dikenal, `Failed to authenticate` juga muncul, setelah
`No matching endpoint found`. Jadi kalau `No matching endpoint found` muncul,
periksa username-nya. Kalau hanya `Failed to authenticate` yang muncul,
password-nya yang salah.

## Lebih lanjut tentang bab ini

Satu halaman mengubah akun ini baris demi baris dan menunjukkan akibatnya:

- [06a Sebuah akun, setting demi setting](06a-account-settings.html)

## PR

::: homework
### Soal 1 — Sengaja dirusak

Buat kesalahan berikut satu per satu, dan catat pesan di console untuk
masing-masing. Batalkan setiap kesalahan sebelum membuat yang berikutnya.

1. Ketik password yang salah di telepon.
2. Ketik username `110` di telepon.
3. Tekan 1005.

### Soal 2 — Buat 1000 mengucapkan tiga hal

Ubah extension 1000 supaya memutar `hello-world`, menunggu satu detik, lalu
memutar `demo-thanks` dan `vm-goodbye`. File awalnya adalah
`exercises/06/homework/01-two-prompts.conf`.

### Tantangan — Pilih suaramu sendiri

Tampilkan daftar file suara dengan `ls /usr/share/asterisk/sounds/en | less`.
Cari satu yang kamu suka dan buat 1000 memutarnya. Bagaimana cara menulis nama
file yang ada di subdirektori, misalnya `digits`?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](06-hello-friend-solutions.html).
