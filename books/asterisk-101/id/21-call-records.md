# 21. Catatan panggilan

Berapa panggilan yang tidak terjawab minggu lalu? Siapa yang menelepon ke
kota lain selama dua jam? Asterisk menulis sebuah **CDR** (call detail
record) untuk setiap panggilan. Di bab ini kamu mencari catatan itu,
menyimpannya di database, dan mengajukan pertanyaan.

## File yang sudah ada

Tanpa konfigurasi apa pun, Asterisk menulis satu baris per catatan ke
`/var/log/asterisk/cdr-csv/Master.csv`:

```bash
sudo tail -n 1 /var/log/asterisk/cdr-csv/Master.csv
```

Output:

    "","5501","5502","office","""Front Desk"" <5501>","PJSIP/101-0000000b","PJSIP/102-0000000c","Dial","PJSIP/102,20","2026-12-12 01:58:01",,"2026-12-12 01:58:01",0,0,"BUSY",...

Itu cukup untuk melihat sekilas. Waktu di file ini memakai UTC, bukan zona
waktumu. Untuk mengajukan pertanyaan, database lebih cocok.

## Isi sebuah catatan

| Field | Arti |
|---|---|
| `start`, `answer`, `end` | Kapan panggilan dimulai, dijawab, dan berakhir. |
| `src`, `dst` | Nomor penelepon dan nomor yang dihubungi. |
| `clid` | Nama dan nomor penelepon. |
| `channel`, `dstchannel` | Kedua leg. |
| `lastapp`, `lastdata` | Aplikasi terakhir, misalnya `Dial`. |
| `duration` | Jumlah detik dari awal sampai akhir. |
| `billsec` | Jumlah detik bicara, dari saat dijawab sampai akhir. |
| `disposition` | `ANSWERED`, `NO ANSWER`, `BUSY` atau `FAILED`. |
| `accountcode` | Teks pilihanmu sendiri yang melekat pada telepon. |
| `linkedid` | Sama untuk semua catatan yang termasuk satu panggilan. |

Dua hal mengejutkan kebanyakan orang:

- Satu panggilan bisa menghasilkan **beberapa catatan**. Kalau `Dial`
  membunyikan dua telepon, ada satu catatan untuk masing-masing.
- Panggilan yang dijawab oleh *voicemail*, tes echo, atau pesan rekaman
  tercatat `ANSWERED`. Catatan itu memberi tahu bahwa Asterisk menjawab, bukan
  bahwa ada orang yang menjawab. Kalau yang menjawab orang, `dstchannel` juga
  terisi.

## Menginstal database

```bash
sudo apt install mariadb-server odbc-mariadb
```

MariaDB adalah database-nya. **ODBC** adalah koneksi standar yang dipakai
Asterisk untuk menghubunginya.

`exercises/21/cdr.sql.txt` membuat database, satu tabel, dan dua pengguna:

```sql
-- Asterisk can only add records.
CREATE USER 'asterisk'@'localhost' IDENTIFIED BY 'CHANGE-ME-writer';
GRANT SELECT, INSERT ON asteriskcdr.cdr TO 'asterisk'@'localhost';

-- People and reports can only read them.
CREATE USER 'cdrreader'@'localhost' IDENTIFIED BY 'CHANGE-ME-reader';
GRANT SELECT ON asteriskcdr.cdr TO 'cdrreader'@'localhost';
```

`asterisk` boleh menambah catatan, tapi tidak boleh menghapus atau
mengubahnya. `cdrreader` hanya boleh membaca. Kalau ada kesalahan di sebuah
laporan, tidak ada yang bisa rusak. Isi kedua password, lalu jalankan
file-nya:

```bash
nano exercises/21/cdr.sql.txt
```

```bash
sudo mariadb < exercises/21/cdr.sql.txt
```

## Menghubungkan Asterisk

Tiga file kecil:

1. `exercises/21/odbc.ini` memberi tahu ODBC di mana database berada.

```ini
[asteriskcdr]
Description = Asterisk call records
Driver      = MariaDB Unicode
Server      = localhost
Socket      = /run/mysqld/mysqld.sock
Database    = asteriskcdr
```

2. `exercises/21/res_odbc.conf` memberi Asterisk nama database, pengguna
   dan password.

```ini
[asteriskcdr]
enabled => yes
dsn => asteriskcdr
username => asterisk
password => CHANGE-ME-writer
pre-connect => yes
```

3. `exercises/21/cdr_adaptive_odbc.conf` menentukan tabel mana yang diisi.

```ini
[asteriskcdr]
connection=asteriskcdr
table=cdr
```

*Adaptive* berarti Asterisk melihat kolom-kolom di tabel dan mengisi kolom
yang namanya ia kenal.

```bash
nano exercises/21/res_odbc.conf
```

```bash
sudo install -m 644 exercises/21/odbc.ini /etc/odbc.ini
sudo install -o asterisk -g asterisk -m 640 exercises/21/res_odbc.conf exercises/21/cdr_adaptive_odbc.conf /etc/asterisk/
sudo asterisk -rx "core restart now"
sudo asterisk -rx "odbc show"
```

Output:

    ...
        Number of active connections: 1 (out of 1)

Koneksi `0` dan adanya `Last fail connection attempt` berarti tidak
berhasil. Penyebabnya ada di `messages.log`. Biasanya password-nya.

## Siapa yang menelepon?

Untuk panggilan keluar, Bab 19 mengganti caller ID dengan nomor kantor. Jadi
`src` sama untuk semuanya. Beri setiap telepon sebuah **account code**, yang
tidak diubah oleh dialplan mana pun. Tambahkan satu baris ke setiap endpoint
di `/etc/asterisk/pjsip.d/phones.conf`:

    [101](phone)
    context=office
    accountcode=5501
    ...

dengan 5502 untuk 102 dan seterusnya, lalu jalankan `pjsip reload`.

## Mengajukan pertanyaan

Buat beberapa panggilan, lalu buka database. `-p` membuat perintah ini
meminta password `cdrreader`:

```bash
mariadb -u cdrreader -p asteriskcdr
```

Output:

    SELECT start, src, dst, disposition, duration, billsec FROM cdr;

    +---------------------+-------------+--------------+-------------+----------+---------+
    | start               | src         | dst          | disposition | duration | billsec |
    +---------------------+-------------+--------------+-------------+----------+---------+
    | 2026-12-12 09:00:33 | 5503        | 5501         | ANSWERED    |       11 |       9 |
    | 2026-12-12 09:00:41 | 5501        | 88           | ANSWERED    |        9 |       9 |
    | 2026-12-12 09:00:59 | 02100001000 | 902100009999 | BUSY        |        0 |       0 |
    | 2026-12-12 09:00:50 | 02100001000 | 92000000     | ANSWERED    |       11 |       9 |
    | 2026-12-12 09:01:07 | 5504        | 88           | ANSWERED    |        8 |       8 |
    | 2026-12-12 09:01:15 | 5503        | 2002         | ANSWERED    |       11 |       9 |
    | 2026-12-12 09:01:15 | 5503        | 2002         | NO ANSWER   |        2 |       0 |
    +---------------------+-------------+--------------+-------------+----------+---------+

Ini **SQL**, bahasa untuk database. Baca seperti kalimat: pilih kolom-kolom
ini dari tabel ini. Dua baris terakhir adalah satu panggilan ke nomor yang
membunyikan dua telepon (Bab 25). Satu telepon menjawab, yang lain tidak.

| Bagian | Arti | Contoh |
|---|---|---|
| `WHERE` | hanya baris-baris ini | `WHERE disposition = 'NO ANSWER'` |
| `ORDER BY` | urutkan | `ORDER BY start DESC` (terbaru dulu) |
| `LIMIT` | paling banyak sekian | `LIMIT 10` |
| `COUNT`, `SUM`, `AVG` | hitung dari banyak baris | `SUM(billsec)` |
| `GROUP BY` | satu kali untuk setiap nilai | `GROUP BY src` |

Berapa lama setiap telepon berbicara ke luar?

    SELECT accountcode, SUM(billsec) AS seconds
    FROM cdr
    WHERE dstchannel LIKE 'PJSIP/provider%'
    GROUP BY accountcode;

Untuk menghitung *panggilan*, bukan baris, hitung nilai `linkedid` yang
berbeda:

    SELECT COUNT(*) AS rows_found, COUNT(DISTINCT linkedid) AS calls FROM cdr;

::: try-this
Hubungi 5502, biarkan berdering sampai jelas tidak ada yang menjawab, lalu
lihat catatannya. Ada dua: satu untuk deringnya, satu untuk pesannya. Setelah
itu hubungi 88 dan tutup telepon setelah tiga
detik. Bandingkan `duration` dan `billsec` keduanya.
:::

::: warn
Catatan panggilan adalah data pribadi. Isinya menunjukkan siapa berbicara
dengan siapa dan kapan. Tentukan siapa yang boleh membacanya dan kapan
catatan itu dihapus, dan beri tahu rekan-rekanmu bahwa catatan ini ada.
Banyak negara punya undang-undang tentang hal ini.
:::

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [21a Laporan untuk kantor](21a-more-reports.html)

## PR

Tulis query-nya ke `exercises/21/homework/reports.sql.txt` lalu jalankan
file-nya:

```bash
mariadb -t -u cdrreader -p asteriskcdr < exercises/21/homework/reports.sql.txt
```

::: homework
### Soal 1 — Hari ini

Semua panggilan hari ini, terbaru dulu, dengan waktu, penelepon, nomor,
hasil dan jumlah detik bicara.

### Soal 2 — Siapa yang paling sering menelepon?

Jumlah panggilan yang dibuat setiap telepon, yang paling sering lebih dulu.
Pakai `accountcode`.

### Soal 3 — Berapa yang dijawab?

Untuk setiap hari, jumlah panggilan dan bagian yang dijawab, dalam persen.

### Tantangan — Jam tersibuk

Jumlah panggilan untuk setiap jam dalam sehari, 0 sampai 23.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](21-call-records-solutions.html).
