# 06a. Sebuah akun, setting demi setting

Bab 6 memberimu akun yang berfungsi. Halaman ini mengubah satu baris setiap kali dan melihat
apa yang terjadi. Dengan cara itu kamu belajar apa guna setiap baris, dan kamu akan mengenali
pesannya kalau salah satunya keliru.

Simpan salinan file yang berfungsi, dan biarkan log-nya terbuka di jendela kedua:

```bash
sudo cp -p /etc/asterisk/pjsip.conf /etc/asterisk/pjsip.conf.good
sudo tail -f /var/log/asterisk/messages.log
```

Setelah setiap perubahan, muat ulang, dan sambungkan teleponnya lagi:

```bash
sudo asterisk -rx "pjsip reload"
```

## Bagaimana ketiga bagian saling menemukan

```flowchart
N p oval 0 1 Telepon:|"Saya 101"
N e action 1 1 endpoint|[101]
N a action 2 0 auth|auth=101
N r action 2 2 aor|aors=101
N x oval 3 0 password|benar?
N y oval 3 2 simpan|alamatnya
E p e
E e a
E e r
E a x
E r y
```

1. Asterisk mengambil username dari pesannya dan mencari **endpoint** dengan nama ini.
2. Baris `auth=` di endpoint menyebutkan bagian **auth** yang berisi password.
3. Baris `aors=` menyebutkan **aor**, tempat alamat telepon disimpan.

Bagian auth boleh punya nama apa saja, asal `auth=` menyebut nama yang sama. Aor tidak. Namanya
harus sama dengan nama yang dipakai telepon untuk registrasi, di sini 101.

## Satu baris tidak ada

Kami menghapus satu baris setiap kali, memuat ulang, menyambungkan teleponnya dan menekan 1000:

| Dihapus | Telepon tersambung? | Tekan 1000 | Di log |
|---|---|---|---|
| `context=office` | ya | gagal | `extension not found in context 'default'` |
| `allow=...` | ya | gagal | tidak ada. Telepon menerima `488 Not Acceptable Here`. |
| `aors=101` | tidak | berhasil | `has no configured AORs` |
| `max_contacts=1` | tidak | berhasil | `has no configured max_contacts` |
| `auth=101` | **ya** | **berhasil** | tidak ada |

Dua hal di tabel ini pantas dilihat sekali lagi.

Tanpa `aors` atau `max_contacts`, teleponnya bisa menelepon, tapi tidak ada yang bisa
meneleponnya. Registrasi dan menelepon adalah dua hal yang berbeda: untuk *menelepon*, telepon
hanya perlu membuktikan siapa dirinya. Untuk *menerima* panggilan, Asterisk harus tahu alamatnya.

Tanpa `auth=101`, semuanya berfungsi. Juga dengan password yang salah, dan dari perangkat lain
mana pun di jaringan:

::: warn
Endpoint tanpa `auth=` **tidak punya password sama sekali**. Password-nya mungkin masih ada di
file, tapi tidak ada yang menunjuk ke sana. Asterisk tidak memperingatkanmu. Siapa pun yang tahu
nomor 101 bisa menelepon dengan akunmu.
:::

Kamu melihatnya di daftar endpoint. Masing-masing harus punya baris `InAuth`:

```bash
sudo asterisk -rx "pjsip show endpoints" | grep -A 1 'Endpoint:  [0-9]'
```

Output:

     Endpoint:  101/101                                  Unavailable   0 of inf
         InAuth:  101/101

## Salah ketik yang menunggu

Sekarang tulis `caller_id=` sebagai ganti `callerid=` lalu muat ulang. Teleponnya masih berfungsi.
Log mengatakan kenapa:

    ERROR[...] config_options.c: Could not find option suitable for category '101' named 'caller_id' at line 19 of
    ERROR[...] res_sorcery_config.c: Could not create an object of type 'endpoint' with id '101' from configuration file 'pjsip.conf'
    NOTICE[...] res_sorcery_config.c: Retaining existing configuration for object of type 'endpoint' with id '101'

*Retaining existing configuration*: Asterisk tidak bisa membaca bagian yang baru, jadi ia
mempertahankan yang lama di memori. Perubahanmu tidak berpengaruh, dan tidak ada lagi yang
terlihat salah. Setelah restart berikutnya, yang lama sudah tidak ada:

```bash
sudo asterisk -rx "pjsip show endpoints"
```

Output:

    No objects found.

Satu kata yang salah, dan seluruh bagiannya hilang, bukan hanya barisnya. Begitulah sistem telepon
mati pada hari Senin karena perubahan yang dibuat hari Kamis. Jadi setelah setiap reload, cari
`ERROR`:

```bash
sudo grep ERROR /var/log/asterisk/messages.log | tail -n 3
```

Nilai yang salah punya akibat yang sama dengan nama yang salah: `qualify_frequency=often` atau
`allow=g722,ulaw,alwa`.

## Satu telepon atau beberapa?

Dua setting di aor menentukan apa yang terjadi saat perangkat kedua tersambung dengan akun yang
sama:

| `max_contacts` | `remove_existing` | Perangkat kedua |
|---|---|---|
| 1 | `yes` | masuk, dan yang pertama dikeluarkan |
| 1 | `no` | ditolak: `will exceed max contacts of 1` |
| 2 | `yes` | masuk, keduanya tersambung. Yang ketiga mengeluarkan yang paling lama. |

Buku ini memakai baris pertama. Kalau aplikasi di ponselmu crash dan kembali dengan alamat baru, ia
bisa langsung tersambung. Tapi ada sisi lainnya: kalau dua orang tidak sengaja memakai 101, mereka
saling mengeluarkan, dan log tidak berisi peringatan tentang itu. "Telepon saya berhenti berdering
setelah beberapa menit" bisa berarti persis itu. Lihat alamatnya di `pjsip show contacts`, tunggu,
dan lihat lagi.

## Apakah teleponnya masih ada?

Sebuah telepon registrasi untuk sekitar satu jam, lalu tidak berkata apa-apa. Kalau baterainya
habis setelah lima menit, Asterisk tidak tahu. `qualify_frequency=60` bertanya setiap 60 detik:

| `pjsip show contacts` | Arti |
|---|---|
| `Avail` | Telepon menjawab. |
| `Unavail` | Tidak menjawab dalam tiga detik. |
| `NonQual` | Belum ditanya, atau tidak pernah ditanya. |

Tanpa `qualify_frequency`, contact-nya tetap `NonQual`, dan endpoint-nya mengatakan `Not in use`
seolah semuanya baik. Panggilan ke telepon yang mati lalu menunggu jawabannya sampai waktunya
habis.

## Siapa yang menelepon?

`callerid` mengatur nama dan nomor yang dilihat orang lain.
`exercises/06/practice/06a-who.conf` punya extension yang menunjukkannya:

```ini
exten = 4061,1,Answer()
    same = n,NoOp(Name: ${CALLERID(name)}, number: ${CALLERID(num)})
    same = n,Wait(1)
    same = n,SayDigits(${CALLERID(num)})
    same = n,Hangup()
```

`NoOp` tidak melakukan apa-apa selain muncul di console. `${...}` menyisipkan sebuah nilai (Bab 10).
Salin file-nya ke `/etc/asterisk/`, dan tambahkan sebuah baris di akhir `extensions.conf`:

```ini
#include "06a-who.conf"
```

Lalu `dialplan reload`. Kami memasukkan nama "The Boss" di pengaturan teleponnya, dan menekan 4061:

| Di `pjsip.conf` | Hasil |
|---|---|
| `callerid="Front Desk" <101>` | Nama: Front Desk, nomor: 101 |
| `callerid="Front Desk" <5501>` | Nama: Front Desk, nomor: 5501 |
| `callerid=5501` | Nama: (kosong), nomor: 5501 |
| `callerid="Front Desk"` | Nama: **The Boss**, nomor: 101 |
| tidak ada baris itu | Nama: **The Boss**, nomor: 101 |

Tanpa nomor di dalam kurung sudut `< >`, barisnya tidak berpengaruh, dan telepon memilih namanya
sendiri. Dengan kedua bagian, server yang menentukan. Selalu tulis keduanya.

## Yang dipakai Asterisk

`pjsip show endpoint 101` menunjukkan yang sedang berlaku, juga banyak setting yang tidak kamu
tulis. Manualnya juga sudah tersedia di dalamnya:

```bash
sudo asterisk -rx "config show help res_pjsip endpoint context"
```

Output:

    ...
    context = [String] (Default: default) (Regex: false)

Untuk aor, katanya adalah `aor` sebagai ganti `endpoint`. Di akhir, kembalikan file yang berfungsi:

```bash
sudo cp -p /etc/asterisk/pjsip.conf.good /etc/asterisk/pjsip.conf
sudo asterisk -rx "pjsip reload"
```

::: try-this
Atur `remove_existing=no` dan sambungkan perangkat kedua sebagai 101. Apa yang ditunjukkan telepon
kedua, dan apa kata log? Lalu putuskan yang pertama, dan coba lagi.
:::

## PR

::: homework
### Soal 1 — Empat akun, empat kesalahan

`exercises/06/homework/06a-01-four-mistakes.conf` berisi akun 111 sampai 114, dengan satu kesalahan
di masing-masing. Temukan dengan membaca. Tulis untuk setiap akun apakah teleponnya bisa tersambung
dan apakah bisa menekan 1000. Setelah itu pasang file-nya dan periksa.

### Soal 2 — Nama yang sulit ditebak

Penyerang mencoba nomor sederhana seperti 100 atau 101 sebagai username. Buat teleponnya login
dengan nama `desk-7f3k`, sementara nomornya tetap 101.
`exercises/06/homework/06a-02-login-name.conf`.

### Tantangan — Pintu yang terbuka

Di server dengan 80 akun, satu akun tidak punya `auth=`. Tulis satu baris untuk shell yang
menemukannya. `pjsip show endpoints` dan filter dari [Bab 2](02-linux-command-line.html) sudah
cukup.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](06a-account-settings-solutions.html).
