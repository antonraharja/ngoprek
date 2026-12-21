# 10b. Bekerja dengan nilai

Variabel menyimpan nomor yang ditekan, hasil, dan penghitung. Halaman ini
menunjukkan cara memotongnya, menghitung dengannya, membandingkannya, dan apa
yang terjadi saat salah satunya kosong. Kebanyakan kesalahan di dialplan adalah
kesalahan dengan nilai, jadi setiap bagian juga menunjukkan bentuk yang salah.

Contoh-contohnya ada di `exercises/10/practice/10b-variables.conf`.
Sebagian besar hanya mencetak ke console:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/10/practice/10b-variables.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Potong sebuah nomor

`${NAME:start:length}` dari Bab 10 punya bentuk-bentuk lain. 4101 mencetaknya
untuk nomor 084000000001:

| Ditulis | Arti | Hasil |
|---|---|---|
| `${NUMBER}` | semuanya | `084000000001` |
| `${NUMBER:1}` | lewati 1 | `84000000001` |
| `${NUMBER:0:4}` | 4 yang pertama | `0840` |
| `${NUMBER:4:4}` | lewati 4, ambil 4 | `0000` |
| `${NUMBER:-4}` | 4 yang terakhir | `0001` |
| `${NUMBER:0:-4}` | tanpa 4 yang terakhir | `08400000` |
| `${LEN(${NUMBER})}` | berapa karakter | `12` |

Baca angkanya sebagai *lewati* dan *ambil*. Tanda minus menghitung dari akhir.

Di Asterisk, nomor telepon adalah **teks**, bukan jumlah. Angka 0 di depannya
bagian dari nomor itu. Jangan pernah menghitung dengan nomor telepon:
`$[084 + 0]` adalah 84, dan 0-nya hilang.

## Satu nomor dalam dua bentuk

Nomor ponsel yang sama bisa ditulis sebagai 084000000001 atau, dengan kode
negara Indonesia, sebagai 6284000000001. 4104 menerima keduanya dan
mengubahnya menjadi bentuk yang pertama:

```ini
exten = _4104X.,1,Set(NUMBER=${EXTEN:4})
    same = n,ExecIf($["${NUMBER:0:2}" = "62"]?Set(NUMBER=0${NUMBER:2}))
    same = n,NoOp(The number to dial is ${NUMBER})
    same = n,Answer()
    same = n,SayDigits(${NUMBER})
    same = n,Hangup()
```

`ExecIf(condition?application)` menjalankan satu aplikasi kalau kondisinya
benar. Berbeda dengan `GotoIf`, `ExecIf` tidak melompat. Bab 13 memakainya lagi.

Tekan 4104 lalu 6284000000001:

    -- Executing [41046284000000001@office:1] Set("PJSIP/101-0000001a", "NUMBER=6284000000001") in new stack
    -- Executing [41046284000000001@office:2] ExecIf("PJSIP/101-0000001a", "1?Set(NUMBER=084000000001)") in new stack
    -- Executing [41046284000000001@office:3] NoOp("PJSIP/101-0000001a", "The number to dial is 084000000001") in new stack

Lihat langkah 2. Nilainya sudah diganti sebelum `ExecIf` berjalan. Console
menampilkan baris seperti yang dilihat Asterisk.

Cara ini berlaku untuk semua tugas semacam itu: potong bagian depannya,
bandingkan, lalu taruh sesuatu yang lain di depan sisanya.

## Menghitung

`$[ ... ]` menghitung. Tanpa itu, kamu hanya punya teks:

| Ditulis, dengan `A=7` | Hasil |
|---|---|
| `$[${A} + 3]` | `10` |
| `$[${A} * 3]` | `21` |
| `$[${A} / 2]` | `3.5` |
| `$[${A} % 2]` | `1`, sisa pembagian |
| `${A} + 3` | `7 + 3` |

Baris terakhir adalah kesalahan yang biasa terjadi. `Set(TRY=${TRY} + 1)` tidak
menghasilkan 2, melainkan teks `1 + 1`, dan perulangan dari
[09a](09a-labels-and-loops.html) tidak berakhir sesuai rencana.

`%` menjawab pertanyaan "setiap kali kedua?". `$[${COUNT} % 2]` adalah 1 untuk
angka ganjil dan 0 untuk angka genap.

## Membandingkan

Perbandingan menghasilkan `1` untuk benar dan `0` untuk salah:

| Ditulis | Arti |
|---|---|
| `$["${A}" = "${B}"]` | sama |
| `$["${A}" != "${B}"]` | tidak sama |
| `$[${A} > 5]` | lebih besar. Juga `<`, `>=`, `<=`. |
| `$[${A} > 5 & ${A} < 10]` | keduanya |
| `$[${A} = 1 \| ${A} = 7]` | minimal salah satu |

Tanda kutip menentukan *bagaimana* Asterisk membandingkan. 4102 menunjukkannya
dengan 7 dan 10:

    -- Executing [4102@office:6] NoOp("PJSIP/101-00000018", "7 > 10 as numbers: 0") in new stack
    -- Executing [4102@office:7] NoOp("PJSIP/101-00000018", "7 > 10 as texts: 1") in new stack

Dengan tanda kutip, keduanya adalah teks dan diurutkan seperti di kamus: 7 ada
setelah 10, karena 7 ada setelah 1. Jadi:

- **Teks** (`DIALSTATUS`, nomor telepon, nama): dengan tanda kutip, dan hanya
  `=` dan `!=`.
- **Jumlah** (penghitung, detik): tanpa tanda kutip untuk `>` dan `<`.

## Nilai kosong

Variabel yang tidak pernah diisi nilainya kosong. 4103 menunjukkan akibatnya:

    -- Executing [4103@office:1] NoOp("PJSIP/101-00000019", "The value is: []") in new stack
    -- Executing [4103@office:2] NoOp("PJSIP/101-00000019", "with quotes: 0") in new stack
    -- Executing [4103@office:3] NoOp("PJSIP/101-00000019", "is it empty: 1") in new stack
    -- Executing [4103@office:4] NoOp("PJSIP/101-00000019", "a default: nobody") in new stack
    WARNING[...]: ast_expr2.fl: ast_yyerror():  syntax error: syntax error, unexpected '=', expecting $end; Input:
     = BUSY
     ^
    -- Executing [4103@office:5] NoOp("PJSIP/101-00000019", "without quotes: ") in new stack

Di baris terakhir, `$[${NOTSET} = BUSY]` berubah menjadi `$[ = BUSY]`. Tidak ada
apa-apa di sisi kiri, jadi itu bukan pertanyaan yang sah. Panggilannya terus
berjalan, kondisinya dianggap salah, dan hanya peringatan itu yang
memberitahumu. Itulah sebabnya buku ini selalu menulis tanda kutip di sekitar
teks.

Dua bentuk yang berguna:

| Ditulis | Kegunaan |
|---|---|
| `$["${X}" = ""]` | Apakah kosong? |
| `${IF($["${X}" = ""]?nobody:${X})}` | Nilainya, atau `nobody` kalau kosong. |

`IF(condition?yes:no)` adalah sebuah fungsi. Fungsi ini mengembalikan salah satu
dari dua teks, dan bisa dipakai di tengah baris. Penghitung yang mungkin kosong
diberi 0 di depannya, `$[0${X} + 1]`: kosong menjadi 0, dan 7 menjadi 07, yang
tetap 7.

::: warn
Nama membedakan huruf besar dan kecil, dan salah ketik menghasilkan nilai kosong
tanpa pesan apa pun. Kalau sebuah kondisi tidak pernah benar, cetak dulu
variabelnya dengan `NoOp([${X}])`.
:::

## Nilai untuk seluruh dialplan

`PHONE` di Bab 10 milik satu panggilan. Nilai yang sama untuk semua panggilan
ditaruh di `[globals]` dalam `/etc/asterisk/extensions.conf`:

```ini
[globals]
RING_SECONDS=20
```

Setiap extension lalu bisa memakainya:

    same = n,Dial(PJSIP/${PHONE},${RING_SECONDS})

Supaya berdering 25 detik, kamu mengubah satu baris lalu reload. Cetak semua
variabel global dengan:

```bash
sudo asterisk -rx "dialplan show globals"
```

Pakai huruf besar dan nama yang menjelaskan arti angkanya. `RING_SECONDS`
menjelaskan dirinya sendiri, `T1` tidak.

::: try-this
Hubungi 4101, 4102, dan 4103 sambil menutupi console dengan tanganmu. Tulis
untuk setiap baris apa yang kamu perkirakan, lalu bandingkan. Setiap perbedaan
bisa dijelaskan oleh halaman ini.
:::

## PR

::: homework
### Soal 1 — Di atas kertas

`NUM=02100001000` dan `N=12`. Apa hasilnya?

1. `${NUM:0:3}`
2. `${NUM:-4:2}`
3. `$[${N} % 5]`
4. `$["${N}" > "9"]`
5. `${LEN(${NUM:3})}`

### Soal 2 — Dari 0 ke 62

Arah sebaliknya dari 4104: 3105 dan nomor yang diawali 0 menjadi nomor yang
diawali 62. Nomor lainnya tetap seperti semula.
`exercises/10/homework/10b-01-add-country-code.conf`.

### Tantangan — 12 jam

310615 mengucapkan 3, 310608 mengucapkan 8, 310612 dan 310600 mengucapkan 12.
`exercises/10/homework/10b-02-twelve-hours.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](10b-working-with-values-solutions.html).
