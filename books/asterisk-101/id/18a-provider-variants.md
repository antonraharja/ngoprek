# 18a. Tidak ada dua provider yang sama

Bab 18 memakai provider yang berperilaku baik: ia mengirim nomor yang dihubungi,
dalam bentuk yang kamu harapkan. Provider sungguhan berbeda dalam hal-hal kecil, dan
setiap perbedaan terlihat seperti trunk yang rusak. Halaman ini mengumpulkan yang
umum dan menunjukkan baris mana yang berubah karenanya.

## Dari kata-kata mereka ke file-mu

Setiap provider menjelaskan layanannya dengan kata-katanya sendiri. Terjemahkan:

| Yang ditulis provider | Yang kamu ubah |
|---|---|
| "Authentication by IP address" | tanpa `registration`, tanpa `auth`, tanpa `outbound_auth` |
| "Our gateways are A, B and C" | satu baris `match` di `identify` untuk masing-masing |
| "Use the proxy sip.example.com" | `outbound_proxy` di `registration` dan `endpoint` |
| "Register at X, send calls to Y" | `server_uri` adalah X, `contact` di `aor` adalah Y |
| "Caller ID in P-Asserted-Identity" | `send_pai=yes` |
| "Caller ID in Remote-Party-ID" | `send_rpid=yes` |
| "Caller ID in From" | tanpa `from_user` |
| "Codec G.711 A-law only" | `allow=alaw` |

Kalau sebuah kalimat dari petunjuk mereka tidak ada di sini, cari dulu bagiannya:
login, mengirim, menerima, atau suara.

## Bagaimana nomor kita dikirim

Kami menghubungi sebuah nomor dengan setiap pengaturan dan melihat `INVITE` yang
diterima provider. Caller ID di dialplan selalu 02100001000.

`from_user=customer1` dan `send_pai=yes`, seperti di Bab 18:

    From: <sip:customer1@192.168.1.22>
    P-Asserted-Identity: "Front Desk" <sip:02100001000@192.168.1.22>

`send_rpid=yes` sebagai pengganti `send_pai`:

    From: <sip:customer1@192.168.1.22>
    Remote-Party-ID: "Front Desk" <sip:02100001000@192.168.1.22>;party=calling;privacy=off;screen=no

Tanpa `from_user`:

    From: "Front Desk" <sip:02100001000@192.168.1.22>

Dengan `from_user`, tapi tanpa `send_pai` maupun `send_rpid`:

    From: <sip:customer1@192.168.1.22>

Di kasus terakhir, nomor kita tidak ada di mana pun dalam pesannya. Provider
menampilkan sebuah nomor bawaan, atau menolak panggilannya. Kalau orang berkata
bahwa kamu menelepon dari nomor tak dikenal, periksa dulu header-header ini.

::: note
"Front Desk" juga ikut terkirim. Kalau nama karyawan tidak boleh keluar, kosongkan
namanya sebelum panggilan: `Set(CALLERID(name)=)`.
:::

## Nomornya datang dalam bentuk lain

Nomor yang sama bisa ditulis dengan tiga cara: 02100001000, 622100001000 dan
+622100001000. Provider latihan bisa mengirim semuanya. Di **server kedua**:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/18/practice/18a-provider-calls.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

Hubungi 4181 dari telepon 201. Nomor itu menghubungi kantor pusat dengan `+62`. Di
server pusat:

    NOTICE: res_pjsip_session.c: provider: Call (UDP:192.168.1.22:5060) to extension '+622100001000' rejected because extension not found in context 'from-provider'.

Bahkan `_X.` tidak cocok, karena `+` bukan digit. 4182 mengirim 62 tanpa `+`. Yang
ini sampai ke `_X.` dan ditolak sebagai nomor tak dikenal:

    -- Executing [622100001000@from-provider:1] NoOp("PJSIP/provider-00000001", "Outside call to unknown number 622100001000") in new stack

Jangan menulis dialplan untuk setiap nomor tiga kali. Ubah semua bentuk menjadi satu
di pintu masuk. `exercises/18/practice/18a-number-formats.conf`:

```ini
[from-provider]
; International forms of our number: +622100001000 and 622100001000.
exten = _+62X.,1,Goto(0${EXTEN:3},1)
exten = _62X.,1,Goto(0${EXTEN:2},1)
```

    -- Executing [+622100001000@from-provider:1] Goto("PJSIP/provider-0000005c", "02100001000,1") in new stack
    -- Executing [02100001000@from-provider:1] NoOp("PJSIP/provider-0000005c", "Outside call from +6284000000001 to 02100001000") in new stack

Nomor yang salah tetap ditolak: setelah diubah, nomor itu dimulai dengan 0 dan
bertemu `_X.` seperti sebelumnya.

## Yang datang username, bukan nomor

Beberapa provider mengirim setiap panggilan ke username, di sini `customer1`. Nomor
yang dihubungi hanya ada di header `To`. `PJSIP_HEADER` membacanya:

```ini
exten = customer1,1,Set(TO=${PJSIP_HEADER(read,To)})
    same = n,NoOp(To: ${TO})
    same = n,Set(CALLED=${FILTER(0-9+,${CUT(CUT(TO,@,1),:,2)})})
    same = n,GotoIf(${DIALPLAN_EXISTS(from-provider,${CALLED},1)}?${CALLED},1)
    same = n,Hangup(1)
```

Dari dalam ke luar:

| Langkah | Hasil |
|---|---|
| `${TO}` | `<sip:02100001000@192.168.1.12>` |
| `CUT(TO,@,1)`: bagian sebelum `@` | `<sip:02100001000` |
| `CUT(...,:,2)`: bagian setelah titik dua | `02100001000` |
| `FILTER(0-9+,...)`: hanya digit dan `+` yang tersisa | `02100001000` |

::: warn
`FILTER` bukan hiasan. Teks di `To` datang dari luar. Kami mengirim panggilan dengan
`office,88` di tempat itu dan menghilangkan `FILTER`. `Goto` membacanya sebagai
context dan extension, dan orang asing itu berada di dalam `[office]`:

    -- Executing [naive@from-provider:4] Goto("PJSIP/provider-00000014", "office,88,1") in new stack
    -- Executing [88@office:1] Answer("PJSIP/provider-00000014", "") in new stack

Dari `[office]` orang bisa menelepon ke luar, dengan biayamu. Dengan `FILTER`, hanya
88 yang tersisa, dan `[from-provider]` menolaknya. Saring semua yang datang dari luar
sebelum memakainya di `Goto` atau `Dial`.
:::

## Penelepon yang bisa ditelepon balik

Panggilan dari +6284000000001 muncul di telepon persis dengan nomor ini. Tekan
"telepon balik", dan telepon menghubungi sesuatu yang tidak dikenal dialplan-mu:
angka 9-nya tidak ada. `clean-caller` memperbaiki nomornya:

```ini
[clean-caller]
exten = s,1,Set(LOCAL(NUM)=${CALLERID(num)})
    same = n,ExecIf($["${NUM:0:1}" = "+"]?Set(NUM=${NUM:1}))
    same = n,ExecIf($["${NUM:0:2}" = "62"]?Set(NUM=0${NUM:2}))
    same = n,ExecIf($["${NUM:0:1}" = "0"]?Set(CALLERID(num)=9${NUM}))
    same = n,Return()
```

Setiap baris membuang atau menambahkan satu hal, dan baris berikutnya bekerja dengan
hasilnya. 02100001003 memakainya. Hubungi 4183 dari telepon 201:

    -- Executing [02100001003@from-provider:2] NoOp("PJSIP/provider-0000005e", "The phone shows 9084000000001") in new stack

Penelepon `anonymous` lewat tanpa perubahan, karena tidak satu pun syaratnya
terpenuhi. Angka 9 baru berguna di [Bab 19](19-outbound-routes.html).

## Dua akun di satu provider

Dua perusahaan memakai server-mu bersama, masing-masing dengan akunnya sendiri di
provider yang sama. Kedua akun punya alamat 192.168.1.22, jadi `identify` tidak bisa
membedakannya. Yang pertama mendapat semua panggilan.

Opsi `line` menyelesaikan ini. Di `registration` akun kedua,
`exercises/18/practice/18a-two-accounts.conf`:

```ini
line=yes
endpoint=second
```

Asterisk menambahkan sebuah kata acak ke alamat yang didaftarkannya. Provider
menyimpan alamat itu dan mengembalikannya di setiap panggilan:

    INVITE sip:02100001005@192.168.1.12:5060;line=dgljbvp SIP/2.0

    -- Executing [02100001005@from-second:1] NoOp("PJSIP/second-00000000", "Call for the second account from 084000000001") in new stack

Akun kedua tidak punya bagian `identify`, dan punya context sendiri, `from-second`.
Untuk mencobanya, pasang `18a-provider-customer2.conf` di `pjsip.d` server kedua dan
`18a-two-accounts.conf` di `pjsip.d` server pusat, dengan password yang sama di
keduanya. Reload kedua server dan hubungi 4185 dari telepon 201.

Kalau kamu hanya punya dua **nomor** di satu akun, semua ini tidak diperlukan.
Context melihat nomornya, seperti di soal 2 Bab 18.

## Provider baru, langkah demi langkah

1. `pjsip show registrations`: `Registered`?
2. `pjsip set logger on`, lalu telepon dirimu sendiri dari ponsel. Dalam bentuk apa
   nomor kita datang, dan dalam bentuk apa nomor peneleponnya?
3. Telepon ponselmu. Nomor mana yang ditampilkannya?
4. Tutup telepon sekali di setiap sisi. Apakah panggilannya juga berakhir di sisi
   yang lain?
5. Bicara lebih dari 15 menit. Beberapa sambungan diputus oleh sebuah timer.
6. Tulis jawabannya di rencana kantormu, di samping data akunnya.

::: try-this
Pasang `18a-number-formats.conf` di server pusat, reload dialplan-nya, lalu hubungi
4181, 4182 dan 4183 dari telepon 201. Tebak baris `Executing` pertama dari setiap
panggilan sebelum kamu melihatnya.
:::

## PR

::: homework
### Soal 1 — Baca petunjuknya

Baris mana yang kamu ubah untuk setiap kalimat?

1. "Calls reach you from 203.0.113.21 and 203.0.113.22."
2. "We identify you by your public address. Do not register."
3. "Numbers are delivered in the format 2100001000", tanpa 0 dan 62.
4. "Calls without a valid number in P-Asserted-Identity are rejected."

### Soal 2 — Nomor mana yang berdering?

Panggilan ke 02100001004 berdering di meja depan, dan layarnya menampilkan "Sales" di
depan nama penelepon. `exercises/18/homework/18a-01-which-line.conf`.

### Tantangan — Siapa yang bisa mengirim panggilan?

Orang asing mengirim `INVITE` untuk 02100001000 ke server-mu, dari alamat yang tidak
ada di `identify`. Apa yang terjadi, dan di mana kamu melihatnya? Apa yang berubah
kalau kamu menulis `match=0.0.0.0/0` "supaya semua server provider berfungsi"?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](18a-provider-variants-solutions.html).
