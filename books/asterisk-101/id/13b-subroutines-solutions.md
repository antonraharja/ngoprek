# 13b. Subrutin — Solusi PR

Coba setiap soal sendiri dulu.

## Soal 1 — Goto atau Gosub?

**Soal.** Pilih jenis lompatan yang tepat.

**Cara berpikir.** Tanyakan apakah masih ada yang terjadi *setelahnya* di tempat
asalmu.

**Solusi yang dikerjakan.**

1. `Goto`. Panggilannya tetap di tim support.
2. `Gosub`. Setelah log ditulis, panggilannya masih harus dilakukan.
3. `Goto`. Pesannya mengakhiri panggilan.
4. `Gosub`, dengan `Return(yes)` dan `Return(no)`.

**Kesalahan umum.** Memakai `Gosub` di mana-mana karena kemampuannya lebih
banyak. Pembaca lalu mencari jalan kembalinya, padahal tidak ada.

## Soal 2 — Apakah diteruskan?

**Soal.** Sebuah subrutin yang menjawab ya atau tidak, dan sebuah extension yang
memakai jawabannya.

**Cara berpikir.** Subrutin tidak tahu apa-apa tentang suara. Subrutin melihat ke
database dan mengembalikan sebuah kata. Extension-nya tidak tahu apa-apa tentang
database.

**Solusi yang dikerjakan.**

```ini
[services]
exten = _3137550[1-4],1,Answer()
    same = n,Gosub(is-forwarded,s,1(${EXTEN:4}))
    same = n,GotoIf($["${GOSUB_RETVAL}" = "yes"]?on)
    same = n,Playback(call-forwarding&de-activated)
    same = n,Hangup()
    same = n(on),Playback(call-forwarding&activated)
    same = n,Hangup()

[is-forwarded]
exten = s,1,GotoIf($["${DB(forward/${ARG1})}" = ""]?no)
    same = n,Return(yes)
    same = n(no),Return(no)
```

**Kesalahan umum.** Memakai `${EXTEN}` di dalam subrutin. Di sana isinya `s`.
Itulah sebabnya nomornya diberikan sebagai argumen.

## Tantangan — Tiga kesalahan

**Soal.** 3138 seharusnya mengucapkan 5, 10, 5.

**Cara berpikir.** Baca dulu baris `Gosub` di console. Kalau argumennya tidak
sampai, tidak ada yang bisa benar setelah itu.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3138,1,Answer()
    same = n,Set(NUMBER=5)
    same = n,SayNumber(${NUMBER})
    same = n,Gosub(double,s,1(${NUMBER}))
    same = n,SayNumber(${GOSUB_RETVAL})
    same = n,SayNumber(${NUMBER})
    same = n,Hangup()

[double]
exten = s,1,Set(LOCAL(NUMBER)=$[${ARG1} * 2])
    same = n,Return(${NUMBER})
```

1. Argumennya ditulis setelah koma, bukan di dalam tanda kurung.
2. Tanpa `LOCAL()`, subrutin mengubah `NUMBER` milik pemanggilnya, dan angka
   terakhir menjadi salah.
3. `Return()` tanpa nilai tidak mengembalikan apa-apa.

**Kesalahan umum.** Berhenti begitu 10 terucap. Tanpa `LOCAL()` kamu mendengar
5, 10, 10.

## Selesai?

Subrutin di halaman ini membaca database. Halaman berikutnya membahas database
itu sendiri: [13c](13c-astdb.html).
