# 13c. Ingatan untuk dialplan — Solusi PR

Coba setiap soal sendiri dulu. `database show` memberitahumu kapan saja apa yang
disimpan dialplan-mu.

## Soal 1 — Jenis yang mana?

**Soal.** Pilih tempat untuk empat nilai.

**Cara berpikir.** Tanyakan berapa lama nilainya harus bertahan, dan siapa yang
mengubahnya.

**Solusi yang dikerjakan.**

1. Variabel channel. Nilainya tidak berguna lagi saat panggilan berakhir.
2. AstDB. Nilainya diisi oleh satu panggilan dan dibaca oleh panggilan lain.
3. Variabel global. Nilainya sama untuk semua panggilan, dan hanya kamu yang
   mengubahnya.
4. Variabel channel. `Set(CALLED=${EXTEN})` sebelum `Gosub` sudah cukup.

**Kesalahan umum.** Memilih variabel global untuk nomor 2. Dialplan bisa
mengubahnya, tapi nilainya hilang setelah restart.

## Soal 2 — Telepon balik

**Soal.** Ingat penelepon terakhir dari setiap extension dan hubungi dia.

**Cara berpikir.** Ada dua orang. Saat 5502 menghubungi 5501, nilainya disimpan
*untuk 5501*. Saat 5501 menelepon balik, nomornya sendiri adalah key-nya. Jadi
key-nya adalah `EXTEN` di satu sisi dan `CALLERID(num)` di sisi lain.

**Solusi yang dikerjakan.**

```ini
[services]
exten = _3139550[1-4],1,NoOp(Call with memory)
    same = n,Set(DB(last/${EXTEN:4})=${CALLERID(num)})
    same = n,Goto(internal,${EXTEN:4},1)

exten = 3139,1,NoOp(Call back)
    same = n,Set(TARGET=${DB(last/${CALLERID(num)})})
    same = n,GotoIf($["${TARGET}" = ""]?nobody)
    same = n,Goto(internal,${TARGET},1)
    same = n(nobody),Playback(im-sorry)
    same = n,Hangup()
```

Supaya berlaku untuk setiap panggilan, taruh baris dengan `last/` di `internal`,
dengan `${EXTEN}` sebagai ganti `${EXTEN:4}`.

**Kesalahan umum.** Menyimpan nilainya setelah `Goto`. Baris itu tidak pernah
tercapai.

## Tantangan — Buka lagi sendiri

**Soal.** "Tutup" hanya berlaku hari ini.

**Cara berpikir.** Jangan bertanya apakah ada sebuah nilai, tapi apakah nilainya
tanggal hari ini. Nilai kemarin lalu tidak cocok lagi dengan sendirinya, dan
tidak ada yang perlu menghapusnya.

**Solusi yang dikerjakan.**

```ini
exten = *74,1,Answer()
    same = n,Wait(1)
    same = n,Set(TODAY=${STRFTIME(,,%Y-%m-%d)})
    same = n,GotoIf($["${DB(office/closed)}" = "${TODAY}"]?reopen)
    same = n,Set(DB(office/closed)=${TODAY})
    same = n,Playback(activated)
    same = n,Hangup()
    same = n(reopen),Set(OLD=${DB_DELETE(office/closed)})
    same = n,Playback(de-activated)
    same = n,Hangup()

exten = 4137,1,GotoIf($["${DB(office/closed)}" = "${STRFTIME(,,%Y-%m-%d)}"]?closed)
    same = n,Goto(internal,5500,1)
    same = n(closed),Playback(ss-noservice)
    same = n,Hangup()
```

**Kesalahan umum.** Hanya mengubah salah satu dari dua extension. Keduanya harus
sepakat tentang arti nilainya.

## Selesai?

Dengan context, waktu, subrutin, dan ingatan, kamu bisa membangun
[proyek Bagian 3](project-02-office-phone-system.html).
