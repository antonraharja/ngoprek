# 19. Panggilan keluar

Setiap panggilan keluar memakan biaya, dan harganya tergantung nomornya. Di bab
ini kamu mengelompokkan nomor, menentukan siapa yang boleh memakai kelompok
mana, dan membatasi kerugian kalau ada yang salah.

## 9 untuk saluran luar

Untuk menelepon ke luar, orang menekan 9 dulu. Tanpa itu, Asterisk tidak bisa
tahu apakah 5501 adalah seorang rekan kerja atau awal dari sebuah nomor di kota
itu. Angka 9 dibuang sebelum nomornya dikirim.

Bab ini memakai cara penulisan nomor di Indonesia. Kalau kamu tinggal di tempat
lain, pattern-nya berubah, tapi idenya tetap sama.

| Yang ditekan | Jenis | Pattern |
|---|---|---|
| 110, 112, 113, 115, 118, 119 | darurat | `_11[023589]` |
| 9 2000000 | lokal | `_9NXXXXX.` |
| 9 021 00001234 | interlokal | `_90[2-79]XXXXX.` |
| 9 0840 00000001 | seluler | `_908XXXXXXX.` |
| 9 00 ... | internasional | `_900ZXXXXX.` |

## Satu context untuk setiap jenis

`exercises/19/extensions.d/outbound.conf` dimulai dengan tiga variabel global,
lalu punya satu context untuk setiap kelompok harga:

```ini
[globals]
; The number other people see when we call them.
OUR_NUMBER=02100001000
; How many outside calls may run at the same time.
MAX_OUTSIDE_CALLS=2
; Callers must enter this PIN for international calls. Use digits only.
INTERNATIONAL_PIN=CHANGE-ME
```

Yang paling kecil:

```ini
[out-local]
exten = _9NXXXXX.,1,Gosub(dial-out,s,1(${EXTEN:1}))
    same = n,Hangup()
```

`${EXTEN:1}` membuang angka 9. Semua yang lain terjadi di sebuah subrutin yang
dipakai bersama oleh semua kelompok:

```ini
[dial-out]
exten = s,1,NoOp(Outside call from ${CALLERID(num)} to ${ARG1})
    same = n,Set(GROUP()=outside)
    same = n,GotoIf($[${GROUP_COUNT(outside)} > ${MAX_OUTSIDE_CALLS}]?full)
    same = n,Set(CALLERID(num)=${OUR_NUMBER})
    same = n,Dial(PJSIP/${ARG1}@provider,60)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
    same = n(full),Playback(all-circuits-busy-now)
    same = n,Return()
    same = n(busy),Busy(10)
    same = n,Return()
    same = n(noanswer),Playback(number-not-answering)
    same = n,Return()
```

1. `GROUP()=outside` memasukkan panggilan ini ke grup bernama `outside`.
2. `GROUP_COUNT(outside)` adalah jumlah panggilan di grup itu. Kalau lebih dari
   yang diizinkan, penelepon mendengar bahwa semua saluran sibuk.
3. Caller ID diganti menjadi nomor kantor. 5501 tidak berarti apa-apa bagi
   orang di luar, dan sebagian besar provider menolak nomor yang bukan milikmu.
4. `Dial` mengirim panggilan melalui provider.
5. Setiap hasil mendapat jawabannya sendiri.

Batas ini punya dua tujuan. Koneksi internetmu hanya sanggup membawa sejumlah
panggilan tertentu. Dan kalau ada yang mencuri sebuah password, ia hanya bisa
melakukan dua panggilan sekaligus, bukan dua ratus.

## Nomor darurat

```ini
[out-emergency]
exten = _11[023589],1,NoOp(EMERGENCY call from ${CALLERID(num)} to ${EXTEN})
    same = n,Set(CALLERID(num)=${OUR_NUMBER})
    same = n,Dial(PJSIP/${EXTEN}@provider,60)
    same = n,Hangup()
exten = _911[023589],1,Goto(${EXTEN:1},1)
```

Nomor-nomor ini berbeda dari semua yang lain:

- Bisa dipakai **dengan dan tanpa** angka 9. Dalam keadaan darurat, tidak ada
  yang ingat angka 9.
- Tidak dihitung dan tidak dibatasi.
- **Setiap** telepon bisa menghubunginya, termasuk gudang. Kalau kamu
  menambahkan context sendiri, seperti lobi di Bab 12, include `out-emergency`
  di sana juga.

::: warn
Nomor mana yang berfungsi, dan siapa yang menjawabnya, berbeda di setiap
daerah. Periksa daftar resmi untuk daerahmu dan sesuaikan pattern-nya.
Tanyakan ke provider-mu apakah panggilan darurat memang disambungkan, dan
alamat mana yang dilihat layanan darurat. Banyak provider internet tidak
menyambungkannya, atau mengirimnya ke kota yang salah. Sediakan ponsel atau
saluran telepon biasa untuk keadaan darurat, dan tempelkan label di telepon.
Jangan pernah menguji dengan menghubungi nomor aslinya. Tanyakan ke provider.
:::

## Panggilan internasional dengan PIN

```ini
[out-international]
exten = _900ZXXXXX.,1,Answer()
    same = n,Authenticate(${INTERNATIONAL_PIN},,4)
    same = n,Gosub(dial-out,s,1(${EXTEN:1}))
    same = n,Hangup()
```

`Authenticate` meminta PIN, di sini empat digit (argumen terakhir), dan
mengakhiri panggilan setelah tiga kali salah. Ganti PIN-nya sebelum kamu
memasang file ini. PIN harus terdiri dari digit. `CHANGE-ME` tidak bisa diketik
di telepon, jadi panggilan internasional tetap tertutup sampai kamu mengisinya.

Penipuan hampir selalu menuju nomor di negara lain. Kalau tidak ada orang di
kantormu yang menelepon ke luar negeri, jangan pakai `out-international`, dan
minta provider memblokir panggilan ini juga di sisi mereka.

## Siapa boleh menghubungi apa

`exercises/19/extensions.d/phones.conf` sekarang berisi rencana lengkap untuk
kantor:

```ini
[office]
include = out-emergency
include = internal
include = services
include = to-branch
include = out-local
include = out-long-distance
include = out-mobile
include = out-international
include = invalid

[store]
include = out-emergency
include = internal
include = services
include = to-branch
include = out-local
include = invalid

[warehouse]
include = out-emergency
include = internal
include = invalid
```

Bandingkan dengan tabel di [proyek Bagian 1](project-00-office-plan.html).
`out-emergency` ada di urutan pertama di setiap context, `invalid` di urutan
terakhir.

## Pasang dan uji

Isi PIN-nya, lalu:

```bash
nano exercises/19/extensions.d/outbound.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/19/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Provider latihan menjawab setiap nomor dan membacakannya kembali:

| Dari | Tekan | Hasil yang diharapkan |
|---|---|---|
| 101 | 92000000 | "you entered", lalu 2000000 |
| 101 | 902100009999 | nada sibuk |
| 103 | 92000000 | berhasil |
| 103 | 9084000000001 | "cannot be completed" |
| 104 | 92000000 | "cannot be completed" |
| 104 | 112 | berhasil (dengan provider latihan) |
| 101 | 900999000000 | meminta PIN |

::: warn
Uji nomor darurat **hanya** selama trunk-nya menuju ke provider latihanmu
sendiri.
:::

Untuk memeriksa izinnya, tidak perlu ada yang menelepon:

```bash
sudo asterisk -rx "dialplan show 9084000000001@store"
```

Entri pertama harus yang berasal dari `[invalid]`.

::: try-this
Ubah menjadi `MAX_OUTSIDE_CALLS=1`, reload, dan lakukan dua panggilan keluar
pada saat yang sama. Apa yang didengar penelepon kedua? Kembalikan setelah itu.
:::

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [19a Pattern untuk nomormu sendiri](19a-patterns-for-your-numbers.html)
- [19b Batas, PIN pribadi dan provider kedua](19b-limits-and-second-provider.html)

## PR

::: homework
### Soal 1 — Context mana?

Context mana yang menangani setiap nomor, dan siapa yang boleh menekannya:
kantor, toko, atau gudang?

1. 9118
2. 900999000000
3. 93000000
4. 9022000001
5. 5601

### Soal 2 — Bebas pulsa

Nomor yang dimulai dengan 0800 tidak memakan biaya bagi penelepon. Izinkan
setiap telepon menghubunginya. `exercises/19/homework/01-toll-free.conf`.

### Soal 3 — Jangan terlalu lama

3193 menghubungi 02100001234 selama paling lama 60 detik, dengan peringatan 20
detik sebelum berakhir. `exercises/19/homework/02-time-limit.conf`.

### Tantangan — Provider kedua

Kalau provider pertama tidak menjawab, panggilan harus lewat provider kedua,
`provider2`. Nilai `DIALSTATUS` mana yang menunjukkan bahwa provider-nya yang
gagal, bukan orang yang kamu hubungi? Tulis perubahannya untuk `[dial-out]`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](19-outbound-routes-solutions.html).
