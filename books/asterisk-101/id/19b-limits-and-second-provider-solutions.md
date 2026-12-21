# 19b. Batas, PIN pribadi dan provider kedua — Solusi PR

Coba dulu setiap soal sendiri. Untuk pengujian, turunkan batasnya, misalnya menjadi dua
panggilan per hari.

## Soal 1 — Baca log-nya

**Soal.** Jelaskan empat jenis baris dan pilih tindakannya.

**Cara berpikir.** Tanyakan untuk setiap baris: ini orang, serangan, atau kerusakan?
Waktu dan jumlah barisnya lebih membantu daripada teksnya.

**Solusi yang dikerjakan.**

1. Seseorang mencoba-coba PIN di malam hari dari toko. Setiap baris mewakili sampai
   tiga percobaan. Cari tahu siapa yang ada di gedung. Kalau tidak ada orang, akun 103
   ada di tangan yang salah: ganti password-nya.
2. Provider pertama mati sejak 09:00. Panggilannya berjalan lewat yang kedua, jadi
   tidak ada yang mengeluh. Hubungi provider-nya, dan perhatikan harga provider kedua.
3. Mungkin panggilan kedua memang bagian dari pekerjaan orang ini. Tanyakan, dan
   naikkan batas untuk telepon ini kalau ada alasannya.
4. Nomor yang salah, dihubungi satu kali. Tidak ada yang perlu dilakukan.

**Kesalahan umum.** Mengabaikan nomor 2 karena semuanya berfungsi. Kalau provider kedua
juga gagal, tidak ada yang ketiga.

## Soal 2 — Panggilan dalam sehari

**Soal.** Hitung panggilan setiap telepon dan berhenti di angka 20.

**Cara berpikir.** Angkanya harus bertahan setelah panggilan berakhir, jadi tempatnya di
AstDB. Kalau tanggalnya menjadi bagian dari key, setiap hari dimulai dengan penghitung
yang baru.

**Solusi yang dikerjakan.**

```ini
[globals]
MAX_CALLS_PER_DAY=20

[services]
exten = _3195NXXXXX.,1,NoOp(${CALLERID(num)} wants ${EXTEN:4})
    same = n,Set(KEY=calls/${STRFTIME(,,%Y%m%d)}/${CALLERID(num)})
    same = n,Set(COUNT=${IF(${DB_EXISTS(${KEY})}?${DB(${KEY})}:0)})
    same = n,GotoIf($[${COUNT} >= ${MAX_CALLS_PER_DAY}]?refuse)
    same = n,Set(DB(${KEY})=$[${COUNT} + 1])
    same = n,Gosub(dial-out,s,1(${EXTEN:4}))
    same = n,Hangup()
    same = n(refuse),Log(WARNING,${CALLERID(num)} has used ${COUNT} outside calls today, wanted ${EXTEN:4})
    same = n,Playback(all-circuits-busy-now)
    same = n,Hangup()
```

Dengan batas dua, panggilan ketiga:

Output:

    WARNING[4163][C-00000038] Ext. 31952000005: 5501 has used 2 outside calls today, wanted 2000005

```bash
sudo asterisk -rx "database show calls"
```

Output:

    /calls/20261212/5501                              : 2

**Kesalahan umum.** Melupakan hari-hari yang lama. Setiap hari meninggalkan satu entri
untuk setiap telepon. Hapus dari waktu ke waktu:
`database deltree calls/20261212`.

## Tantangan — Nomor yang salah

**Soal.** Jangan mencoba provider kedua untuk nomor yang tidak ada.

**Cara berpikir.** Keputusannya ada di antara `Dial` dan label `failed`, sama seperti
yang untuk `BUSY`.

**Solusi yang dikerjakan.** Satu baris setelah pemeriksaan `NOANSWER`, dan satu jawaban
di akhir:

        same = n,GotoIf($["${HANGUPCAUSE}" = "1"]?nonumber)
        ...
        same = n(nonumber),Playback(cannot-complete-as-dialed)
        same = n,Return()

**Kesalahan umum.** Memeriksa `CHANUNAVAIL` sebagai ganti penyebabnya. Dengan begitu,
provider yang tidak bisa dijangkau tidak pernah digantikan oleh yang kedua.

## Selesai?

Panggilan keluarmu sekarang punya batas, nama dan jalan kedua. Lanjutkan dengan
[Bab 20](20-dahdi-cards.html) untuk saluran analog, atau dengan
[proyek Bagian 5](project-04-two-offices.html).
