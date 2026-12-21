# 13. Logika dalam dialplan

Kantor tutup jam lima. Seorang rekan meneruskan panggilannya selama
bepergian. Untuk menangani ini, dialplan harus melihat jam, mengingat nilai,
dan memakai ulang langkah-langkah tanpa menyalinnya.

## Waktu

`GotoIfTime` melompat kalau waktu saat ini berada di dalam sebuah rentang:

    GotoIfTime(times,weekdays,days of the month,months?label)

| Contoh | Arti |
|---|---|
| `08:00-17:00,mon-fri,*,*` | Senin sampai Jumat, jam 8 sampai 17 |
| `*,sat&sun,*,*` | akhir pekan |
| `*,*,17,aug` | 17 Agustus |
| `*,*,24-31,dec` | minggu terakhir bulan Desember |

`*` berarti *apa saja*. Menit terakhir sebuah rentang waktu masih dihitung:
`08:00-17:00` berakhir saat jam menunjukkan 17:01.

Nomor kantor 5500 membuat meja depan berdering selama jam kerja. Di waktu
lain, penelepon mendengar bahwa nomor itu sedang tidak aktif:

```ini
exten = 5500,1,GotoIfTime(08:00-17:00,mon-fri,*,*?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(open),Gosub(ring-phone,s,1(101,20))
    same = n,Hangup()
```

Yang menentukan adalah jam dan zona waktu server, jadi periksa `date` kalau
5500 melakukan hal yang salah.

## Sebuah subrutin

"Buat telepon berdering, lalu tangani sibuk dan tidak dijawab" dibutuhkan
untuk 5501 sampai 5504 dan untuk 5500. Tulis satu kali, lalu panggil dengan
`Gosub`:

```ini
[ring-phone]
exten = s,1,Dial(PJSIP/${ARG1},${ARG2})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,Playback(vm-nobodyavail)
    same = n,Return()
    same = n(busy),Busy(10)
    same = n,Return()
```

    Gosub(context,extension,priority(argument1,argument2))

`Gosub(ring-phone,s,1(101,20))` melompat ke extension `s` di `[ring-phone]`.
Di sana, `${ARG1}` adalah `101` dan `${ARG2}` adalah `20`. `Return()` kembali
ke langkah setelah `Gosub`. `s` adalah nama yang biasa dipakai untuk extension
yang tidak ditekan oleh siapa pun.

Di contoh-contoh lama kamu akan menemukan `Macro()` untuk keperluan ini.
Fitur itu sudah dihapus di Asterisk 21.

## Mengingat sesuatu

Variabel channel hilang saat panggilan berakhir. **AstDB** adalah database
kecil di dalam Asterisk yang menyimpan nilai, bahkan setelah restart. Sebuah
nilai punya family dan key, seperti folder dan nama file:

    Set(DB(forward/5502)=5503)        ; store
    ${DB(forward/5502)}               ; read, empty if it does not exist
    ${DB_DELETE(forward/5502)}        ; read and delete

Dengan ini, orang bisa meneruskan panggilannya dari teleponnya sendiri:
`*725503` meneruskan ke 5503, `*73` mengakhirinya.

```ini
[services]
exten = _*72550[1-4],1,Answer()
    same = n,Set(DB(forward/${CALLERID(num)})=${EXTEN:3})
    same = n,Wait(1)
    same = n,Playback(call-forwarding&is-set-to)
    same = n,SayDigits(${EXTEN:3})
    same = n,Hangup()

exten = *73,1,Answer()
    same = n,Set(OLD=${DB_DELETE(forward/${CALLERID(num)})})
    same = n,Wait(1)
    same = n,Playback(call-forwarding&de-activated)
    same = n,Hangup()
```

`${CALLERID(num)}` adalah extension telepon yang menelepon, jadi setiap orang
hanya bisa meneruskan nomornya sendiri. Pattern `_*72550[1-4]` hanya menerima
extension kita sendiri sebagai tujuan. Tanpa batasan itu, seseorang bisa
meneruskan telepon kantor ke nomor mahal di negara lain.

## Memakai yang sudah disimpan

`[internal]` melihat ke database sebelum membuat telepon berdering:

```ini
[internal]
exten = _550[1-4],1,NoOp(Internal call from ${CALLERID(num)} to ${EXTEN})
    same = n,Set(TARGET=${EXTEN})
    same = n,ExecIf($["${DB(forward/${EXTEN})}" != ""]?Set(TARGET=${DB(forward/${EXTEN})}))
    same = n,Gosub(ring-phone,s,1(1${TARGET:2},20))
    same = n,Hangup()
```

`ExecIf(condition?application)` menjalankan satu aplikasi kalau kondisinya
benar, dan bagaimanapun hasilnya tetap lanjut ke baris berikutnya. Jadi
`TARGET` adalah nomor yang ditekan, kecuali kalau ada penerusan.

## Pasang dan coba

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Dari 102, tekan `*725503`. Kamu mendengar "call forwarding is set to", lalu
nomornya. Lihat isi database:

```bash
sudo asterisk -rx "database show forward"
```

Output:

    /forward/5502                                     : 5503
    1 results found.

Sekarang hubungi 5502 dari 101:

    -- Executing [5502@office:2] Set("PJSIP/101-00000001", "TARGET=5502") in new stack
    -- Executing [5502@office:3] ExecIf("PJSIP/101-00000001", "1?Set(TARGET=5503)") in new stack
    -- Executing [5502@office:4] Gosub("PJSIP/101-00000001", "ring-phone,s,1(103,20)") in new stack
    -- Executing [s@ring-phone:1] Dial("PJSIP/101-00000001", "PJSIP/103,20") in new stack

Tekan `*73` dari 102 untuk mengakhirinya.

::: note
Beberapa telepon memakai kode `*` untuk dirinya sendiri dan tidak
mengirimkannya. Kalau tidak ada yang muncul di console, cari "feature codes"
atau "dial plan" di pengaturan telepon.
:::

::: try-this
Teruskan 5502 ke 5503, dan 5503 ke 5502. Apa yang terjadi saat seseorang
menghubungi 5502? Tebak dulu dari dialplan, lalu coba.
:::

## Keempat alat

| Alat | Pertanyaan yang dijawabnya |
|---|---|
| `GotoIf` | Apakah kondisi ini benar? Kalau ya, lompat. |
| `ExecIf` | Apakah kondisi ini benar? Kalau ya, lakukan satu hal. |
| `GotoIfTime` | Apakah sekarang jam atau hari yang ini? Kalau ya, lompat. |
| `Gosub` | Bisakah langkah-langkah ini dipakai ulang? |

## Lebih lanjut tentang bab ini

Tiga halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [13a Jam buka dan hari libur](13a-opening-hours.html)
- [13b Subrutin](13b-subroutines.html)
- [13c Ingatan untuk dialplan](13c-astdb.html)

## PR

::: homework
### Soal 1 — Istirahat makan siang

3131 membuat 101 berdering dari 08:00 sampai 12:00 dan 13:00 sampai 17:00.
Selama makan siang nomor itu memutar `please-try-call-later`, di waktu lain
`ss-noservice`. `exercises/13/homework/01-lunch-break.conf`.

### Soal 2 — Jangan ganggu

`*78` menyalakan "jangan ganggu" untuk extension penelepon, `*79`
mematikannya. 3132 membuat 5502 berdering kecuali kalau fitur itu menyala.
`exercises/13/homework/02-do-not-disturb.conf`.

### Tantangan — Hitung panggilannya

Setiap panggilan ke 3134 menambahkan satu ke sebuah angka di database lalu
mengucapkannya. `exercises/13/homework/03-visitor-counter.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13-logic-solutions.html).
