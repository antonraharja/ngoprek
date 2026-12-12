# 25. Ring group

Seorang pelanggan menelepon, dan siapa pun di kantor bisa membantu. Telepon
mana yang harus berdering? **Ring group** adalah satu nomor untuk beberapa
telepon. Kamu tidak membutuhkan hal baru untuk ini. `Dial` bisa melakukan
semuanya.

## Tiga cara berdering

`exercises/25/extensions.d/ringgroups.conf`:

```ini
[services]
; 2001: one phone after the other, 15 seconds each.
exten = 2001,1,NoOp(Ring group: one by one)
    same = n,Dial(PJSIP/101,15)
    same = n,Dial(PJSIP/102,15)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

; 2002: both phones at once, 20 seconds.
exten = 2002,1,NoOp(Ring group: all at once)
    same = n,Dial(PJSIP/101&PJSIP/102,20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

; 2003: the front desk first, then everyone.
exten = 2003,1,NoOp(Ring group: front desk, then everyone)
    same = n,Dial(PJSIP/101,10)
    same = n,Dial(PJSIP/101&PJSIP/102&PJSIP/103,20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

| Nomor | Urutan | Cocok untuk |
|---|---|---|
| 2001 | satu per satu | satu orang bertanggung jawab, yang lain membantu |
| 2002 | semua sekaligus | penelepon harus menunggu sesingkat mungkin |
| 2003 | satu dulu, lalu semua | meja depan menjawab sebagian besar panggilan, tidak ada penelepon yang terlupakan |

`&` di antara dua endpoint membunyikan keduanya. Yang pertama menjawab
mendapat panggilannya, dan yang lain berhenti berdering:

    -- Executing [2002@store:2] Dial("PJSIP/103-00000000", "PJSIP/101&PJSIP/102,20") in new stack
    -- Called PJSIP/101
    -- Called PJSIP/102
    -- PJSIP/101-00000001 answered PJSIP/103-00000000

Pasang file-nya dan coba ketiganya:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/25/extensions.d/ringgroups.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

::: try-this
Hubungi 2002 dan tolak panggilan di salah satu dari dua telepon. Apakah yang
lain tetap berdering? Lalu tolak di keduanya.
:::

## Yang dilihat telepon lain

Saat satu telepon menjawab, Asterisk memberi tahu yang lain bahwa panggilan
itu "answered elsewhere" (dijawab di tempat lain), supaya tidak dicatat
sebagai panggilan tak terjawab. Kalau *penelepon* yang menyerah, semua
telepon menampilkan panggilan tak terjawab. Dengan sepuluh penelepon per
hari, itu berarti sepuluh entri di setiap telepon. Opsi `c` mengirim
"answered elsewhere" dalam kasus ini juga:

    Dial(PJSIP/101&PJSIP/102,20,c)

Apakah telepon memperhatikannya bergantung pada teleponnya.

## Mengambil panggilan rekan

Telepon seorang rekan berdering dan tidak ada orang di sana. Dengan **call
pickup** kamu mengambil panggilan itu dari mejamu sendiri. Tambahkan ke
endpoint-endpoint yang membentuk satu grup:

    call_group=1
    pickup_group=1

`call_group` adalah grup tempat telepon itu berada, `pickup_group` adalah
grup yang panggilannya boleh diambil. Selama sebuah telepon di grup itu
berdering, tekan `*8` di telepon lain. Nomor ini diatur di `features.conf`.

`*8` berfungsi tanpa extension di dialplan, selama tidak ada pattern di
context telepon itu yang cocok dengannya.

## Ring group bukan queue

Di ring group, setiap penelepon langsung membunyikan telepon pada saat yang
sama. Kalau semua orang sibuk, penelepon berikutnya hilang. Tidak ada antrean,
tidak ada urutan, dan tidak ada musik. Kalau itu sering terjadi, kamu
membutuhkan queue. Itu bab berikutnya.

| | Ring group | Queue |
|---|---|---|
| Siapa yang dipanggil | tetap, di dialplan | orang bisa masuk dan keluar |
| Semua orang sibuk | panggilan berakhir | penelepon menunggu |
| Diatur di | satu baris | file tersendiri |
| Cocok untuk | sedikit panggilan | banyak panggilan |

## PR

::: homework
### Soal 1 — Pilih salah satu

Mana dari ketiga cara itu yang paling cocok, dan mengapa?

1. Bengkel dengan satu mekanik dan kantor penerima telepon di sebelahnya.
2. Nomor darurat di bangsal rumah sakit dengan empat telepon.
3. Toko yang pemiliknya ingin berbicara langsung dengan setiap pelanggan,
   kalau memungkinkan.

### Soal 2 — Tumpang tindih

3252 langsung membunyikan telepon 101. Telepon 102 ikut berdering setelah
delapan detik, sementara 101 tetap berdering.
`exercises/25/homework/01-overlap.conf`.

### Tantangan — Jangan yang ini

Panggilan dari 101 ke 2002 juga membunyikan 101, telepon yang sedang
menelepon. Ubah 2002 supaya telepon milik penelepon sendiri tidak ikut.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](25-ring-groups-solutions.html).
