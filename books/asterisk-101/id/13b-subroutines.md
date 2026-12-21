# 13b. Subrutin

Subrutin `ring-phone` di Bab 13 melakukan sesuatu lalu kembali. Di halaman ini,
subrutin juga **menjawab pertanyaan**, menyimpan variabelnya sendiri, dan
menyelesaikan masalah yang belum dijawab Bab 13: dua telepon yang saling
diteruskan.

Contoh-contohnya ada di `exercises/13/practice/13b-subroutines.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/practice/13b-subroutines.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Goto dan Gosub

| | `Goto` | `Gosub` |
|---|---|---|
| Melompat ke tempat lain | ya | ya |
| Mengingat dari mana asalnya | tidak | ya |
| Membawa argumen | tidak | ya, `ARG1`, `ARG2`, ... |
| Kembali | tidak | ya, di `Return()` |

Pakai `Goto` saat panggilan berpindah, misalnya dari menu ke queue. Pakai
`Gosub` saat kamu membutuhkan sesuatu dikerjakan lalu ingin melanjutkan.

## Subrutin yang menjawab

```ini
; Returns yes during office hours, otherwise no.
[is-open]
exten = s,1,GotoIfTime(08:00-16:59,mon-fri,*,*?open)
    same = n,Return(no)
    same = n(open),Return(yes)
```

Teks di dalam `Return(...)` disimpan di variabel `GOSUB_RETVAL`. 4133
memakainya:

```ini
exten = 4133,1,Gosub(is-open,s,1)
    same = n,NoOp(is-open returned ${GOSUB_RETVAL})
    same = n,GotoIf($["${GOSUB_RETVAL}" = "yes"]?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(open),Playback(hello-world)
    same = n,Hangup()
```

Di malam hari:

    -- Executing [4133@office:1] Gosub("PJSIP/101-00000024", "is-open,s,1") in new stack
    -- Executing [s@is-open:1] GotoIfTime("PJSIP/101-00000024", "08:00-16:59,mon-fri,*,*?open") in new stack
    -- Executing [s@is-open:2] Return("PJSIP/101-00000024", "no") in new stack
    -- Executing [4133@office:2] NoOp("PJSIP/101-00000024", "is-open returned no") in new stack

Sekarang jam bukanya hanya ditulis satu kali. Nomor kantor, menu suara, dan toko
semuanya bisa bertanya ke `is-open`, dan masing-masing memutuskan sendiri apa
yang dilakukan dengan jawaban "no".

::: note
`Gosub` berikutnya mengganti isi `GOSUB_RETVAL`. Kalau jawabannya dibutuhkan
nanti, langsung simpan di variabelmu sendiri: `Set(OPEN=${GOSUB_RETVAL})`.
:::

## Variabel miliknya sendiri

Subrutin berjalan di panggilan yang sama, jadi subrutin melihat dan mengubah
variabel milik pemanggilnya. Itu menjadi masalah kalau keduanya memakai nama yang
sama. 4134 mengisi `COUNT` dengan 100, lalu memanggil subrutin yang juga
menghitung dengan `COUNT`:

```ini
exten = 4134,1,Answer()
    same = n,Set(COUNT=100)
    same = n,Gosub(countdown,s,1(3))
    same = n,NoOp(COUNT is still ${COUNT})
    same = n,Hangup()

[countdown]
exten = s,1,Set(LOCAL(COUNT)=${ARG1})
    same = n(again),SayNumber(${COUNT})
    same = n,Set(COUNT=$[${COUNT} - 1])
    same = n,GotoIf($[${COUNT} > 0]?again)
    same = n,Return()
```

`LOCAL(COUNT)` membuat `COUNT` baru yang hanya ada sampai `Return()`. Setelah itu
nilai yang lama kembali:

    -- Executing [s@countdown:1] Set("PJSIP/101-00000025", "LOCAL(COUNT)=3") in new stack
    ...
    -- Executing [s@countdown:3] Set("PJSIP/101-00000025", "COUNT=0") in new stack
    -- Executing [s@countdown:5] Return("PJSIP/101-00000025", "") in new stack
    -- Executing [4134@office:4] NoOp("PJSIP/101-00000025", "COUNT is still 100") in new stack

`LOCAL()` hanya ditulis di tempat variabelnya dibuat. Argumen `ARG1`, `ARG2`
sudah lokal dengan sendirinya.

Jadikan kebiasaan: setiap variabel yang dibuat subrutin untuk dirinya sendiri
mendapat `LOCAL()`. Yang ingin dikembalikannya lewat `Return()`.

::: try-this
Ganti `LOCAL(COUNT)` dengan `COUNT`, reload, lalu hubungi 4134 lagi. Angka berapa
yang ditampilkan langkah 4 sekarang?
:::

## Ikuti semua penerusan

5502 diteruskan ke 5503, dan 5503 ke 5504. Dengan dialplan Bab 13, panggilan ke
5502 membuat 5503 berdering, karena dialplan itu hanya melihat ke database satu
kali. Kalau dialplan terus-menerus melihat, dua telepon yang saling diteruskan
akan membuatnya berjalan selamanya. Subrutin dengan penghitung menyelesaikan
keduanya:

```ini
; Returns the extension at the end of a chain of forwardings. After five
; steps it is a circle: return the extension that was dialled.
[find-target]
exten = s,1,Set(LOCAL(NUM)=${ARG1})
    same = n,Set(LOCAL(STEPS)=0)
    same = n(again),Set(LOCAL(NEXT)=${DB(forward/${NUM})})
    same = n,GotoIf($["${NEXT}" = ""]?found)
    same = n,Set(STEPS=$[${STEPS} + 1])
    same = n,GotoIf($[${STEPS} > 5]?circle)
    same = n,Set(NUM=${NEXT})
    same = n,Goto(again)
    same = n(found),Return(${NUM})
    same = n(circle),Return(${ARG1})
```

Subrutin ini punya dua akhir, dan masing-masing punya `Return` sendiri. 4135 dan
sebuah extension memanggilnya:

```ini
exten = _4135550[1-4],1,Gosub(find-target,s,1(${EXTEN:4}))
    same = n,Set(TARGET=${GOSUB_RETVAL})
    same = n,NoOp(${EXTEN:4} ends at ${TARGET})
    same = n,Gosub(ring-phone,s,1(1${TARGET:2},20))
    same = n,Hangup()
```

Siapkan rantainya, lalu tekan 41355502:

```bash
sudo asterisk -rx "database put forward 5502 5503"
sudo asterisk -rx "database put forward 5503 5504"
```

Output:

    -- Executing [s@find-target:9] Return("PJSIP/101-00000026", "5504") in new stack
    -- Executing [41355502@office:2] Set("PJSIP/101-00000026", "TARGET=5504") in new stack
    -- Executing [41355502@office:3] NoOp("PJSIP/101-00000026", "5502 ends at 5504") in new stack
    -- Executing [41355502@office:4] Gosub("PJSIP/101-00000026", "ring-phone,s,1(104,20)") in new stack

Tutup lingkarannya dengan `database put forward 5504 5502`, lalu tekan lagi.
`find-target` berputar sampai `STEPS` menjadi 6, lalu mengembalikan 5502, nomor
yang ditekan. Telepon 5502 berdering, seolah-olah tidak ada yang diteruskan.
Hapus nilai percobaannya setelah itu:

```bash
sudo asterisk -rx "database deltree forward"
```

4135 memakai dua subrutin berturut-turut. Masing-masing mengerjakan satu hal dan
punya nama yang mengatakan apa itu. Bandingkan dengan satu extension panjang yang
mengerjakan semuanya.

## Return yang hilang

4136 memanggil sebuah subrutin tanpa `Return()`:

    -- Executing [4136@office:1] Gosub("PJSIP/101-0000002a", "no-return,s,1") in new stack
    -- Executing [s@no-return:1] Playback("PJSIP/101-0000002a", "beep") in new stack
    -- Auto fallthrough, channel 'PJSIP/101-0000002a' status is 'UNKNOWN'

Langkahnya habis di dalam subrutin, dan panggilannya berakhir di sana. Baris
setelah `Gosub` tidak pernah tercapai. Kebalikannya, `Return()` yang dicapai
dengan `Goto`, menghasilkan `Return without Gosub: stack is unallocated` dan juga
mengakhiri panggilan.

| Kesalahan | Yang kamu lihat |
|---|---|
| Tidak ada `Return()` | `Auto fallthrough` di context subrutin |
| `Goto` sebagai ganti `Gosub` | `Return without Gosub` |
| `Gosub(double,s,1,5)` | `ARG1` kosong. Argumen ditulis di dalam tanda kurung: `1(5)`. |

## PR

::: homework
### Soal 1 — Goto atau Gosub?

1. Penelepon menekan 1 di sebuah menu dan harus sampai ke tim support.
2. Sebelum setiap panggilan ke luar, nomornya harus ditulis ke sebuah log.
3. Setelah jam buka, panggilan menuju pesan yang mengakhirinya.
4. Tiga extension perlu tahu apakah hari ini libur.

### Soal 2 — Apakah diteruskan?

3137 dan sebuah extension mengucapkan "call forwarding activated" atau
"de-activated". Tulis subrutin `is-forwarded` yang mengembalikan `yes` atau `no`.
`exercises/13/homework/13b-01-is-forwarded.conf`.

### Tantangan — Tiga kesalahan

3138 seharusnya mengucapkan 5, 10, 5. Temukan tiga kesalahan.
`exercises/13/homework/13b-02-fix-the-subroutine.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13b-subroutines-solutions.html).
