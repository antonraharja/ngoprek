# 10. Pattern dan variabel

Dengan lima puluh telepon, kamu tidak ingin menulis lima puluh extension yang
bedanya hanya satu angka. Sebuah **pattern** menggambarkan banyak nomor
sekaligus, dan **variabel** memberi tahu nomor mana yang ditekan.

## Pattern

Extension yang diawali garis bawah adalah pattern:

| Karakter | Cocok dengan |
|---|---|
| `X` | satu digit dari 0 sampai 9 |
| `Z` | satu digit dari 1 sampai 9 |
| `N` | satu digit dari 2 sampai 9 |
| `[14-6]` | salah satu karakter yang disebut: 1, 4, 5, atau 6 |
| `.` | satu atau lebih karakter apa pun, hanya di akhir |
| `!` | nol atau lebih karakter, hanya di akhir |
| yang lain | karakter itu sendiri |

Contoh:

| Pattern | Cocok dengan | Tidak cocok dengan |
|---|---|---|
| `_55XX` | 5500 sampai 5599 | 550, 55001 |
| `_550[1-4]` | 5501 sampai 5504 | 5505 |
| `_9ZXXXXXX` | 9 dan tujuh digit, yang pertama bukan 0 | 90234567 |
| `_0X.` | 0, satu digit, dan minimal satu karakter lagi | 01 |

Tanpa garis bawah, `55XX` bukan pattern. Itu menjadi extension yang memang
berisi huruf X.

Kalau beberapa extension cocok, Asterisk mengambil yang **paling spesifik**,
bukan yang pertama di dalam file. Nomor yang persis menang atas pattern, dan
`_550X` menang atas `_55XX`.

::: warn
Jangan pakai pattern `_.`. Pattern itu juga cocok dengan extension internal
yang dipakai Asterisk sendiri, misalnya `h` untuk panggilan yang sudah
berakhir. Pakai `_X.` untuk "apa pun yang diawali digit".
:::

## Variabel tentang panggilan

| Variabel | Nilai |
|---|---|
| `${EXTEN}` | nomor yang ditekan |
| `${CONTEXT}` | context saat ini |
| `${CHANNEL}` | nama channel, misalnya `PJSIP/101-00000000` |
| `${CALLERID(num)}` | nomor penelepon |
| `${CALLERID(name)}` | nama penelepon |

Dua yang terakhir adalah **fungsi**: sebuah nama dengan argumen. Di dalam
dialplan, fungsi dipakai seperti variabel.

Sebagian dari sebuah nilai bisa dipotong dengan titik dua:

    ${EXTEN:start:length}

`start` adalah jumlah karakter yang dilewati. Nilai start yang negatif
dihitung dari akhir. Tanpa `length`, kamu mendapat semuanya sampai akhir.
Extension ini di `exercises/10/extensions.d/10-patterns.conf` mencetak
berbagai kemungkinannya:

```ini
; Show how ${EXTEN} is cut up. Dial 7 and any digits, and watch the console.
exten = _7X.,1,NoOp(EXTEN is ${EXTEN})
    same = n,NoOp(without the first digit: ${EXTEN:1})
    same = n,NoOp(the first three digits: ${EXTEN:0:3})
    same = n,NoOp(the last two digits: ${EXTEN:-2})
    same = n,NoOp(with 62 in front: 62${EXTEN:1})
    same = n,Answer()
    same = n,SayDigits(${EXTEN:1})
    same = n,Hangup()
```

Tekan 7081234:

    Executing [7081234@office:1] NoOp("PJSIP/101-00000000", "EXTEN is 7081234")
    Executing [7081234@office:2] NoOp("PJSIP/101-00000000", "without the first digit: 081234")
    Executing [7081234@office:3] NoOp("PJSIP/101-00000000", "the first three digits: 708")
    Executing [7081234@office:4] NoOp("PJSIP/101-00000000", "the last two digits: 34")
    Executing [7081234@office:5] NoOp("PJSIP/101-00000000", "with 62 in front: 62081234")

## Satu extension untuk semua telepon

Mulai sekarang, orang menekan empat digit: 5501 untuk telepon 101, 5502 untuk
telepon 102, dan seterusnya. Nama akunnya tidak berubah. Satu pattern
menangani semuanya:

```ini
; 5501 rings phone 101, 5502 rings phone 102, and so on.
exten = _55XX,1,NoOp(Call from ${CALLERID(num)} to ${EXTEN})
    same = n,Set(PHONE=1${EXTEN:2})
    same = n,Dial(PJSIP/${PHONE},20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

Untuk 5502:

1. `${EXTEN:2}` melewati dua karakter dari 5502 dan menyisakan `02`.
2. `PHONE` menjadi `1` diikuti `02`, yaitu `102`.
3. `Dial` menghubungi `PJSIP/102`.

Telepon baru 105 sekarang hanya membutuhkan akun, tanpa tambahan apa pun di
dialplan. 5505 sudah langsung jalan. (Mulai Bab 12, hanya extension yang ada
yang bisa dihubungi.)

## Tiga macam variabel

- **Variabel channel** adalah milik satu panggilan dan hilang bersamanya:
  `Set(PHONE=102)`.
- **Variabel global** ditulis di `[globals]` dalam `extensions.conf` dan
  nilainya sama untuk setiap panggilan. Pakai untuk nilai yang muncul di
  banyak tempat, misalnya nomor kantor.
- **Fungsi** seperti `CALLERID()` membaca atau mengubah sesuatu di dalam
  Asterisk. `Set(CALLERID(name)=Support)` mengubah nama yang ditampilkan
  telepon yang dihubungi.

Nama variabel membedakan huruf besar dan kecil. `${Phone}` dan `${PHONE}`
adalah dua variabel yang berbeda. Variabel yang tidak ada menghasilkan teks
kosong, tanpa error.

## Pasang

Kedua file dialplan memakai extension yang sama, jadi hapus yang lama:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/10/extensions.d/10-patterns.conf /etc/asterisk/extensions.d/
    $ sudo rm /etc/asterisk/extensions.d/09-basics.conf
    $ sudo asterisk -rx "dialplan reload"

::: try-this
Tanyakan ke Asterisk extension mana yang akan dipakai sebuah nomor, tanpa
menelepon: `dialplan show 5502@office`, `dialplan show 7081234@office`,
`dialplan show 1234@office`.
:::

::: note
Kalau dialplan terdiri dari beberapa file, nama file di output
`dialplan show` benar, tapi nomor barisnya terus dihitung dari satu file ke
file berikutnya.
:::

## Lebih lanjut tentang bab ini

Dua halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [10a Pattern mana yang menang](10a-which-pattern-wins.html)
- [10b Bekerja dengan nilai](10b-working-with-values.html)

## PR

Dua soal pertama dikerjakan di kertas.

::: homework
### Soal 1 — Mana yang cocok?

Nomor mana dari 5501, 5510, 55010, 0211234, 911, dan 110 yang cocok dengan
setiap pattern?

1. `_55XX`
2. `_550[1-5]`
3. `_0.`
4. `_[1-9]1X`
5. `_55X.`

### Soal 2 — Tulis pattern-nya

1. Semua nomor dari 2000 sampai 2999.
2. Nomor 3301, 3302, 3303, dan 3308.
3. Setiap nomor yang diawali 08 dan panjangnya sepuluh sampai tiga belas
   digit. Satu pattern tidak cukup.
4. `*72` diikuti tepat empat digit.

### Soal 3 — Ucapkan kembali

310 diikuti empat digit membacakan kembali keempat digit itu.
`exercises/10/homework/01-say-it-back.conf`.

### Tantangan — Siapa yang menelepon?

3104 memutar `hello-world` untuk telepon 101 dan `tt-monkeys` untuk yang
lainnya. `exercises/10/homework/02-who-is-calling.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](10-patterns-and-variables-solutions.html).
