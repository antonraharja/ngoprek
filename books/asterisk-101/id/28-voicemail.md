# 28. Voicemail

Sampai sekarang, penelepon yang tidak berhasil menghubungi siapa pun mendengar
"nobody is available", lalu selesai. Dengan voicemail, mereka bisa
meninggalkan pesan, dan teleponmu menunjukkan bahwa ada pesan.

## Muat satu module voicemail saja

Paket Ubuntu berisi dua versi aplikasi voicemail: satu menyimpan pesan di
dalam file, satu lagi menyimpannya di database. Asterisk memuat keduanya, dan
keduanya saling mengganggu. Kadang akibatnya tidak ada yang berfungsi, dengan
pesan yang membingungkan saat ada panggilan:

    WARNING: ... No application 'VoiceMail' for extension (ring-phone, s, 6)

Pakai yang pertama. Buka `/etc/asterisk/modules.conf` dan tambahkan baris ini
di bawah `[modules]`:

    noload = app_voicemail_odbc.so

Lalu restart dan periksa apakah aplikasinya ada:

```bash
sudo asterisk -rx "core restart now"
sudo asterisk -rx "core show application VoiceMail"
```

## Mailbox

`exercises/28/voicemail.conf`:

```ini
[general]
format=wav
maxmsg=100
maxsecs=180
minsecs=3
maxlogins=3
attach=no

; mailbox = PIN,name
[office]
5501 = CHANGE-ME,Front Desk
5502 = CHANGE-ME,Office Two
5503 = CHANGE-ME,Store
5504 = CHANGE-ME,Warehouse
```

- `[office]` adalah **context voicemail**, yaitu sekelompok mailbox. Ini tidak
  ada hubungannya dengan context `office` di dialplan.
- Setiap baris adalah satu mailbox: nomor, PIN, nama.
- `minsecs=3`: pesan yang lebih pendek dihapus. Kebanyakan berasal dari orang
  yang menutup telepon setelah bunyi bip.
- `maxsecs=180`: paling lama tiga menit. `maxmsg=100`: paling banyak seratus
  pesan dalam satu folder.

Ganti setiap `CHANGE-ME` dengan PIN berupa angka, minimal enam digit.

::: warn
Mailbox dengan PIN 1234, atau dengan PIN yang sama dengan nomornya sendiri,
adalah pintu yang terbuka. Penyerang mendengarkan pesan, dan di sistem yang
konfigurasinya buruk mereka melakukan panggilan dari mailbox itu. Asterisk
tidak mencegahmu memilih PIN yang buruk.
:::

## Masuk ke mailbox

Subrutin dari Bab 13 mendapat akhir yang lebih baik,
`exercises/28/extensions.d/internal.conf`:

```ini
; Phone 101 has mailbox 5501, phone 102 has mailbox 5502, and so on.
[ring-phone]
exten = s,1,Dial(PJSIP/${ARG1},${ARG2})
    same = n,Set(BOX=55${ARG1:1})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,VoiceMail(${BOX}@office,u)
    same = n,Return()
    same = n(busy),VoiceMail(${BOX}@office,b)
    same = n,Return()
```

`${ARG1}` adalah teleponnya, misalnya 102. `55${ARG1:1}` mengubahnya menjadi
5502, yaitu mailbox-nya. `VoiceMail(5502@office,u)` memutar salam lalu
merekam:

| Opsi | Yang didengar penelepon |
|---|---|
| `u` | "... is unavailable" |
| `b` | "... is on the phone" |
| `s` | tanpa petunjuk, hanya bunyi bip |

Saat 102 sibuk:

    -- Executing [s@ring-phone:6] VoiceMail("PJSIP/101-0000000b", "5502@office,b") in new stack
    -- <PJSIP/101-0000000b> Playing 'vm-theperson.gsm' (language 'en')
    ...
    -- <PJSIP/101-0000000b> Playing 'vm-isonphone.gsm' (language 'en')
    -- <PJSIP/101-0000000b> Playing 'vm-intro.gsm' (language 'en')
    -- <PJSIP/101-0000000b> Playing 'beep.gsm' (language 'en')
    -- Recording the message

5500 memakai subrutin yang sama, jadi nomor kantor juga punya voicemail.
Pesannya masuk ke mailbox meja depan.

## Mendengarkan

`exercises/28/extensions.d/voicemail.conf`:

```ini
[voicemail]
; 71: the caller's own mailbox. Asks only for the PIN.
exten = 71,1,Answer()
    same = n,Wait(1)
    same = n,VoiceMailMain(${CALLERID(num)}@office)
    same = n,Hangup()

; 72: any mailbox. Asks for the mailbox number and the PIN.
exten = 72,1,Answer()
    same = n,Wait(1)
    same = n,VoiceMailMain(@office)
    same = n,Hangup()
```

71 membuka mailbox milik telepon itu dan hanya meminta PIN. 72 meminta nomor
mailbox lebih dulu, untuk orang yang sedang berada di meja lain. Keduanya
selalu meminta PIN. Di dalam mailbox, 1 memutar pesan, 7 menghapus, dan 0
membuka opsi, tempat kamu merekam salam sendiri dan mengganti PIN. `*` adalah
bantuan.

Kedua nomor ini punya context sendiri, karena gudang tidak boleh memakai
`[services]` tapi juga punya mailbox. Tambahkan baris ini ke ketiga kelompok
di `/etc/asterisk/extensions.d/phones.conf`, di atas `include = invalid`:

    include = voicemail

## Lampu di telepon

Telepon seharusnya menunjukkan bahwa ada pesan. Untuk itu endpoint perlu tahu
mailbox-nya. `exercises/28/pjsip.d/phones.conf` adalah file dari Bab 11 dengan
tiga baris tambahan untuk setiap telepon:

```ini
[101](phone)
context=office
auth=101
aors=101
callerid="Front Desk" <5501>
accountcode=5501
mailboxes=5501@office
moh_suggest=company
```

`mailboxes` untuk lampunya, `accountcode` dari Bab 21, dan `moh_suggest` dari
Bab 23. Saat ada pesan masuk, Asterisk mengirim `NOTIFY` ke telepon.

## Pasang

::: warn
`phones.conf` dan `internal.conf` menggantikan file yang sudah kamu punya.
Kalau kamu menambahkan sesuatu di sana sejak Bab 13, misalnya kelompok pickup
dari Bab 25 atau prompt dan musik tunggu sendiri, masukkan juga ke file yang
baru.
:::

```bash
nano exercises/28/voicemail.conf
```

```bash
nano exercises/28/pjsip.d/phones.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/28/voicemail.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/28/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo install -o asterisk -g asterisk -m 640 exercises/28/pjsip.d/phones.conf /etc/asterisk/pjsip.d/
sudo asterisk -rx "core reload"
```

Tinggalkan pesan untuk 5502 lalu lihat di server:

```bash
sudo asterisk -rx "voicemail show users"
```

Output:

    Context    Mbox  User                      Zone       NewMsg
    office     5501  Front Desk                                0
    office     5502  Office Two                                1
    office     5503  Store                                     0
    office     5504  Warehouse                                 0

Pesannya adalah file biasa:

```bash
sudo ls /var/spool/asterisk/voicemail/office/5502/INBOX
```

Output:

    msg0000.txt  msg0000.wav

File teks berisi penelepon dan waktunya, file satunya berisi suaranya.
Tambahkan direktori ini ke backup-mu dari
[proyek Bagian 2](project-01-config-backup.html).

::: try-this
Tinggalkan pesan sepanjang dua detik, lalu satu lagi sepanjang lima detik.
Berapa yang ada di mailbox? Setelan mana yang menentukannya?
:::

## Lewat e-mail

Asterisk bisa mengirim setiap pesan sebagai e-mail dengan suaranya sebagai
lampiran. Untuk itu dibutuhkan alamat e-mail untuk mailbox dan sebuah program
di server yang mengirim e-mail:

    5502 = PIN,Office Two,office.two@example.com

dengan `attach=yes` di `[general]`. Menyiapkan server e-mail yang dipercaya
server e-mail lain adalah topik tersendiri dan bukan bagian dari buku ini.
Cara yang biasa dipakai adalah program kecil seperti `msmtp` yang meneruskan
e-mail ke akun e-mail perusahaanmu.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [28a Salam, folder dan opsi](28a-greetings-folders-options.html)

## PR

::: homework
### Soal 1 — Ikuti jalurnya

103 menelepon 5504, dan gudang tidak menjawab. Tulis setiap context dan setiap
langkah sampai rekaman dimulai. Mailbox mana yang dipakai, dan bagaimana
nomornya dihitung?

### Soal 2 — Mailbox untuk semua orang

Mailbox 5500 milik seluruh kantor. 3282 meninggalkan pesan di sana tanpa
membuat telepon mana pun berdering, 3283 mendengarkannya.
`exercises/28/homework/01-shared-mailbox.conf`.

### Tantangan — Diteruskan ke rekan kerja

5502 meneruskan panggilannya ke 5503, dan toko tidak menjawab. Di mailbox
siapa pesannya masuk? Apakah itu yang diharapkan penelepon? Ubah dialplan
supaya pesan masuk ke mailbox milik nomor yang ditekan penelepon.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](28-voicemail-solutions.html).
