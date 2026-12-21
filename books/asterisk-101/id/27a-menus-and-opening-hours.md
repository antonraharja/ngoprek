# 27a. Dua tingkat, jam buka dan tombol yang salah

Bab 27 punya satu menu. Halaman ini membangun ukuran berikutnya: menu untuk siang hari,
satu untuk malam hari, dan tingkat kedua yang dipakai keduanya. Bagian yang sulit bukan
tombolnya. Yang sulit adalah menjaga supaya baris yang sama tidak disalin ke setiap menu.

File-nya `exercises/27/practice/27a-menus.conf`. Baris-baris pertamanya berisi teks untuk
lima prompt. Rekam dengan 7530 sampai 7534 (Bab 22), lalu:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/27/practice/27a-menus.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Petanya

```flowchart
N a oval 0 1 Panggilan masuk
N b decision 1 1 Buka?
N c action 2 0 menu-open
N d action 2 2 menu-closed
N e action 3 0 1: queue|0: meja depan
N f action 3 1 menu-info
N g action 3 2 1: darurat
N h action 4 1 1: jam buka|2: alamat
E a b
E b c label=ya
E b d label=tidak
E c e
E c f label=2
E d f label=2
E d g
E f h
```

Gambar peta seperti ini sebelum kamu menulis baris pertama. Setiap menu menjadi sebuah
context. Di setiap menu, `*` kembali ke menu pertama dan `#` mengulang prompt-nya.

## Satu pintu

Semua penelepon masuk lewat `[front-door]`. Hanya context ini yang tahu jam bukanya:

```ini
[front-door]
exten = s,1,Answer()
    same = n,Wait(1)
    same = n,Set(HOME_MENU=menu-closed)
    same = n,GotoIf(${DB_EXISTS(office/closed)}?go)
    same = n,GotoIfTime(08:00-16:59,mon-fri,*,*?open:go)
    same = n(open),Set(HOME_MENU=menu-open)
    same = n(go),Goto(${HOME_MENU},s,1)
```

Variabel `HOME_MENU` tetap ada selama panggilan. "Kembali ke awal" lalu menjadi baris yang
sama di setiap menu, siang maupun malam. Nilainya dimulai dengan *closed*, jadi kesalahan
di syaratnya menuju ke menu tutup, bukan ke kantor yang kosong. `office/closed` adalah
saklar malam `*74` dari [13c](13c-astdb.html).

## Yang dipakai semua menu

Tombol yang salah, tidak ada tombol, `*` dan `#` artinya sama di mana-mana. Semuanya ada
di satu context:

```ini
[menu-common]
exten = *,1,Goto(${HOME_MENU},s,1)
exten = #,1,Goto(s,again)
exten = i,1,Playback(invalid)
    same = n,Goto(s,again)
exten = t,1,Goto(s,again)
exten = bye,1,Log(NOTICE,${CALLERID(num)} chose nothing in ${CONTEXT})
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

dan setiap menu meng-include-nya:

```ini
[menu-info]
exten = s,1,Set(TRIES=0)
    same = n(again),Set(TRIES=$[${TRIES} + 1])
    same = n,GotoIf($[${TRIES} > 3]?bye,1)
    same = n,Background(recordings/prompt-31)
    same = n,WaitExten(5)
exten = 1,1,Gosub(count-key,s,1(${CONTEXT},${EXTEN}))
    same = n,Playback(recordings/prompt-32)
    same = n,Goto(s,1)
exten = 2,1,Gosub(count-key,s,1(${CONTEXT},${EXTEN}))
    same = n,Playback(recordings/prompt-33)
    same = n,Goto(s,1)
include = menu-common
```

Kenapa `Goto(s,again)` menemukan menu yang benar? Ia tidak menyebut context, jadi ia tetap
di context yang sekarang. Dengan `include`, context yang sekarang adalah tempat
*panggilannya berada*, bukan tempat barisnya ditulis. Console menunjukkannya:

    -- Executing [i@menu-open:1] Playback("PJSIP/103-000000e4", "invalid") in new stack
    -- Executing [i@menu-open:2] Goto("PJSIP/103-000000e4", "s,again") in new stack
    -- Executing [s@menu-open:3] GotoIf("PJSIP/103-000000e4", "0?bye,1") in new stack

`i@menu-open`, walaupun barisnya ada di `[menu-common]`. Subrutin dengan `Gosub` berbeda:
ia memang mengganti context.

`Goto(s,again)` setelah tombol yang salah mempertahankan hitungan `TRIES`. `Goto(s,1)`
setelah tombol yang benar mulai lagi dari nol. Orang yang mendengarkan alamat dua kali
tidak melakukan kesalahan apa pun.

## Uji setiap jalur

Kamu tidak perlu kembali di malam hari. 4272 menerima sebuah waktu di tahun 2026, seperti
di [13a](13a-opening-hours.html): bulan, tanggal, jam, menit. 4271 memakai waktu yang
sebenarnya.

| Tekan | Tombol | Berakhir di mana? |
|---|---|---|
| 427212141000 (Senin, 10:00) | 1 | queue 2100 |
| 427212141000 | 2, 1, `*`, 0 | jam buka, kembali, meja depan |
| 427212141000 | tidak ada | setelah 27 detik: "goodbye" |
| 427212141000 | 7, `#`, 0 | "invalid", menunya dua kali, meja depan |
| 427212142000 (20:00) | 2, `*`, 1 | menu alamat, kembali ke menu *tutup*, darurat |
| 427212141000 setelah `*74` | tidak ada | menu tutup, pukul sepuluh pagi |

Tidak menekan apa-apa adalah pengujian yang paling penting. Mesin yang salah
menghubungimu tidak menekan tombol. Dengan prompt empat detik, setiap putaran memakan
sembilan detik. Lalu:

    NOTICE[5153][C-00000063] Ext. bye: 5503 chose nothing in menu-open

Banyak baris seperti ini dari pelanggan sungguhan berarti mereka tidak memahami
prompt-nya, atau tombolnya tidak sampai.

## Tombol mana yang dipakai orang?

`count-key` menambah satu ke sebuah penghitung di AstDB:

```ini
[count-key]
exten = s,1,Set(KEY=menu/${ARG1}/${ARG2})
    same = n,Set(DB(${KEY})=$[${IF(${DB_EXISTS(${KEY})}?${DB(${KEY})}:0)} + 1])
    same = n,Return()
```

Setelah pengujian:

```bash
sudo asterisk -rx "database show menu"
```

Output:

    /menu/menu-closed/1                               : 2
    /menu/menu-closed/2                               : 1
    /menu/menu-info/1                                 : 1
    /menu/menu-open/0                                 : 2
    /menu/menu-open/1                                 : 1
    /menu/menu-open/2                                 : 1

Lihat lagi setelah sebulan. Tombol dengan angka terbesar sebaiknya disebut di awal
prompt. Tombol yang tidak ditekan siapa pun boleh dihapus. Kalau kebanyakan penelepon
menekan 0, mereka tidak menemukan yang mereka cari di menu.

## Tombol yang menunggu

Bab 27 menambahkan `include = internal` ke menu, supaya penelepon bisa langsung menekan
5502. Itu ada harganya. Kami menekan 5 dan tidak ada yang lain:

| Menu | Tombol 5 | Tombol 1 |
|---|---|---|
| tanpa `internal` | langsung "invalid" | langsung |
| dengan `internal` | "invalid" setelah sekitar 5 detik | langsung |

5 bisa jadi awal dari 5502, jadi Asterisk menunggu angka berikutnya. Penelepon tidak
mendengar apa-apa selama itu. Kalau menu-mu punya pilihan 5, pilihan itu akan selalu
terasa lambat. Jangan pakai angka pertama extension-mu untuk hal lain, atau perpendek
waktu tunggunya di awal menu:

    same = n,Set(TIMEOUT(digit)=2)

Dua detik di antara dua angka cukup untuk kebanyakan orang, tapi tidak untuk semua.

::: warn
`menu-common` di-include di setiap menu, jadi setiap orang asing bisa mencapai isinya.
Jangan pernah meng-include context di sana hanya supaya praktis. `*` dan `#` di sini
adalah tombol menu. `*74`, saklar malamnya, tetap di luar jangkauan.
:::

::: try-this
Buat menunya tutup pukul 16:00 pada hari Jumat. Di berapa tempat kamu mengubah sesuatu?
Uji Jumat 15:59 dan 16:00 dengan 4272.
:::

## PR

::: homework
### Soal 1 — Temukan kesalahannya

Menu ini punya empat kesalahan. Apa yang dirasakan penelepon?

    [menu-shop]
    exten = s,1,Answer()
        same = n(again),Background(recordings/prompt-50)
    exten = 1,1,Goto(services,2100,1)
    exten = 2,1,Playback(recordings/prompt-51)
        same = n,Hangup
    exten = i,1,Goto(s,again)
    exten = t,1,Goto(s,again)
    include = services

### Soal 2 — Dua bahasa

3275 menanyakan bahasanya dulu: 1 untuk Inggris, 2 untuk Indonesia. Setelah itu datang
**satu** menu yang memutar prompt dalam bahasa itu.
`exercises/27/homework/27a-02-languages.conf`.

### Tantangan — Pelanggan setia melewati menu

Pelanggan yang nomornya ada di AstDB, di family `direct`, harus langsung tersambung ke
satu extension, tanpa menu. Di malam hari mereka mendapat menu tutup seperti yang lain.
Baris yang mana, dan di mana?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](27a-menus-and-opening-hours-solutions.html).
