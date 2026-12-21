# 21a. Laporan untuk kantor

Bab 21 berakhir dengan pertanyaan satu per satu. Kantor meminta hal lain: daftar
pelanggan yang tidak terjawab, biaya setiap telepon, jam ketika tidak ada yang
menjawab. Halaman ini menyusun laporan-laporan itu dari satu langkah bersama, dan
mengubahnya menjadi file yang bisa dibuka orang lain.

## Catatan untuk latihan

Database-mu sendiri hanya berisi beberapa panggilan percobaan.
`21a-sample-calls.sql.txt` berisi catatan buatan untuk November 2026, 316 panggilan di
kantor seperti milik kita. Semuanya masuk ke database terpisah, `cdrpractice`:

```bash
cd exercises/21/practice
sudo mariadb < 21a-sample-calls.sql.txt
sudo mariadb cdrpractice < 21a-calls-view.sql.txt
mariadb -u cdrreader -p cdrpractice
```

File kedua dijelaskan di bawah. Semua query di halaman ini juga ada di
`exercises/21/practice/21a-reports.sql.txt`.

## Lihat panggilan satu per satu dulu

Sebelum menghitung, lihat dulu beberapa baris. Satu panggilan ke ring group 2002, dan
seorang pelanggan yang tidak dijawab siapa pun:

    SELECT start, src, dst, dstchannel, lastapp, disposition, billsec FROM cdr WHERE ...

    | 2026-11-02 10:35:31 | 5503         | 2002 | PJSIP/101-00000097 | Dial     | ANSWERED  |  56 |
    | 2026-11-02 10:35:31 | 5503         | 2002 | PJSIP/102-00000099 | Dial     | NO ANSWER |   0 |
    | 2026-11-19 12:04:11 | 084000000012 | 5500 | PJSIP/101-0000058b | Dial     | NO ANSWER |   0 |
    | 2026-11-19 12:04:31 | 084000000012 | 5500 |                    | Playback | ANSWERED  |   2 |

Dua panggilan, empat baris. Panggilan pertama dijawab, walaupun satu barisnya berkata
`NO ANSWER`. Yang kedua tidak terjawab, walaupun satu barisnya berkata `ANSWERED`: itu
hanya pesan rekaman. Setiap laporan harus menangani hal ini. Jadi lakukan satu kali, di
satu tempat.

## Satu baris untuk setiap panggilan

**View** adalah query yang punya nama. Bentuknya seperti tabel, tapi tidak menyimpan
apa-apa. `21a-calls-view.sql.txt` membuat view `calls`:

```sql
CREATE OR REPLACE VIEW calls AS
SELECT linkedid,
       MIN(start)       AS start,
       MAX(end)         AS end,
       MIN(src)         AS src,
       MIN(dst)         AS dst,
       MIN(accountcode) AS phone,
       CASE
           WHEN MIN(channel)    LIKE 'PJSIP/provider%' THEN 'in'
           WHEN MAX(dstchannel) LIKE 'PJSIP/provider%' THEN 'out'
           ELSE 'internal'
       END AS direction,
       MAX(disposition = 'ANSWERED' AND dstchannel <> '')                  AS talked,
       MAX(IF(dstchannel <> '', duration - billsec, 0))                    AS ring_seconds,
       MAX(IF(disposition = 'ANSWERED' AND dstchannel <> '', billsec, 0))  AS talk_seconds
FROM cdr
GROUP BY linkedid;
```

- `GROUP BY linkedid` mengumpulkan semua baris dari satu panggilan. `MIN` dan `MAX`
  memilih satu nilai dari baris-baris itu.
- `CASE` mengambil baris pertama yang benar. Panggilan disebut *in* kalau dimulai di
  channel provider, dan *out* kalau dikirim ke sana.
- Sebuah perbandingan bernilai 1 kalau benar dan 0 kalau tidak. Jadi `talked` bernilai 1
  kalau **salah satu** baris dijawab oleh telepon.
- `duration - billsec` adalah waktu sebelum dijawab: lamanya berdering.

Kalau trunk-mu punya nama lain, ubah `provider` di file ini. Sekarang laporan pertama
menjadi pendek:

    SELECT direction, COUNT(*) AS calls, SUM(talked) AS talked,
           ROUND(100 * SUM(talked) / COUNT(*)) AS percent,
           SEC_TO_TIME(SUM(talk_seconds)) AS talk_time
    FROM calls GROUP BY direction;

    +-----------+-------+--------+---------+-----------+
    | direction | calls | talked | percent | talk_time |
    +-----------+-------+--------+---------+-----------+
    | in        |   128 |     98 |      77 | 04:41:23  |
    | internal  |   110 |     90 |      82 | 01:48:45  |
    | out       |    78 |     65 |      83 | 03:15:09  |
    +-----------+-------+--------+---------+-----------+

## Siapa yang harus kita telepon balik?

30 pelanggan tidak terjawab. Kebanyakan dari mereka sudah tidak menunggu: seseorang
menelepon balik, atau mereka mencoba lagi dan tersambung. Yang menarik adalah sisanya.

```sql
SELECT src AS customer, COUNT(*) AS missed, MAX(start) AS last_try
FROM calls AS missed
WHERE direction = 'in'
  AND NOT talked
  AND NOT EXISTS (SELECT 1
                  FROM calls AS later
                  WHERE later.talked
                    AND later.start > missed.start
                    AND (later.dst = CONCAT('9', missed.src)
                         OR (later.direction = 'in' AND later.src = missed.src)))
GROUP BY src
ORDER BY missed DESC, last_try DESC;
```

`NOT EXISTS` berarti: simpan panggilan ini hanya kalau query di dalamnya tidak menemukan
apa-apa. Query di dalam mencari percakapan yang terjadi *kemudian* dengan nomor yang
sama, ke arah mana pun. `CONCAT('9', ...)` menambahkan angka 9 yang kita tekan untuk
saluran luar.

    +--------------+--------+---------------------+
    | customer     | missed | last_try            |
    +--------------+--------+---------------------+
    | 084000000012 |      3 | 2026-11-20 12:09:03 |
    | 02100002004  |      1 | 2026-11-24 15:23:01 |
    +--------------+--------+---------------------+

Seseorang mencoba tiga kali dalam dua hari dan tidak pernah tersambung dengan siapa pun.
Daftar ini layak dibaca setiap sore.

## Kapan mereka tidak terjawab?

```sql
SELECT HOUR(start) AS hour,
       COUNT(*) AS calls,
       SUM(NOT talked) AS missed,
       REPEAT('#', SUM(NOT talked)) AS picture
FROM calls
WHERE direction = 'in'
GROUP BY hour
ORDER BY hour;
```

    | hour | calls | missed | picture        |
    |    8 |    12 |      4 | ####           |
    |    9 |    26 |      1 | #              |
    |   10 |    22 |      4 | ####           |
    |   11 |     6 |      0 |                |
    |   12 |    16 |     14 | ############## |
    |   13 |     9 |      2 | ##             |

Meja depan makan siang pukul dua belas, begitu juga pelanggan yang menelepon saat itu.
Kalau 5500 membunyikan telepon kedua dari pukul 12 sampai 13, sebagian panggilan ini
akan terjawab.

Laporan 3 di file itu menunjukkan berapa lama yang lain menunggu: 20 dari 98 panggilan
yang dijawab berdering lebih dari sepuluh detik.

## Berapa biaya setiap telepon?

Provider punya harga untuk setiap jenis nomor, dan kebanyakan menghitung setiap menit
yang sudah dimulai. `CEIL` membulatkan ke atas: panggilan 61 detik adalah dua menit.

```sql
SELECT phone,
       CASE
           WHEN dst LIKE '900%' THEN 'international'
           WHEN dst LIKE '908%' THEN 'mobile'
           WHEN dst LIKE '90%'  THEN 'long distance'
           ELSE 'local'
       END AS kind,
       COUNT(*) AS calls,
       SUM(CEIL(talk_seconds / 60)) AS minutes
FROM calls
WHERE direction = 'out' AND talked
GROUP BY phone, kind
ORDER BY phone, minutes DESC;
```

Urutan di `CASE` penting: `90%` juga cocok dengan `900...` dan `908...`, jadi letaknya
setelah keduanya. Bandingkan jumlah menitnya dengan tagihan provider sebulan sekali.
Selisih kecil itu wajar. Selisih besar berarti ada panggilan yang tidak melewati
dialplan-mu, atau hitungannya salah.

::: warn
Daftar panggilan setiap orang adalah alat pengawasan. Di banyak negara kamu tidak boleh
memakainya seperti itu tanpa memberi tahu orangnya, atau tanpa persetujuan mereka.
Tanyakan dulu sebelum mengirim laporan 5 kepada siapa pun.
:::

## Berikan kepada orang lain

`mariadb` hanya menggambar tabel di layar. Dengan `>`, ia menulis kolom-kolom yang
dipisahkan tab. Setiap program spreadsheet bisa membuka file seperti itu:

```bash
mariadb -u cdrreader -p cdrpractice -e "SELECT * FROM calls WHERE direction = 'in'" > incoming.tsv
```

Di jendela import, atur kolom `src` dan `dst` sebagai *text*. Kalau tidak, programnya
menganggap `084000000012` sebagai bilangan dan menghapus angka 0-nya.

Untuk catatan yang asli, buat view-nya di sana juga:

```bash
sudo mariadb asteriskcdr < 21a-calls-view.sql.txt
```

## Hapus catatan lama

`cdrreader` dan `asterisk` tidak bisa menghapus apa pun, jadi seorang administrator yang
harus melakukannya. Tentukan dulu berapa lama catatannya dibutuhkan. Lihat dulu sebelum
menghapus, misalnya dengan dua belas bulan:

```bash
sudo mariadb asteriskcdr -e "SELECT COUNT(*) FROM cdr WHERE start < NOW() - INTERVAL 12 MONTH"
sudo mariadb asteriskcdr -e "DELETE FROM cdr WHERE start < NOW() - INTERVAL 12 MONTH"
```

Kedua baris punya syarat yang sama. Ingat `Master.csv`: isinya data yang sama dan tidak
terpengaruh oleh perintah ini.

::: try-this
Jalankan `21a-reports.sql.txt` untuk catatanmu sendiri, dengan `asteriskcdr` sebagai
ganti `cdrpractice`. Hubungi 5502 tanpa dijawab. Angka mana yang berubah?
:::

## PR

::: homework
### Soal 1 — Apa yang terjadi?

Baca baris-baris ini dari sebuah database. Ada berapa panggilan, dan apa yang dialami
peneleponnya?

    | linkedid | src          | dst           | dstchannel        | lastapp  | disposition | duration | billsec |
    | ...1200  | 02100001000  | 9084000000003 | PJSIP/provider-a1 | Dial     | BUSY        |        0 |       0 |
    | ...1204  | 5503         | 2002          | PJSIP/101-a5      | Dial     | NO ANSWER   |        6 |       0 |
    | ...1204  | 5503         | 2002          | PJSIP/102-a6      | Dial     | ANSWERED    |       40 |      34 |
    | ...1209  | 084000000004 | 5500          | PJSIP/101-aa      | Dial     | NO ANSWER   |       11 |       0 |
    | ...1213  | 5501         | 5504          | PJSIP/104-ae      | Dial     | NO ANSWER   |       20 |       0 |
    | ...1213  | 5501         | 5504          |                   | Playback | ANSWERED    |        3 |       3 |

### Soal 2 — Hari Senin

Untuk setiap hari dalam seminggu, dimulai dari Senin: jumlah panggilan dari pelanggan,
dan bagian yang tidak terjawab. `exercises/21/homework/21a-02-queries.sql.txt`.

### Soal 3 — Siapa yang tidak pernah ada di meja?

Untuk panggilan internal yang tidak dijawab siapa pun: berapa banyak untuk setiap nomor
yang dihubungi?

### Tantangan — Salurannya cukup?

Berapa jumlah terbesar saluran luar yang dipakai pada saat yang sama? Bandingkan dengan
`MAX_OUTSIDE_CALLS` dari Bab 19.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](21a-more-reports-solutions.html).
