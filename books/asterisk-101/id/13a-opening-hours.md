# 13a. Jam buka dan hari libur

Bab 13 membuka kantor dari Senin sampai Jumat. Kantor sungguhan tutup di hari
libur, buka setengah hari di hari Sabtu, dan punya giliran malam. Halaman ini
membangun aturan seperti itu selangkah demi selangkah dan mengujinya tanpa
menunggu tanggal 17 Agustus.

Contohnya ada di `exercises/13/practice/13a-opening-hours.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/practice/13a-opening-hours.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Keempat kolom

    GotoIfTime(times,weekdays,days of the month,months?label)

Kondisinya hanya benar kalau **keempat** kolomnya cocok. Setiap kolom punya
bentuk-bentuk yang sama:

| Bentuk | Contoh | Arti |
|---|---|---|
| apa saja | `*` | selalu cocok |
| satu nilai | `sat` | Sabtu |
| rentang | `mon-fri` | Senin sampai Jumat |
| beberapa | `tue&sun` | Selasa dan Minggu |
| melewati akhir | `22:00-05:59` | dari malam sampai pagi berikutnya |

`&` juga berlaku untuk jam, `08:00-12:00&13:00-18:00`. Sebuah rentang boleh
melewati akhir hari, akhir minggu (`sat-mon`), atau akhir tahun (`nov-jan`).

Dua hal yang sering salah:

- Jam membutuhkan menit. `9-17` menghasilkan peringatan `'9' isn't a valid start
  time`, dan kondisinya tidak pernah benar. Tulis `09:00-17:00`.
- Menit terakhir termasuk di dalam rentang. Pada 17:00:30, `08:00-17:00` masih
  mengatakan *buka*. Kalau kantor tutup tepat jam 17:00, tulis `08:00-16:59`.

## Urutannya: yang khusus sebelum yang biasa

17 Agustus 2026 adalah hari Senin. `mon-fri` cocok, dan `17,aug` juga cocok.
Pertanyaan yang datang lebih dulu yang menentukan. Jadi tanyakan pengecualiannya
lebih dulu:

```flowchart
N a action 0 0 4131
N b decision 1 0 Hari libur?|Tetap atau di database
N f action 2 1 "Coba lagi nanti"
N d decision 3 0 Sen-Jum 8-17 atau|Sab 9-12?
N e action 4 0 Tutup
N g action 4 1 Buka
E a b
E b d label=tidak
E b f label=ya
E d e label=tidak
E d g label=ya
```

```ini
exten = 4131,1,NoOp(Is the office open?)
    same = n,GotoIfTime(*,*,1,jan?holiday)
    same = n,GotoIfTime(*,*,1,may?holiday)
    same = n,GotoIfTime(*,*,17,aug?holiday)
    same = n,GotoIfTime(*,*,25,dec?holiday)
    same = n,GotoIf($["${DB(holiday/${STRFTIME(${TESTTIME},,%Y-%m-%d)})}" != ""]?holiday)
    same = n,GotoIfTime(08:00-16:59,mon-fri,*,*?open)
    same = n,GotoIfTime(09:00-11:59,sat,*,*?open)
    same = n,Playback(ss-noservice)
    same = n,Hangup()
    same = n(holiday),Playback(please-try-call-later)
    same = n,Hangup()
    same = n(open),Playback(hello-world)
    same = n,Hangup()
```

Yang tersisa di akhir adalah "tutup". Kamu tidak perlu menjelaskan malam atau
hari Minggu. Semua yang tidak buka berarti tutup. Itu arah yang aman: kalau kamu
melupakan sebuah kemungkinan, penelepon mendengar sebuah pesan, dan tidak ada
telepon yang berdering di kantor kosong.

## Hari libur yang berpindah

1 Januari selalu 1 Januari. Idul Fitri dan Nyepi jatuh pada tanggal yang berbeda
setiap tahun, dan pemerintah menambahkan hari cuti bersama. Tidak ada yang mau
mengubah dialplan untuk itu. Taruh tanggal-tanggal ini di AstDB, dengan
tanggalnya sebagai key:

```bash
sudo asterisk -rx "database put holiday 2026-12-28 stocktaking"
sudo asterisk -rx "database show holiday"
```

Output:

    /holiday/2026-12-28                               : stocktaking

Baris di dialplan, dibaca dari dalam ke luar:

1. `STRFTIME(${TESTTIME},,%Y-%m-%d)` adalah tanggal hari ini sebagai teks,
   misalnya `2026-12-28`. `TESTTIME` dijelaskan di bawah. Biasanya kosong, dan
   fungsinya lalu memakai waktu saat ini.
2. `DB(holiday/2026-12-28)` membaca nilainya, di sini `stocktaking`.
3. `!= ""`: kalau ada nilai apa pun, hari ini libur. Teksnya sendiri hanya untuk
   manusia.

Setahun sekali, ambil daftar resminya dan masukkan tanggal-tanggalnya. Yang lama
tidak mengganggu. `database deltree holiday` menghapus semuanya.

## Uji hari yang lain

Kamu tidak bisa menunggu sampai Agustus. Jangan juga mengubah jam server: log dan
catatan panggilan akan berisi waktu yang salah. Fungsi `TESTTIME` membuat **satu
panggilan** mengira bahwa sekarang adalah saat yang lain:

```ini
exten = _4132XXXXXXXX,1,Set(DAY=2026/${EXTEN:4:2}/${EXTEN:6:2})
    same = n,Set(TESTTIME()=${DAY} ${EXTEN:8:2}:${EXTEN:10:2}:00)
    same = n,NoOp(Pretending that it is ${DAY} ${EXTEN:8:2}:${EXTEN:10:2})
    same = n,Goto(4131,1)
```

Setelah 4132, tekan bulan, tanggal, jam, dan menit. 17 Agustus jam 10:00 adalah
`413208171000`:

    -- Executing [413208171000@office:2] Set("PJSIP/101-00000065", "TESTTIME()=2026/08/17 10:00:00") in new stack
    -- Executing [413208171000@office:3] NoOp("PJSIP/101-00000065", "Pretending that it is 2026/08/17 10:00") in new stack
    -- Goto (office,4131,1)
    -- Executing [4131@office:2] GotoIfTime("PJSIP/101-00000065", "*,*,1,jan?holiday") in new stack
    -- Executing [4131@office:3] GotoIfTime("PJSIP/101-00000065", "*,*,1,may?holiday") in new stack
    -- Executing [4131@office:4] GotoIfTime("PJSIP/101-00000065", "*,*,17,aug?holiday") in new stack
    -- Goto (office,4131,11)

`GotoIfTime` tidak mencetak `0` atau `1`. Kalau tidak ada `Goto` setelahnya,
kondisinya salah.

::: warn
Tanggalnya harus memakai garis miring dan ditulis setelah `=`. Dengan
`2026-08-17`, atau dengan tanggal di dalam tanda kurung seperti yang dijelaskan
manual bawaan versi 22.5.2, tidak terjadi apa-apa dan tidak ada pesan. Panggilannya
lalu memakai waktu yang sebenarnya. Baca baris-baris berikutnya di console untuk
memastikan bahwa waktu percobaannya dipakai.
:::

Uji tepinya, bukan tengahnya:

| Tekan | Saat | Hasil |
|---|---|---|
| 413208171000 | Senin, hari libur tetap | libur |
| 413212281000 | Senin, ada di database | libur |
| 413212291659 | Selasa, menit terakhir | buka |
| 413212291700 | Selasa, satu menit kemudian | tutup |
| 413212261000 | Sabtu pagi | buka |
| 413212261300 | Sabtu siang | tutup |

## Pakai untuk nomor yang sebenarnya

4131 hanya memutar pesan. Untuk 5500 di `internal.conf`, ambil baris-baris yang
berisi kondisi dan pertahankan baris terakhirnya sendiri:

    same = n(open),Gosub(ring-phone,s,1(101,20))

::: note
Zona waktu adalah bagian dari jam. `timedatectl` menampilkannya. Server yang
berjalan dengan UTC membuka kantor di Jakarta tujuh jam terlambat.
:::

::: try-this
Masukkan tanggal hari ini ke database lalu hubungi 4131. Hapus dengan
`database del holiday` dan tanggalnya, lalu hubungi lagi.
:::

## PR

::: homework
### Soal 1 — Baca kondisinya

Kapan setiap kondisi benar?

1. `*,fri,13,*`
2. `18:00-07:59,mon-thu,*,*`
3. `*,*,1-7,*`
4. `10:00-15:00,sat&sun,*,jun-jul`

### Soal 2 — Sebuah toko

3135 memutar `hello-world` selama toko buka: Senin sampai Sabtu dari jam 10:00
sampai 21:00, Minggu dari jam 12:00 sampai 18:00, tidak pernah pada 1 Januari.
File awalnya punya sebuah extension untuk pengujian.
`exercises/13/homework/13a-01-shop.conf`.

### Tantangan — Senin pertama

Pada Senin pertama setiap bulan, kantor baru buka jam 10:00 karena ada rapat.
Kondisi apa yang menggambarkan "Senin pertama"? Di mana barisnya ditaruh?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13a-opening-hours-solutions.html).
