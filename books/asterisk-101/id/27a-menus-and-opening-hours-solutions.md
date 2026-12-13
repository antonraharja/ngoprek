# 27a. Dua tingkat, jam buka dan tombol yang salah — Solusi PR

Coba dulu setiap soal sendiri. Ikuti panggilannya di console: bagian setelah `@` adalah
menu tempat penelepon berada.

## Soal 1 — Temukan kesalahannya

**Soal.** Empat kesalahan di sebuah menu.

**Cara berpikir.** Telusuri sebagai tiga penelepon: satu yang menekan 1, satu yang tidak
menekan apa-apa, dan satu dengan niat buruk.

**Solusi yang dikerjakan.**

1. `WaitExten` tidak ada setelah `Background`. Siapa pun yang tidak menekan tombol selama
   prompt diputar langsung terputus di akhirnya.
2. Tidak ada yang menghitung putarannya. `i` kembali ke `again` selamanya, dan setelah
   kamu menambahkan `WaitExten`, begitu juga `t`. Sebuah mesin bisa memakai saluranmu
   sepanjang hari.
3. `include = services`: orang asing bisa menekan `*80` dan login ke queue, atau `*74` dan
   menutup kantor.
4. Prompt-nya dimulai langsung setelah `Answer()`. Tanpa `Wait(1)`, kata pertamanya sering
   hilang.

`Hangup` tanpa tanda kurung bukan kesalahan. Asterisk menerimanya.

**Kesalahan umum.** Hanya menemukan nomor 1, karena itu terdengar. Nomor 3 tidak
mengganggu penelepon yang jujur.

## Soal 2 — Dua bahasa

**Soal.** Satu menu, dua bahasa.

**Cara berpikir.** Kedua menu hanya berbeda di nama suaranya. Taruh bagian yang berbeda di
sebuah variabel, dan tulis menunya satu kali.

**Solusi yang dikerjakan.**

```ini
[services]
exten = 3275,1,Answer()
    same = n,Wait(1)
    same = n,Set(HOME_MENU=menu-language)
    same = n,Goto(menu-language,s,1)

[menu-language]
exten = s,1,Set(L=1)
    same = n,Background(recordings/prompt-40)
    same = n,WaitExten(5)
exten = 1,1,Goto(menu-two,s,1)
exten = 2,1,Set(L=2)
    same = n,Goto(menu-two,s,1)
exten = i,1,Goto(1,1)
exten = t,1,Goto(1,1)

[menu-two]
exten = s,1,Set(TRIES=0)
    same = n(again),Set(TRIES=$[${TRIES} + 1])
    same = n,GotoIf($[${TRIES} > 3]?bye,1)
    same = n,Background(recordings/prompt-4${L})
    same = n,WaitExten(5)
exten = 1,1,Goto(services,2100,1)
exten = 0,1,Goto(internal,5501,1)
include = menu-common
```

`HOME_MENU` di sini adalah menu bahasa, jadi `*` dari `menu-common` kembali ke pilihan
bahasa tanpa baris baru.

**Kesalahan umum.** Menulis dua menu lengkap. Itu berfungsi, sampai kamu mengubah sebuah
tombol dan lupa di salah satunya.

## Tantangan — Pelanggan setia melewati menu

**Soal.** Beberapa nomor langsung menuju seseorang, tapi hanya kalau kantornya buka.

**Cara berpikir.** Di `[front-door]`, baris-baris setelah `open` hanya berjalan selama jam
buka. `go` dicapai oleh semua orang.

**Solusi yang dikerjakan.** Di antara `open` dan `go`:

        same = n(open),Set(HOME_MENU=menu-open)
        same = n,Set(DIRECT=${DB(direct/${CALLERID(num)})})
        same = n,GotoIf($["${DIRECT}" != ""]?internal,${DIRECT},1)
        same = n(go),Goto(${HOME_MENU},s,1)

Masukkan seorang pelanggan dengan `database put direct 084000000001 5502`.

**Kesalahan umum.** Memercayai nomornya. Caller ID bisa dipalsukan, jadi ini hanya
kemudahan, bukan bukti siapa yang menelepon. Tidak boleh ada yang menghabiskan uang yang
bergantung padanya.

## Selesai?

Peneleponmu menemukan jalannya, siang maupun malam. Di malam hari sebaiknya juga ada yang
mendengarkan: [Bab 28](28-voicemail.html).
