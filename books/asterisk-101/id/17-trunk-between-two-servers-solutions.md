# 17. Trunk antara dua server — Solusi PR

Coba setiap soal sendiri dulu. Gambar kedua server sebagai dua kotak dan
panggilannya sebagai garis yang melewati keduanya.

## Soal 1 — Lacak satu panggilan

**Soal.** Ikuti panggilan dari telepon 201 ke 5502.

**Cara berpikir.** Di setiap server, tanyakan: di context mana panggilan itu
tiba, dan extension mana yang cocok?

**Solusi yang dikerjakan.**

1. Cabang: telepon 201 punya `context=office`. `[office]` meng-include
   `internal` dan `to-main`. `_55XX` di `[to-main]` cocok.
2. Cabang: `Dial(PJSIP/5502@main,30)`.
3. Kantor pusat: request-nya datang dari 192.168.1.22, jadi `identify`
   memberikannya ke endpoint `branch`, dengan context `from-branch`.
4. Kantor pusat: `[from-branch]` meng-include `internal`. `_550[1-4]` cocok.
5. Kantor pusat: `Gosub(ring-phone,...)`, lalu `Dial(PJSIP/102,20)`.

**Kesalahan umum.** Menganggap panggilan tiba di `[office]` milik server pusat.
Context mengikuti endpoint tempat panggilan *masuk*.

## Soal 2 — Cabang kedua

**Soal.** Tulis sisi server pusat untuk cabang di 192.168.1.32.

**Cara berpikir.** Salin file-file cabang pertama dan ganti tiga hal: nama,
alamat, dan digitnya.

**Solusi yang dikerjakan.**

```ini
[branch2]
type=endpoint
context=from-branch2
disallow=all
allow=g722,ulaw,alaw
direct_media=no
aors=branch2

[branch2]
type=aor
contact=sip:192.168.1.32:5060
qualify_frequency=60

[branch2]
type=identify
endpoint=branch2
match=192.168.1.32

; ---- extensions.d/branch2.conf ----
[to-branch2]
exten = _57XX,1,NoOp(Call from ${CALLERID(num)} to branch 2: ${EXTEN})
    same = n,Dial(PJSIP/${EXTEN}@branch2,30)
    same = n,Hangup()

[from-branch2]
include = internal
```

Include `to-branch2` di `[office]` dan `[store]`.

**Kesalahan umum.** Mengubah alamat di `contact` dan melupakan `match`.
Panggilan ke cabang berhasil, panggilan dari cabang ditolak.

## Tantangan — Cabang ke cabang

**Soal.** Buat server pusat menghubungkan panggilan antara dua cabang.

**Cara berpikir.** Panggilan dari cabang 1 tiba di `from-branch`. Supaya bisa
diteruskan ke cabang 2, context itu harus berisi 57XX.

**Solusi yang dikerjakan.**

    [from-branch]
    include = internal
    include = to-branch2

    [from-branch2]
    include = internal
    include = to-branch

Cabang 1 juga membutuhkan `_57XX` di `[to-main]` miliknya. Tidak ada loop,
karena setiap context hanya mengirim panggilan ke cabang yang *lain*. Panggilan
ke 56XX dari cabang 1 tidak menemukan apa-apa di `from-branch` dan ditolak.

**Kesalahan umum.** Meng-include `to-branch` dan `to-branch2` sekaligus di
kedua context. Itu berhasil, sampai salah satu cabang juga mengirim nomor yang
tidak dikenal kembali ke kantor pusat. Nomor yang salah lalu berputar-putar.

## Selesai?

Dua kantor sudah terhubung. Trunk berikutnya menuju ke seluruh dunia:
[Bab 18](18-registering-to-a-provider.html).
