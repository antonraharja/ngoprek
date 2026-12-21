# 13c. Ingatan untuk dialplan

Di Bab 13, AstDB mengingat siapa yang meneruskan panggilannya. Halaman ini
memakainya untuk dua hal lagi yang diminta setiap kantor, yaitu sakelar malam dan
nomor singkat, lalu menunjukkan cara melihat isi database, memperbaikinya, dan
mem-backup-nya.

Contoh-contohnya ada di `exercises/13/practice/13c-astdb.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/13/practice/13c-astdb.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Di mana menyimpan sebuah nilai

| | Bertahan sampai | Sama untuk semua panggilan | Diubah oleh |
|---|---|---|---|
| Variabel channel, `Set(X=1)` | akhir panggilan | tidak | dialplan |
| Variabel global, `[globals]` | restart atau reload file berikutnya | ya | kamu, dengan editor |
| AstDB, `Set(DB(a/b)=1)` | ada yang menghapusnya | ya | dialplan atau console |

Kalau orang harus bisa mengubah sebuah nilai **dengan teleponnya**, tempatnya di
AstDB.

## Empat operasi

| Di dialplan | Yang dilakukan |
|---|---|
| `Set(DB(office/closed)=yes)` | menyimpan, mengganti nilai lama |
| `${DB(office/closed)}` | membaca, kosong kalau tidak ada |
| `${DB_EXISTS(office/closed)}` | `1` kalau ada, kalau tidak `0` |
| `${DB_DELETE(office/closed)}` | menghapus, dan mengembalikan nilai lamanya |

`DB_DELETE` adalah fungsi, jadi membutuhkan sebuah baris di sekelilingnya. Itulah
alasan adanya `Set(OLD=${DB_DELETE(...)})`, walaupun `OLD` tidak dipakai siapa
pun.

Hal yang sama dari console:

```bash
sudo asterisk -rx "database put office closed 5502"
sudo asterisk -rx "database show office"
```

Output:

    /office/closed                                    : 5502
    1 results found.

```bash
sudo asterisk -rx "database del office closed"
```

Di dialplan, family dan key dipisahkan garis miring. Di console, dipisahkan
spasi.

## Sakelar malam

Hari ini kantor tutup lebih awal. Seseorang menekan `*74`, dan nomor kantor
mengatakannya sampai seseorang menekan `*74` lagi:

```ini
exten = *74,1,Answer()
    same = n,Wait(1)
    same = n,GotoIf(${DB_EXISTS(office/closed)}?reopen)
    same = n,Set(DB(office/closed)=${CALLERID(num)})
    same = n,Playback(activated)
    same = n,Hangup()
    same = n(reopen),Set(OLD=${DB_DELETE(office/closed)})
    same = n,Playback(de-activated)
    same = n,Hangup()
```

Satu nomor mengerjakan keduanya. Kalau nilainya ada, nilainya dihapus, kalau
tidak, nilainya dibuat. Nilainya adalah extension orang yang menutup kantor,
karena `yes` saja tidak mengatakan sebanyak itu.

4137 adalah nomor kantor dengan pertanyaan ini di depannya:

```ini
exten = 4137,1,GotoIf(${DB_EXISTS(office/closed)}?closed)
    same = n,Goto(internal,5500,1)
    same = n(closed),NoOp(Closed by ${DB(office/closed)})
    same = n,Playback(ss-noservice)
    same = n,Hangup()
```

102 menekan `*74`, lalu 101 menekan 4137:

    -- Executing [4137@office:1] GotoIf("PJSIP/101-0000002c", "1?closed") in new stack
    -- Goto (office,4137,3)
    -- Executing [4137@office:3] NoOp("PJSIP/101-0000002c", "Closed by 5502") in new stack

::: warn
Suatu saat ada yang lupa membuka kantor lagi, dan sepanjang hari berikutnya
penelepon mendengar bahwa tidak ada orang. Nilainya bertahan setelah restart.
Kalau kamu memakai sakelar malam, periksa setiap pagi: `database show office`.
:::

## Nomor singkat untuk setiap telepon

`*7515503` menyimpan 5503 di bawah angka 1. Setelah itu `*761` menghubunginya.
Setiap telepon punya sepuluh angkanya sendiri:

```ini
exten = _*75X550[1-4],1,Answer()
    same = n,Set(DB(short/${CALLERID(num)}/${EXTEN:3:1})=${EXTEN:4})
    same = n,Wait(1)
    same = n,Playback(speed-dial&is-set-to)
    same = n,SayDigits(${EXTEN:4})
    same = n,Hangup()

exten = _*76X,1,Set(TARGET=${DB(short/${CALLERID(num)}/${EXTEN:3})})
    same = n,GotoIf($["${TARGET}" = ""]?empty)
    same = n,Goto(internal,${TARGET},1)
    same = n(empty),Playback(speed-dial-empty)
    same = n,Hangup()
```

Key-nya punya dua bagian, `short/5501/1`: siapa, dan angka yang mana. Karena nomor
penelepon ada di dalam key, dua orang bisa memakai angka yang sama tanpa saling
mengganggu:

```bash
sudo asterisk -rx "database show short"
```

Output:

    /short/5501/1                                     : 5503

Potong `*7515503` menjadi beberapa bagian untuk melihat dari mana key-nya
berasal:

| Bagian | Ditulis | Nilai |
|---|---|---|
| kode | `${EXTEN:0:3}` | `*75` |
| angka | `${EXTEN:3:1}` | `1` |
| tujuan | `${EXTEN:4}` | `5503` |

Pattern `550[1-4]` hanya menerima extension kita sendiri, dengan alasan yang sama
seperti pada penerusan: tidak ada yang bisa menyimpan nomor mahal.

## Nama yang baik

Kamu yang memilih nama family dan key. Sebuah rencana menghindarkan masalah:

- Satu family untuk satu keperluan: `forward`, `dnd`, `short`, `holiday`.
- Key mengatakan *untuk siapa atau apa*: sebuah extension, sebuah tanggal.
- Urutan yang sama di mana-mana. `short/5501/1` di satu tempat dan
  `short/1/5501` di tempat lain adalah dua nilai yang berbeda.
- Tulis daftar family-nya di rencana kantormu.

## Lihat isinya dan perbaiki

| Perintah | Kegunaan |
|---|---|
| `database show` | semuanya |
| `database show forward` | satu family |
| `database showkey 5502` | semua yang disimpan di bawah key ini, di semua family |
| `database deltree short/5501` | semua nomor singkat dari satu telepon |

Saat seorang rekan keluar, cari extension-nya dan hapus yang menjadi miliknya.
Kalau tidak, orang berikutnya di meja itu akan heran kenapa panggilannya pergi ke
tempat lain.

`database show` tanpa family juga menampilkan `/registrar/contact/...`. Di sana
Asterisk menyimpan alamat telepon-telepon yang terdaftar. Jangan sentuh entri
ini.

Seluruh database adalah satu file, `/var/lib/asterisk/astdb.sqlite3`. File ini
tidak ada di `/etc/asterisk`, jadi skrip backup dari
[proyek Bagian 2](project-01-config-backup.html) tidak menyertakannya. Tambahkan:
penerusan dan nomor singkat tidak bisa diketik ulang oleh siapa pun selain
pemiliknya.

::: try-this
Simpan 5502 di bawah angka 1 pada telepon 101, dan 5504 di bawah angka yang sama
pada telepon 102. Tebak keluaran `database show short`, lalu periksa.
:::

## Bersihkan

Hapus file latihan dari bab ini sebelum memulai proyek:

```bash
sudo sh -c 'rm -f /etc/asterisk/extensions.d/13?-*.conf /etc/asterisk/extensions.d/hw13*.conf'
sudo asterisk -rx "database deltree office"
sudo asterisk -rx "database deltree short"
sudo asterisk -rx "dialplan reload"
```

Kalau kamu ingin tetap memakai sakelar malam atau nomor singkat, salin ke sebuah
file dengan namamu sendiri, misalnya `office-extras.conf`.

## PR

::: homework
### Soal 1 — Jenis yang mana?

Variabel channel, variabel global, atau AstDB?

1. Jumlah percobaan dalam sebuah perulangan.
2. Apakah petugas kebersihan sudah selesai di ruang rapat, diisi dari telepon di
   sana.
3. Nomor yang ditampilkan kantor kepada orang di luar.
4. Extension yang ditekan penelepon, untuk dipakai setelah sebuah `Gosub`.

### Soal 2 — Telepon balik

3139 dan sebuah extension menghubunginya dan mengingat peneleponnya. 3139 saja
menelepon balik orang terakhir yang menghubungimu dengan cara ini.
`exercises/13/homework/13c-01-call-back.conf`.

### Tantangan — Buka lagi sendiri

Ubah sakelar malam supaya menyimpan tanggalnya, dan hanya berarti tutup pada hari
yang sama. `STRFTIME` dijelaskan di [13a](13a-opening-hours.html).
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](13c-astdb-solutions.html).
