# 18. Registrasi ke provider

Untuk menghubungi nomor telepon biasa, kamu butuh perusahaan yang
menghubungkan server-mu ke jaringan telepon. Perusahaan ini disebut **provider
SIP** atau ITSP. Kamu mendapat sebuah nomor dan akun, dan server-mu login di
sana seperti sebuah telepon.

Kamu tidak perlu kontrak untuk bab ini. Server keduamu berperan sebagai
provider. Server itu menerima login-mu, menjawab nomor apa pun yang kamu tekan,
dan bisa meneleponmu "dari luar".

## Apa yang diberikan provider

| Data | Di buku ini |
|---|---|
| Alamat server | 192.168.1.22 |
| Username | `customer1` |
| Password | kamu yang menentukan |
| Nomor telepon | 02100001000 |

Kadang ada data kelima, *realm* atau *proxy*, dan daftar codec. Cari kata
"Asterisk" dan "PJSIP" di petunjuk dari provider. Abaikan petunjuk untuk
`sip.conf`.

::: note
Nomor telepon di buku ini karangan. Di sistem sungguhan, ganti dengan nomormu
sendiri.
:::

## Ubah cabang menjadi provider

Di **server kedua**, hapus trunk dari Bab 17 dan pasang file-file yang baru.
Tentukan dulu password di `customers.conf`.

    $ nano exercises/18/provider/pjsip.d/customers.conf
    $ sudo rm /etc/asterisk/pjsip.d/main.conf /etc/asterisk/extensions.d/main.conf
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/provider/pjsip.d/customers.conf /etc/asterisk/pjsip.d/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/provider/extensions.d/provider.conf /etc/asterisk/extensions.d/
    $ sudo sed -i '/to-main/d' /etc/asterisk/extensions.d/phones.conf
    $ sudo asterisk -rx "core restart now"

Perubahan terakhir menghapus `include = to-main` dari telepon-telepon cabang.

`customer1` terlihat seperti akun telepon. Hanya itu yang dilihat provider
darimu: seorang pelanggan yang login. Dialplan-nya menjawab setiap nomor dan
membacakannya kembali, supaya kamu bisa mendengar apakah digit yang kamu kirim
benar. 02100009999 selalu sibuk.

## Sisi kamu

Di **server pusat**, `exercises/18/main/pjsip.d/provider.conf`:

```ini
[provider]
type=registration
transport=transport-udp
server_uri=sip:192.168.1.22
client_uri=sip:customer1@192.168.1.22
contact_user=02100001000
outbound_auth=provider
retry_interval=60
forbidden_retry_interval=600
expiration=3600

[provider]
type=auth
auth_type=userpass
username=customer1
password=CHANGE-ME-customer1

[provider]
type=endpoint
context=from-provider
disallow=all
allow=alaw,ulaw
direct_media=no
outbound_auth=provider
aors=provider
from_user=customer1
from_domain=192.168.1.22
send_pai=yes

[provider]
type=aor
contact=sip:192.168.1.22:5060
qualify_frequency=60

[provider]
type=identify
endpoint=provider
match=192.168.1.22
```

Lima bagian dengan satu nama. Baca menurut tujuannya:

- **registration**: login di provider dan tetap login.
    - `server_uri` adalah provider-nya, `client_uri` adalah siapa kita di sana.
    - `contact_user` adalah extension tujuan panggilan masuk yang dikirim
      provider. Dengan nomor telepon kita di sini, dialplan bisa melihat nomor
      mana yang dihubungi.
    - `retry_interval` dan `forbidden_retry_interval`: berapa detik harus
      menunggu setelah percobaan yang gagal. Setelah password yang salah
      (`401`), Asterisk tidak mencoba lagi sampai kamu memperbaikinya dan
      me-reload.
- **auth**: username dan password yang sama, untuk registrasi dan untuk setiap
  panggilan.
- **endpoint**: panggilannya.
    - `outbound_auth`: *kita* yang membuktikan siapa kita. Telepon punya `auth`,
      karena di sana sisi lain yang membuktikannya.
    - `from_user` dan `from_domain`: banyak provider hanya menerima panggilan
      yang membawa username di `From`.
    - `send_pai=yes`: kirim caller ID di header terpisah, karena `From` sudah
      terpakai.
    - `allow=alaw,ulaw`: jaringan telepon tidak memakai codec yang lebih baik.
- **aor**: ke mana panggilan dikirim.
- **identify**: panggilan dari alamat ini berasal dari provider. Kalau
  provider-mu memakai beberapa alamat, tambahkan satu baris `match` untuk
  masing-masing.

Server kedua bukan lagi cabang, jadi hapus trunk itu dari server pusat:

    $ sudo rm /etc/asterisk/pjsip.d/branch.conf

`extensions.d/branch.conf` boleh dibiarkan. Panggilan ke 56XX akan gagal saja.

## Panggilan masuk

```ini
[from-provider]
; Our phone number goes to the office number from Chapter 13.
exten = 02100001000,1,NoOp(Outside call from ${CALLERID(num)} to ${EXTEN})
    same = n,Goto(internal,5500,1)

; Any other number is not ours. Refuse it.
exten = _X.,1,NoOp(Outside call to unknown number ${EXTEN})
    same = n,Hangup(1)
```

`Goto(internal,5500,1)` melanjutkan ke nomor kantor dari Bab 13. Semua nomor
lain ditolak: `Hangup(1)` memberi tahu provider "nomor ini tidak ada".

::: warn
`[from-provider]` tidak boleh meng-include context yang bisa melakukan
panggilan keluar. Kalau itu terjadi, orang asing yang meneleponmu bisa
tersambung ke nomor mahal atas biayamu.
:::

## Pasang dan periksa

    $ nano exercises/18/main/pjsip.d/provider.conf
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/main/pjsip.d/provider.conf /etc/asterisk/pjsip.d/
    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/main/extensions.d/incoming.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "core reload"
    $ sudo asterisk -rx "pjsip show registrations"

     <Registration/ServerURI..............................>  <Auth....................>  <Status.......>
    ==========================================================================================

     provider/sip:192.168.1.22                               provider                    Registered

`Registered` adalah kata yang ingin kamu lihat. `Unregistered` berarti belum
login: tunggu beberapa detik lalu lihat lagi. `Rejected` berarti percobaannya
gagal. `messages.log` menjelaskan sebabnya: `Fatal response '401'` berarti
username atau password salah, `No response received` berarti provider tidak
menjawab.

Sekarang telepon dirimu sendiri dari luar: di telepon 201, yang terdaftar di
server kedua, tekan 02100001000. Di server pusat:

    -- Executing [02100001000@from-provider:1] NoOp("PJSIP/provider-00000001", "Outside call from 084000000001 to 02100001000") in new stack
    -- Executing [02100001000@from-provider:2] Goto("PJSIP/provider-00000001", "internal,5500,1") in new stack

Di luar jam kerja, kamu mendengar pesan dari Bab 13.

::: try-this
Hentikan Asterisk di server kedua dan amati `pjsip show registrations` dan
`pjsip show contacts` di server pertama. Berapa lama sampai server pertama
menyadarinya? Pengaturan mana yang menentukannya?
:::

## Registrasi atau alamat tetap?

Beberapa provider tidak menginginkan registrasi. Mereka tahu alamat publikmu
dan mengirim panggilan ke sana. Dalam hal itu kamu tidak menulis bagian
`registration`, dan sering kali juga `auth`. Hasilnya adalah trunk dari Bab 17.
Provider seperti itu membutuhkan alamat publik tetap di sisimu.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [18a Tidak ada dua provider yang sama](18a-provider-variants.html)

## PR

::: homework
### Soal 1 — Bagian mana?

Di bagian mana dari kelima bagian itu kamu mencari setiap masalah ini?

1. `pjsip show registrations` menampilkan `Rejected`.
2. Panggilan masuk ditolak dengan `No matching endpoint found`.
3. Panggilan keluar gagal dengan `488 Not Acceptable Here`.
4. Provider pindah ke alamat baru.

### Soal 2 — Nomor kedua

Kamu membeli nomor kedua, 02100001001. Nomor ini harus langsung berdering di
toko. `exercises/18/homework/01-second-number.conf`.

### Tantangan — Penelepon tersembunyi

Panggilan ke 02100001002 tanpa caller ID harus mendengar `privacy-unident` lalu
diputus. Semua yang lain berdering di meja depan.
`exercises/18/homework/02-block-callers.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](18-registering-to-a-provider-solutions.html).
