# 11. File dan template

Setiap telepon di `pjsip.conf` mengulang pengaturan yang sama. Kalau kamu
ingin mengizinkan satu codec lagi, kamu harus mengubah setiap akun.
**Template** menyimpan pengaturan yang sama di satu tempat.

## Sebuah template

    [phone](!)
    type=endpoint
    disallow=all
    allow=g722,ulaw,alaw

    [101](phone)
    context=office
    auth=101
    aors=101

`(!)` setelah nama section berarti: ini template, jangan buat apa pun
darinya. `(phone)` berarti: mulai dengan semua isi `[phone]`, lalu tambahkan
baris-baris di bawahnya. Hasilnya sama seperti menulis semua baris itu di
`[101]`.

Sebuah section bisa mengubah nilai yang berasal dari template dengan
menulisnya lagi. Template juga bisa didasarkan pada template lain:
`[name](!,phone)`.

## File utama

`exercises/11/pjsip.conf` berisi transport dan tiga template, lalu
menyertakan sebuah direktori:

```ini
[transport-udp]
type=transport
protocol=udp
bind=0.0.0.0:5060

; ---- Templates ----
; (!) means "do not create this, only use it as a base". Templates must come
; before the #include line, because the files there use them.

[phone](!)
type=endpoint
disallow=all
allow=g722,ulaw,alaw
direct_media=no
rtp_symmetric=yes
force_rport=yes
rewrite_contact=yes

[phone-auth](!)
type=auth
auth_type=userpass

[phone-aor](!)
type=aor
max_contacts=1
remove_existing=yes
qualify_frequency=60

; ---- Accounts and trunks, one file for each group ----

#include "pjsip.d/*.conf"
```

Template `[phone]` punya empat pengaturan baru:

- `direct_media=no`: suara selalu lewat Asterisk. Tanpa baris ini, Asterisk
  mencoba menghubungkan kedua telepon secara langsung begitu panggilan
  berjalan. Itu menghemat kerja, tapi Asterisk jadi tidak bisa merekam atau
  memutar apa pun, dan cara ini gagal antara jaringan yang berbeda.
- `rtp_symmetric=yes`, `force_rport=yes`, `rewrite_contact=yes`: balas ke
  alamat asal paket yang sebenarnya, bukan ke alamat yang tertulis di
  dalamnya. Telepon di belakang router rumah membutuhkan ini. Bab 16
  menjelaskannya.

Akun-akunnya ada di `exercises/11/pjsip.d/phones.conf`. Dua di antaranya:

```ini
[101](phone)
context=office
auth=101
aors=101
callerid="Front Desk" <5501>

[101](phone-auth)
username=101
password=CHANGE-ME-101

[101](phone-aor)

[102](phone)
context=office
auth=102
aors=102
callerid="Office Two" <5502>

[102](phone-auth)
username=102
password=CHANGE-ME-102

[102](phone-aor)
```

Ada tiga hal yang berubah dibandingkan Bab 7:

- Setiap akun hanya berisi baris yang berbeda.
- Caller ID-nya adalah extension, 5501, bukan akun. Orang melihat nomor yang
  bisa mereka telepon balik.
- Telepon keempat, 104 "Warehouse", sudah disertakan.

::: warn
Template harus dibaca sebelum section yang memakainya. File di `pjsip.d/`
dibaca menurut abjad, jadi template di `phones.conf` belum ada bagi file
bernama `branch.conf`. Kalau sebuah section merujuk ke template yang tidak
dikenal, Asterisk berhenti membaca di baris itu. Semua yang ada setelahnya
hilang, **termasuk akun di file lain**. Itulah sebabnya
template ditaruh di `pjsip.conf`, di atas `#include`.
:::

## Pasang

```bash
nano exercises/11/pjsip.d/phones.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/11/pjsip.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/11/pjsip.d/phones.conf /etc/asterisk/pjsip.d/
sudo asterisk -rx "pjsip reload"
sudo asterisk -rx "pjsip show endpoints"
```

Isi password dengan yang sudah dipakai teleponmu. Lalu lihat apa yang
dihasilkan Asterisk darinya:

```bash
sudo asterisk -rx "pjsip show endpoint 103"
```

`direct_media`, `allow`, dan yang lainnya muncul di sana, walaupun section
`[103]` tidak menyebutkannya.

::: try-this
Ubah `allow=` di template menjadi `allow=opus,g722,ulaw,alaw`, reload, lalu
lihat dua endpoint. Keduanya berubah dengan satu kali edit. Opus adalah codec
yang tetap baik di koneksi yang buruk. Linphone mendukungnya.
:::

## Nilai mana yang menang?

Asterisk membaca baris dari template dulu, lalu baris dari section-nya. Untuk kebanyakan setting, baris
terakhir yang menang. Contoh dengan dua tingkat:

```ini
[store-phone](!,phone)
context=store
direct_media=yes

[103](store-phone)
context=office
auth=103
aors=103
```

Hasilnya untuk 103: `context=office`, dari barisnya sendiri. `direct_media=yes`, dari `store-phone`.
`force_rport=yes`, dari `phone`.

Daftar codec berbeda. `allow` **menambahkan** ke yang sudah ada. Akun 103 seharusnya hanya memakai A-law, dan
template-nya punya `allow=g722,ulaw,alaw`:

| Ditulis di `[103]` | `pjsip show endpoint 103` |
|---|---|
| `allow=alaw` | `(g722\|ulaw\|alaw)` |
| `disallow=all`, lalu `allow=alaw` | `(alaw)` |
| `allow=!all,alaw` | `(alaw)` |
| `allow=!ulaw` | `(g722\|alaw)` |

Baris pertama tidak mengubah apa-apa. `!` di depan sebuah codec menghapusnya, dan `!all` menghapus semuanya.
Setelah perubahan seperti ini, selalu lihat hasilnya, bukan file-nya.

Inilah yang dikatakan log kalau nama template salah ketik:

    WARNING[...] config.c: Inheritance requested, but category 'phon' does not exist, line 1 of /etc/asterisk/pjsip.d/a.conf

Pesannya muncul berkali-kali, dan `pjsip reload` tetap menjawab `reloaded successfully`.

## Dua perangkat untuk satu akun

`max_contacts=1` berarti akun itu bisa dipakai oleh satu perangkat. Yang
terakhir login yang menang. Kalau seseorang ingin telepon meja dan aplikasi
dengan nomor yang sama, izinkan dua contact. Tapi `Dial(PJSIP/106)` tetap
hanya membuat salah satunya berdering. Supaya semuanya berdering, biarkan
sebuah fungsi menyebutkan semua contact-nya:

    Dial(${PJSIP_DIAL_CONTACTS(106)},20)

Soal 2 di PR mencobanya.

## PR

::: homework
### Soal 1 — Satu telepon lagi

Tambahkan telepon 105, "Meeting Room" <5505>, di context `office`, dengan
template yang ada. `exercises/11/homework/01-phone-105.conf`.

### Soal 2 — Dua perangkat

Akun 106, "Manager" <5506>, dipakai di dua perangkat. Tulis template
`two-devices-aor` berdasarkan `phone-aor`.
`exercises/11/homework/02-two-devices.conf`.

### Soal 3 — Perbaiki akunnya

Telepon 107 tidak bisa registrasi. Temukan tiga kesalahan.
`exercises/11/homework/03-fix-the-account.conf`.

### Tantangan — Satu password untuk menemukan semuanya

Tulis perintah yang mencetak nama semua akun yang password-nya masih diawali
`CHANGE-ME`, satu per baris, tanpa yang lain. Coba pada
`exercises/11/pjsip.d/phones.conf`. `grep -B` juga mencetak baris-baris
sebelum baris yang cocok.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](11-files-and-templates-solutions.html).
