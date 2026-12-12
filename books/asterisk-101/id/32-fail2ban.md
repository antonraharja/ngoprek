# 32. Fail2ban

Firewall mengizinkan masuk siapa pun yang alamatnya kamu kenal. Kalau kamu
membuka port 5061 ke seluruh dunia, untuk rekan kerja di rumah, semua orang
bisa mencoba-coba password di sana. **Fail2ban** membaca log, dan saat
alamat yang sama gagal beberapa kali, program ini menambahkan aturan firewall
untuk memblokirnya.

## Apa yang dibaca

Di Bab 14 kamu membuat `/var/log/asterisk/security.log`. Password yang salah
terlihat seperti ini di sana (dipersingkat):

    [2026-12-12 09:11:50] SECURITY[...] SecurityEvent="ChallengeResponseFailed",Severity="Error",
    Service="PJSIP",AccountID="101",RemoteAddress="IPV4/TLS/192.168.1.66/49683",...

Isinya semua yang dibutuhkan: apa yang terjadi, ke akun mana, dan dari alamat
mana.

## Jail

    $ sudo apt install fail2ban

**Jail** menghubungkan file log, filter yang mengenali kegagalan, dan sebuah
tindakan. Fail2ban membawa filter untuk Asterisk. Contoh jail bawaannya
dimatikan dan membaca file yang tidak ada di Ubuntu. Jadi kamu menulis
sendiri, `exercises/32/asterisk.local`:

```ini
[asterisk]
enabled  = true
backend  = auto
logpath  = /var/log/asterisk/security.log
maxretry = 5
findtime = 10m
bantime  = 1d

# Never ban the server itself or the office network.
ignoreip = 127.0.0.1/8 ::1 192.168.1.0/24
```

| Setelan | Arti |
|---|---|
| `backend = auto` | Baca sebuah file. Default di Ubuntu adalah journal sistem, dan Asterisk tidak menulis pesan keamanannya di sana. |
| `maxretry`, `findtime` | Lima kegagalan dalam sepuluh menit ... |
| `bantime` | ... dan alamatnya diblokir selama satu hari. |
| `ignoreip` | Alamat-alamat ini tidak pernah diblokir. |

::: warn
`ignoreip` sengaja berisi jaringan kantor. Bayangkan seseorang mengganti
password sebuah telepon di server tapi tidak di teleponnya. Telepon itu
mencoba lagi setiap menit, dan setelah lima menit diblokir. Kalau semua
telepon di kantor cabang memakai satu alamat publik yang sama, semuanya ikut
diblokir. Tambahkan alamat cabang-cabangmu dan alamat provider-mu.

Ini juga berarti bahwa percobaan menebak password dari dalam kantor dicatat di
log tapi tidak diblokir. Selama firewall hanya mengizinkan kantor dan provider,
jail ini tidak punya pekerjaan. Jail ini menjadi penting begitu kamu membuka
port untuk alamat lain.
:::

Pasang dan periksa filter-nya dengan log-mu sendiri:

    $ sudo install -m 644 exercises/32/asterisk.local /etc/fail2ban/jail.d/
    $ sudo systemctl restart fail2ban
    $ sudo fail2ban-client status asterisk
    $ sudo fail2ban-regex /var/log/asterisk/security.log asterisk

Perintah terakhir menguji filter tanpa memblokir siapa pun. Hasilnya
menunjukkan berapa baris yang cocok.

## Lihat cara kerjanya

Untuk uji coba ini, hapus `192.168.1.0/24` dari `ignoreip`, restart fail2ban,
lalu coba registrasi dari perangkat *selain yang kamu pakai untuk SSH*, lima
kali dengan password yang salah:

    $ sudo fail2ban-client status asterisk
    Status for the jail: asterisk
    |- Filter
    |  |- Currently failed: 0
    |  |- Total failed:     5
    |  `- File list:        /var/log/asterisk/security.log
    `- Actions
       |- Currently banned: 1
       |- Total banned:     1
       `- Banned IP list:   192.168.1.66

`/var/log/fail2ban.log` menceritakan kejadiannya:

    09:11:53 ... [asterisk] Found 192.168.1.66
    09:11:54 ... [asterisk] Found 192.168.1.66
    09:11:54 ... NOTICE  [asterisk] Ban 192.168.1.66

Lepaskan alamat itu dan masukkan kembali jaringan kantor ke `ignoreip`:

    $ sudo fail2ban-client set asterisk unbanip 192.168.1.66

## Urutan aturan

Blokir dari Fail2ban berada sebelum aturan `ufw`. Alamat yang diblokir tidak
bisa lagi menjangkau port 5060 dan 5061, walaupun `ufw` mengizinkannya. Port
lain, misalnya SSH, tidak terpengaruh. Untuk itu fail2ban di Ubuntu punya jail
bernama `sshd`, yang aktif secara default: `sudo fail2ban-client status`
menampilkan semua jail yang aktif.

## Yang tidak bisa dilakukan

- Penyerang dengan seribu alamat mencoba lima password dari masing-masing
  alamat. Hanya password yang bagus yang membantu.
- Orang yang tahu password-nya tidak akan gagal. Perhatikan catatan
  panggilanmu untuk panggilan pada jam yang tidak biasa.
- Dengan UDP, alamat pengirim bisa dipalsukan. Seseorang bisa membuat alamat
  yang tidak bersalah diblokir. Itu satu alasan lagi untuk memasukkan
  provider-mu ke `ignoreip`, dan untuk memakai TLS.

## Ketahui saat hal itu terjadi

Laporan singkat setiap pagi membantumu melihat perubahan:

    $ sudo zgrep -h 'NOTICE.*Ban' /var/log/fail2ban.log* | awk '{print $NF}' | sort | uniq -c | sort -rn | head

Kamu sudah mengenal setiap bagian baris ini dari Bab 2, kecuali
`awk '{print $NF}'`, yang mencetak kata terakhir dari sebuah baris.

::: try-this
Biarkan `sudo tail -f /var/log/asterisk/security.log` berjalan saat sebuah
telepon melakukan registrasi. Event apa saja yang kamu lihat untuk registrasi
yang *berhasil*? Mengapa salah satunya menyebut challenge?
:::

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Lebih ketat atau lebih longgar?

Apa yang berubah bagi penyerang dan bagi rekan kerja yang salah mengetik
password kalau kamu menyetel `maxretry = 2`? Dan dengan `bantime = 10m`?

### Soal 2 — Makin lama setiap kali

Cari tahu apa yang dilakukan `bantime.increment` (`man jail.conf`), lalu pakai
supaya alamat yang kembali lagi diblokir makin lama setiap kalinya.

### Tantangan — Akun mana yang diserang?

Tulis perintah yang menampilkan, dari `security.log`, nama akun mana saja yang
dicoba tanpa hasil dan seberapa sering. Nama apa yang dicoba penyerang padahal
tidak kamu punya?
:::

Lanjutkan dengan [Bab 33](33-freepbx.html).
