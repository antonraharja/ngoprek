# 19b. Batas, PIN pribadi dan provider kedua

Bab 19 punya satu batas, satu PIN dan satu provider untuk seluruh kantor. Halaman ini
memperhalus semuanya: batas untuk setiap telepon, PIN untuk setiap orang, dan jalan
keluar kedua kalau yang pertama gagal.

Ketiganya ada di `exercises/19/practice/19b-limits.conf`:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/19/practice/19b-limits.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

Nomor latihan 4191, 4192 dan 4193 diikuti oleh nomor di luar, tanpa angka 9. Semuanya
hanya menerima nomor lokal.

## Satu panggilan untuk setiap telepon

`GROUP()=outside` menghitung semua panggilan keluar bersama-sama. Kalau batasnya dua,
satu orang dengan dua panggilan menghalangi semua yang lain. Sebuah channel bisa
sekaligus berada di grup kedua, kalau kamu memberi grup itu sebuah **kategori**:

```ini
[one-each]
exten = s,1,Set(WHO=${CALLERID(num)})
    same = n,Set(GROUP(phone)=${WHO})
    same = n,GotoIf($[${GROUP_COUNT(${WHO}@phone)} > 1]?refuse)
    same = n,Gosub(dial-out,s,1(${ARG1}))
    same = n,Return()
    same = n(refuse),Log(WARNING,Outside call refused: ${WHO} already has one, wanted ${ARG1})
    same = n,Playback(all-circuits-busy-now)
    same = n,Return()
```

`GROUP(phone)=5501` berarti: di kategori `phone`, channel ini milik grup `5501`.
`[dial-out]` lalu menambahkan grup `outside` seperti sebelumnya. Selama panggilan:

    $ sudo asterisk -rx "group show channels"
    Channel                    Group                 Category
    PJSIP/101-0000003d         5501                  phone
    PJSIP/101-0000003d         outside               (default)

Panggilan kedua dari telepon yang sama:

    WARNING[3679][C-0000002b] Ext. s: Outside call refused: 5501 already has one, wanted 2000002

`WHO` diisi lebih dulu, karena `[dial-out]` mengganti caller ID dengan nomor kantor.
Kalau panggilannya berakhir, channel keluar dari grup-grupnya dengan sendirinya. Tidak
ada yang perlu dikurangi.

Cara yang sama membatasi hal-hal lain:

| Batas | Baris |
|---|---|
| untuk setiap departemen | `Set(GROUP(department)=store)` |
| untuk setiap provider | `Set(GROUP(trunk)=provider)` |
| hanya untuk panggilan internasional | `Set(GROUP(kind)=international)` |

::: note
`Log(WARNING,...)` menulis barismu sendiri ke `messages.log`. Pakai untuk setiap
penolakan yang berhubungan dengan uang atau akses. Percobaannya tidak akan kamu lihat
di tempat lain.
:::

## PIN untuk setiap orang

`Authenticate(${INTERNATIONAL_PIN},,4)` punya tiga kelemahan. Semua orang memakai PIN
yang sama, jadi tidak ada yang tahu siapa yang menelepon. Kalau seorang rekan keluar
dari perusahaan, semua yang lain membutuhkan PIN baru. Dan PIN-nya terbaca di log:

    Executing [900999000000@office:2] Authenticate("PJSIP/101-00000065", "4711,,4") in new stack

`Authenticate` bisa membaca file dengan satu baris untuk setiap orang, berisi nama dan
**hash** dari PIN-nya:

    $ read -rsp "PIN: " pin; echo
    $ printf '%s' "$pin" | md5sum
    $ sudo install -o asterisk -g asterisk -m 640 /dev/null /etc/asterisk/pins.txt
    $ sudo nano /etc/asterisk/pins.txt

Perintah ketiga membuat file kosong, jadi jalankan hanya sekali. Satu baris bentuknya
`budi:` dan 32 karakter dari `md5sum`, tanpa spasi. `read -s` tidak menampilkan PIN-nya
dan menjaganya supaya tidak masuk ke riwayat shell.

```ini
[personal-pin]
exten = _X.,1,Answer()
    same = n,Set(WHO=${CALLERID(num)})
    same = n,Set(WANTED=${EXTEN})
    same = n,Authenticate(/etc/asterisk/pins.txt,am,4)
    same = n,Set(PIN_OK=yes)
    same = n,Log(NOTICE,Outside call by ${CHANNEL(accountcode)} from ${WHO} to ${WANTED})
    same = n,Gosub(dial-out,s,1(${EXTEN}))
    same = n,Hangup()
exten = h,1,ExecIf($["${PIN_OK}" != "yes"]?Log(WARNING,No valid PIN from ${WHO} for ${WANTED}))
```

- Argumen pertama dimulai dengan `/`, jadi itu sebuah file, bukan PIN-nya.
- `m` membaca baris dengan nama dan hash. `a` menaruh namanya di **account code**
  channel. Dengan `m` saja, PIN-nya diperiksa tapi namanya tetap kosong.
- Setelah tiga kali salah, `Authenticate` menutup panggilan. Baris-baris di bawahnya
  tidak pernah dijalankan. `h` adalah extension yang dijalankan Asterisk setelah sebuah
  panggilan berakhir, jadi ia masih bisa menulis peringatannya.

Panggilan dengan PIN yang benar, dan satu dengan tiga PIN yang salah:

    NOTICE[4638][C-00000040] Ext. 2000003: Outside call by budi from 5501 to 2000003
    WARNING[4083][C-00000034] Ext. h: No valid PIN from 5501 for 2000003

Account code juga disimpan di catatan panggilan dari
[Bab 21](21-call-records.html), jadi di sana kamu bisa menjumlahkan panggilan setiap
orang.

::: warn
PIN dengan empat digit hanya punya 10000 kemungkinan. Siapa pun yang bisa membaca
`pins.txt` bisa mencoba semuanya dalam satu detik, meskipun ada hash. File itu hanya
boleh dibaca oleh `asterisk`, dan jangan dimasukkan ke backup yang bisa dibuka orang
lain. Pakai enam digit atau lebih untuk panggilan internasional, dan ubah juga argumen
terakhir `Authenticate`.
:::

## Provider kedua

Tantangan di Bab 19 menambahkan `Dial` kedua. `[two-providers]` melangkah lebih jauh:
ia melewati provider yang diketahui sedang mati, dan mencatat mana yang gagal dan
kenapa.

```ini
    same = n,Set(VIA=provider)
    same = n(try),Set(REASON=not reachable)
    same = n,GotoIf($["${DEVICE_STATE(PJSIP/${VIA})}" = "UNAVAILABLE"]?failed)
    same = n,Dial(PJSIP/${ARG1}@${VIA},60)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
    same = n,Set(REASON=${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n(failed),Log(WARNING,${VIA} failed for ${WHO} to ${ARG1}: ${REASON})
    same = n,GotoIf($["${VIA}" = "provider2"]?full)
    same = n,Set(VIA=provider2)
    same = n,Goto(try)
```

```flowchart
N a action 0 0 VIA = provider
N b decision 1 0 Bisa|dijangkau?
N c action 2 0 Dial lewat VIA
N d decision 3 0 Sibuk atau|tak dijawab?
N e oval 4 0 Beri tahu|penelepon
N f action 3 1 Tulis|ke log
N g decision 4 1 Apakah itu|provider2?
N h oval 5 1 Semua|sibuk
N i action 4 2 VIA =|provider2
E a b
E b c label=ya
E b f label=tidak
E c d
E d e label=ya
E d f label=tidak
E f g
E g h label=ya
E g i label=tidak
```

Setelah "VIA = provider2", alurnya kembali ke "Bisa dijangkau?" dengan nilai yang baru.

Provider kedua dimainkan oleh server ketiga, 192.168.1.32, dengan file provider dari
Bab 18. `exercises/19/practice/19b-provider2.conf` adalah trunk-nya di server pusat. Ia
tidak punya `registration`, karena kita hanya ingin mengirim panggilan lewat provider
ini, bukan menerimanya.

Kami menguji tiga kegagalan:

| Provider pertama | Yang tertulis di log | Penelepon menunggu |
|---|---|---|
| menolak panggilan dengan `503` | `provider failed for 5501 to 2888888: CONGESTION with cause 34` | tidak terasa |
| mati lebih dari satu menit | `provider failed for 5501 to 2000001: not reachable` | tidak terasa |
| baru saja mati | `provider failed for 5501 to 2000001: CHANUNAVAIL with cause 18` | 32 detik |

Baris terakhir adalah titik lemahnya. Selama pemeriksaan belum menyadari kerusakannya,
panggilan pertama menunggu sampai SIP menyerah. `qualify_frequency` yang lebih pendek,
misalnya 15, memperkecil celah ini. Lihat tantangan di
[17a](17a-one-call-two-servers.html).

Dua provider hanya membantu kalau keduanya tidak gagal bersamaan. Kalau keduanya
memakai saluran internet yang sama, satu kabel yang putus menghentikan keduanya.

::: warn
Panggilan darurat lebih membutuhkan ini daripada panggilan lain mana pun. Kalau kamu
punya provider kedua yang menyambungkannya, tambahkan `Dial` kedua di
`[out-emergency]`, tanpa batas dan tanpa PIN.
:::

## Batas di luar server-mu

Dialplan-mu adalah garis pertama, bukan satu-satunya. Minta kepada provider:

- pemblokiran untuk negara yang tidak pernah kamu telepon,
- batas uang per hari, yang setelah tercapai menghentikan panggilan,
- pemberitahuan kalau jumlah harian tidak wajar.

Semua ini tetap berfungsi kalau seseorang mengambil alih server-mu.

::: try-this
Hubungi 41912000001 dari 101, dan selama panggilan itu juga dari 102. Lalu coba
panggilan kedua dari 101. Bandingkan dengan `group show channels`.
:::

## Bersihkan

Sebelum [proyeknya](project-04-two-offices.html), hapus file latihan dari Bab 17 sampai
19 di server pusat:

    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/17?-*.conf /etc/asterisk/extensions.d/18?-*.conf /etc/asterisk/extensions.d/19?-*.conf'
    $ sudo sh -c 'rm -f /etc/asterisk/extensions.d/hw17*.conf /etc/asterisk/extensions.d/hw18*.conf /etc/asterisk/extensions.d/hw19*.conf'
    $ sudo sh -c 'rm -f /etc/asterisk/pjsip.d/18?-*.conf /etc/asterisk/pjsip.d/19?-*.conf'
    $ sudo asterisk -rx "core reload"

## PR

::: homework
### Soal 1 — Baca log-nya

Apa yang terjadi di setiap baris, dan apa yang kamu lakukan?

1. `No valid PIN from 5503 for 2000003`, sebelas kali antara 02:10 dan 02:25.
2. `provider failed for 5502 to 2000001: not reachable`, 40 kali sejak 09:00.
3. `Outside call refused: 5501 already has one`, setiap hari.
4. `provider failed for 5501 to 2111111: CHANUNAVAIL with cause 1`, satu kali, diikuti
   baris yang sama dengan `provider2`.

### Soal 2 — Panggilan dalam sehari

Izinkan setiap telepon 20 panggilan keluar per hari dan tulis setiap penolakan ke log.
`exercises/19/homework/19b-01-calls-per-day.conf`.

### Tantangan — Nomor yang salah

Di nomor 4 dari soal 1, percobaan kedua tidak ada gunanya: nomor yang tidak ada di satu
provider juga tidak ada di provider yang lain. Ubah `[two-providers]` supaya penyebab 1
mengakhiri percobaannya dengan pesannya sendiri.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](19b-limits-and-second-provider-solutions.html).
