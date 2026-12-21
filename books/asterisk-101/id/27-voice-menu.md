# 27. Menu suara

"Tekan 1 untuk dukungan." Menu suara, disebut juga **IVR** (interactive voice
response), memungkinkan penelepon memilih ke mana mereka ingin pergi. Bagi
Asterisk, tombol yang ditekan hanyalah extension yang sangat pendek.

## Cara kerjanya

`Background` memutar suara seperti `Playback`, dengan satu perbedaan: pada
saat yang sama ia menunggu tombol ditekan. Saat penelepon menekan 1, Asterisk
mencari extension `1` di context saat ini dan melanjutkan di sana.

Jadi sebuah menu adalah context dengan extension 1, 2, 0, dan tiga extension
khusus:

| Extension | Kapan |
|---|---|
| `s` | Awal (*start*). |
| `i` | *invalid*: penelepon menekan sesuatu yang tidak ada. |
| `t` | *timeout*: penelepon tidak menekan apa-apa. |

`exercises/27/extensions.d/ivr.conf`:

```ini
[ivr-main]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n,Set(TRIES=0)
    same = n(menu),Set(TRIES=$[${TRIES} + 1])
    same = n,GotoIf($[${TRIES} > 3]?bye)
    same = n,Background(recordings/prompt-01)
    same = n,WaitExten(5)
    same = n(bye),Playback(vm-goodbye)
    same = n,Hangup()

exten = 1,1,Goto(services,2100,1)

; Ask for a room number and join that open room.
exten = 2,1,Read(ROOM,conf-getconfno,2,,2,10)
    same = n,GotoIf($[${LEN(${ROOM})} != 2]?s,menu)
    same = n,Goto(services,61${ROOM},1)

exten = 0,1,Goto(internal,5501,1)

; A caller who knows the extension can dial it straight away.
include = internal

; i: the caller pressed something else. t: the caller pressed nothing.
exten = i,1,Playback(invalid)
    same = n,Goto(s,menu)
exten = t,1,Goto(s,menu)
```

Langkah demi langkah:

1. `TRIES` menghitung berapa kali menu diputar. Setelah tiga kali, panggilan
   berakhir. Tanpa batas, panggilan dari sebuah mesin akan memakai saluran
   selamanya.
2. `Background` memutar prompt 01, dan `WaitExten(5)` memberi penelepon lima
   detik lagi setelah prompt selesai.
3. `1` menuju queue dukungan.
4. `2` menanyakan ruang dengan `Read`, yang menunggu dua angka dan
   menyimpannya di `ROOM`. Lalu panggilan masuk ke ruang 61XX.
5. `0` menuju meja depan.
6. `include = internal`: orang yang tahu extension seorang rekan bisa
   langsung menekannya.

Karena nomor 6, Asterisk menunggu sebentar setelah beberapa tombol. Kalau
penelepon menekan 5, itu bisa jadi awal dari 5501. Setelah 1 tidak ada
kemungkinan lain, jadi Asterisk langsung melanjutkan.

```flowchart
N a oval 0 1 Panggilan masuk
N b action 1 1 Putar menu
N c decision 2 1 Tombol?
N d action 3 0 1: queue dukungan
N e action 3 1 2: ruang konferensi
N f action 3 2 0: meja depan
E a b
E b c
E c d
E c e
E c f
```

Tombol yang salah, atau tidak ada tombol, memutar menu lagi, paling banyak
tiga kali.

::: warn
Hanya include context yang boleh dipakai orang asing ke dalam menu.
`internal` tidak masalah. `services` akan membuat setiap penelepon bisa login
ke queue dengan `*80`. Context untuk panggilan keluar tidak boleh pernah
muncul di sini: penelepon bisa menekan 9 dan menelepon atas biayamu.
:::

`Goto(services,2100,1)` aman. Baris itu melompat ke persis satu extension dan
tidak membuka akses ke yang lain. Tapi baris *konferensi* perlu dipikirkan:
siapa pun yang menelepon bisa masuk ke ruang terbuka. Kalau kamu tidak mau
itu, arahkan mereka ke 6000, yang meminta PIN.

## Pasang dan hubungkan

Kamu sudah merekam prompt 01 di Bab 22. Kalau belum, tekan 7501 sekarang.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/27/extensions.d/ivr.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Tekan 70 untuk mencobanya dari dalam. Kalau sudah berhasil, arahkan panggilan
dari luar ke sana. Ubah satu baris di
`/etc/asterisk/extensions.d/incoming.conf`:

    exten = 02100001000,1,NoOp(Outside call from ${CALLERID(num)} to ${EXTEN})
        same = n,Goto(ivr-main,s,1)

::: try-this
Tekan 70 lalu tekan 7. Setelah itu tekan 70 dan jangan tekan apa-apa lagi.
Ikuti di console bagaimana `TRIES` berubah, dan apa yang terjadi setelah kali
ketiga.
:::

## Menu yang disukai orang

- Paling banyak empat pilihan. Setelah pilihan keenam, tidak ada yang ingat
  pilihan pertama.
- Pilihan yang paling sering dipakai lebih dulu.
- 0 selalu tersambung ke orang.
- Paling banyak dua tingkat.
- Tanpa "mohon dengarkan baik-baik, karena pilihan kami telah berubah".
- Hubungi nomormu sendiri sebulan sekali dan dengarkan.

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| Tombol tidak berpengaruh, console tidak menampilkan `DTMF` | Telepon mengirim tombol sebagai suara. Atur ke *RFC 2833* atau *RFC 4733*. |
| Setiap tombol dianggap salah | Extension-nya ada di context yang berbeda dari `Background`. |
| Menu mulai di tengah kalimat | `Wait(1)` setelah `Answer()` tidak ada. |
| Panggilan langsung berakhir setelah prompt | `WaitExten` tidak ada. |

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [27a Dua tingkat, jam buka dan tombol yang salah](27a-menus-and-opening-hours.html)

## PR

::: homework
### Soal 1 — Gambar menumu sendiri

Gambar menu untuk rencana kantormu sebagai flowchart, dengan setiap tombol,
tombol yang salah dan tanpa tombol. Berapa detik yang dibutuhkan penelepon
untuk tersambung ke orang?

### Soal 2 — Dua tingkat

3272 membuka sebuah menu: 1 menyebutkan jam buka, 2 membuka menu kedua dengan
dua kantor, dan `*` untuk kembali.
`exercises/27/homework/01-two-menus.conf`.

### Tantangan — Tutup

Di luar jam kerja, penelepon harus mendengar "kami sedang tutup" dan setelah
itu hanya bisa meninggalkan pesan (Bab 28) atau menghubungi kontak darurat,
telepon 101. Di bagian mana dari menu kamu memeriksa waktunya, dan mengapa
tidak di 5500?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](27-voice-menu-solutions.html).
