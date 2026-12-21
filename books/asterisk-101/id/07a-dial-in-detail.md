# 07a. Dial secara rinci

Hampir setiap panggilan di buku ini melewati satu application: `Dial`. Bab 7 memakainya dengan sebuah
telepon dan jumlah detik. Halaman ini melihat apa yang terjadi di sekitarnya: beberapa telepon
berurutan, batas lama panggilan, pesan untuk orang yang mengangkat, dan seperti apa kesalahan yang
sering terjadi.

Contohnya ada di `exercises/07/practice/07a-dial.conf`. Salin file-nya, dan tambahkan satu baris di akhir
`/etc/asterisk/extensions.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/07/practice/07a-dial.conf /etc/asterisk/
```

```ini
#include "07a-dial.conf"
```

`#include` membaca file lain di tempat ini. Lalu muat ulang:

```bash
sudo asterisk -rx "dialplan reload"
```

Kamu membutuhkan tiga akun: 101 menelepon, 102 dan 103 berdering. Satu perangkat cukup untuk 102 dan 103
kalau kamu mengganti akunnya.

## Tiga bagian

    Dial(PJSIP/102,20,g)

| Bagian | Di sini | Kalau tidak ada |
|---|---|---|
| siapa | `PJSIP/102`: driver, garis miring, endpoint | panggilannya berakhir |
| berapa detik berdering | `20` | berdering sampai seseorang menyerah |
| opsi, masing-masing satu huruf | `g` | tanpa opsi |

Bagian-bagiannya dipisahkan koma. Untuk melewatkan waktunya dan tetap memberi opsi, pertahankan kedua
koma: `Dial(PJSIP/102,,g)`.

Waktu ini hanya menghitung deringnya. Berapa lama keduanya berbicara adalah pengaturan lain, lihat di
bawah.

## Kapan baris berikutnya berjalan?

Ini pertanyaan yang paling penting tentang `Dial`:

| Yang terjadi | Yang menyusul |
|---|---|
| Tidak ada yang menjawab tepat waktu, sibuk, ditolak, telepon mati | **baris berikutnya** |
| Mereka berbicara, lalu salah satu menutup telepon | panggilannya selesai |
| Penelepon menyerah saat masih berdering | panggilannya selesai |

Jadi baris-baris setelah `Dial` adalah untuk panggilan yang tidak berhasil. 4071 memakainya untuk mencoba
telepon satu demi satu:

```ini
exten = 4071,1,Dial(PJSIP/102,10)
    same = n,Dial(PJSIP/103,10)
    same = n,Dial(PJSIP/102&PJSIP/103,20)
    same = n,Hangup()
```

Tidak perlu memeriksa apa pun. Kalau baris 2 berjalan, 102 tidak menjawab. `&` di baris 3 membunyikan
keduanya bersamaan, dan yang pertama menjawab mendapat panggilannya:

    -- Executing [4071@office:1] Dial("PJSIP/101-00000001", "PJSIP/102,10") in new stack
    -- PJSIP/102-00000002 is ringing
    -- Nobody picked up in 10000 ms
    -- Executing [4071@office:2] Dial("PJSIP/101-00000001", "PJSIP/103,10") in new stack
    -- PJSIP/103-00000003 is ringing
    -- Nobody picked up in 10000 ms
    -- Executing [4071@office:3] Dial("PJSIP/101-00000001", "PJSIP/102&PJSIP/103,20") in new stack

Kalau 102 menolak, toko langsung berdering:

    -- Called PJSIP/102
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4071@office:2] Dial("PJSIP/101-00000015", "PJSIP/103,10") in new stack

Ketiga angka setelah titik dua menghitung telepon yang sibuk, yang tidak punya saluran (*congestion*), dan
yang tidak tersedia. Angka sebelumnya adalah jumlahnya.

Di sini penelepon menunggu sampai 40 detik. Itu lama. Kebanyakan orang menutup telepon setelah 20 sampai 30
detik.

## Pesan untuk orang yang mengangkat

Opsi `A` memutar sebuah file suara untuk orang yang mengangkat, sebelum keduanya bisa saling mendengar:

```ini
exten = 4072,1,Dial(PJSIP/102,20,A(hello-world))
    same = n,Hangup()
```

    -- PJSIP/102-00000007 answered PJSIP/101-00000006
    -- <PJSIP/102-00000007> Playing 'hello-world.gsm' (language 'en')
    -- Channel PJSIP/102-00000007 joined 'simple_bridge' basic-bridge <3f60612c-...>

Channel sebelum `Playing` memberi tahu siapa yang mendengarnya: 102, bukan penelepon. Ini berguna kalau satu
telepon menjawab untuk dua perusahaan: "Panggilan untuk toko" membuat orangnya bisa memilih salam yang
benar. Bab 22 menunjukkan cara merekamnya.

## Batas lama panggilan

Opsi `L` mengakhiri panggilan setelah waktu tertentu. Semua nilainya dalam **milidetik**: batasnya, kapan
peringatannya mulai, dan setiap berapa lama diulang.

```ini
exten = 4073,1,Set(LIMIT_WARNING_FILE=beep)
    same = n,Dial(PJSIP/102,20,L(30000:10000:5000))
    same = n,Hangup()
```

Dengan waktu di depan setiap baris (`asterisk -rvvvT`), console menunjukkan:

    [19:21:50]     -- Channel PJSIP/101-0000002e joined 'simple_bridge' basic-bridge <aae85dca-...>
    [19:22:10]     -- <PJSIP/101-0000002e> Playing 'beep.gsm' (language 'en')
    [19:22:15]     -- <PJSIP/101-0000002e> Playing 'beep.gsm' (language 'en')
    [19:22:20]     -- Channel PJSIP/102-0000002f left 'native_rtp' basic-bridge <aae85dca-...>

20 detik tenang, bunyi beep di detik 20 dan 25, dan selesai di detik 30. Hanya penelepon yang mendengar
beep-nya. `L(3600000)` mengakhiri panggilan setelah satu jam, tanpa peringatan. Itu pengaman yang berguna
untuk panggilan yang berbayar: telepon yang tidak ditutup dengan benar tidak berbicara sepanjang akhir pekan.

## Lanjut setelah panggilan

Biasanya dialplan berakhir bersama panggilannya. Dengan opsi `g`, ia berlanjut kalau orang yang **dihubungi**
menutup telepon lebih dulu:

```ini
exten = 4074,1,Dial(PJSIP/102,20,g)
    same = n,NoOp(${DIALSTATUS}: rang and talked ${DIALEDTIME} s, talked ${ANSWEREDTIME} s)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
```

    -- Executing [4074@office:2] NoOp("PJSIP/101-0000000a", "ANSWER: rang and talked 5 s, talked 4 s") in new stack
    -- Executing [4074@office:3] Playback("PJSIP/101-0000000a", "vm-goodbye") in new stack

`Dial` meninggalkan hasilnya di variabel. Bab 9 memakai yang pertama, `DIALSTATUS`. Kalau penelepon menutup
telepon lebih dulu, tidak ada lagi yang berjalan: tidak ada yang tersisa untuk mendengarnya.

::: warn
Dengan `g`, baris-baris setelah `Dial` tidak lagi berarti "tidak berhasil". Di 4071, `g` di baris 1 akan
membunyikan telepon toko setelah setiap panggilan yang selesai dengan Office Two. Pakai `g` hanya di tempat
kamu memang menginginkannya.
:::

## Jangan menjawab dulu

1000 dimulai dengan `Answer()`, karena server-nya sendiri yang berbicara. Baris dengan `Dial` tidak boleh
begitu. Kami menaruh `Answer()` di depannya dan melihat telepon penelepon selama 102 masih berdering:

| | Telepon penelepon |
|---|---|
| `Dial` saja | `Ringing` |
| `Answer()`, lalu `Dial` | tersambung, waktunya berjalan |

Pada panggilan dari luar, waktu itu membuat penelepon membayar walaupun belum ada yang menjawab.

## Seperti apa kesalahannya

4075 sampai 4079 masing-masing berisi sesuatu yang salah:

| Ditulis | Di console | Hasil |
|---|---|---|
| `Dial(102,20)` | `Dial argument takes format (technology/resource)` | Panggilannya langsung berakhir. |
| `Dial(SIP/102,20)` | `No channel type registered for 'SIP'` | baris berikutnya |
| `Dial(PJSIP/105,20)` | `endpoint '105' was not found` | baris berikutnya |
| `Dial(PJSIP/102,A(hello-world))` | `Invalid answer timeout specified` | Berdering tanpa batas, dan pesannya tidak diputar. |
| `Dial(PJSIP/102, 20, g)` | `Unrecognized option: ' '` | Berfungsi. Tetap hilangkan spasinya. |

Yang kedua paling sering terjadi. Contoh di internet sering memakai `SIP/`, nama sebuah driver lama yang
tidak ada lagi di versi ini.

::: note
`core show application Dial` di console menampilkan semua opsi. Jumlahnya lebih dari empat puluh. Buku ini
memakai beberapa lagi: `m` untuk musik sebagai ganti nada dering (Bab 23) dan `c` untuk grup (Bab 25).
:::

::: try-this
Hubungi 4071 dan tolak di 102. Hubungi lagi dan biarkan berdering. Hitung detiknya sampai 103 berdering di
kedua percobaan.
:::

## PR

::: homework
### Soal 1 — Apa yang salah di sini?

Setiap baris punya masalah. Apa yang terjadi saat ada panggilan?

    Dial(PJSIP/102,30,L(60))
    Dial(PJSIP/102,g)
    Dial(PJSIP/102&103,20)

### Soal 2 — Yang satu dulu, lalu yang lain

3075 membunyikan Office Two selama 10 detik, lalu toko selama 15 detik. Kalau toko yang menjawab, ia
mendengar beep dulu, dan panggilannya paling lama dua menit. Kalau tidak ada yang menjawab, penelepon
mendengar `vm-nobodyavail`. `exercises/07/homework/07a-02-who-answers.conf`.

### Tantangan — Berapa lama?

3076 membunyikan Office Two. Setelah panggilannya, penelepon mendengar berapa detik keduanya berbicara.
Dalam keadaan apa penelepon tidak mendengar apa-apa?
`exercises/07/homework/07a-03-how-long.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07a-dial-in-detail-solutions.html).
