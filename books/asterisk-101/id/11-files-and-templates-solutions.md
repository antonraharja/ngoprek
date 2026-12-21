# 11. File dan template — Solusi PR

Coba setiap soal sendiri dulu. Setiap selesai reload, periksa
`pjsip show endpoints` dan bagian akhir `/var/log/asterisk/messages.log`.

## Soal 1 — Satu telepon lagi

**Soal.** Tambahkan telepon 105, "Meeting Room" <5505>, dengan template yang
ada.

**Cara berpikir.** Yang perlu ditulis hanya yang berbeda dari telepon lain:
context, nama section auth dan aor, caller ID, username, dan password.

**Solusi yang dikerjakan.**

```ini
[105](phone)
context=office
auth=105
aors=105
callerid="Meeting Room" <5505>

[105](phone-auth)
username=105
password=CHANGE-ME-105

[105](phone-aor)
```

**Kesalahan umum.** Tidak menulis `[105](phone-aor)` karena section itu tidak
punya baris sendiri. Section-nya tetap dibutuhkan. `aors=105` merujuk ke
sana.

## Soal 2 — Dua perangkat

**Soal.** Buat akun 106 bisa dipakai di dua perangkat sekaligus.

**Cara berpikir.** Semua isi `phone-aor` sudah benar kecuali satu nilai. Jadi
mulai dari situ dan ubah nilai itu.

**Solusi yang dikerjakan.**

```ini
[two-devices-aor](!,phone-aor)
max_contacts=2

[106](phone)
context=office
auth=106
aors=106
callerid="Manager" <5506>

[106](phone-auth)
username=106
password=CHANGE-ME-106

[106](two-devices-aor)
```

Di dialplan, buat keduanya berdering dengan
`Dial(${PJSIP_DIAL_CONTACTS(106)},20)`.

**Kesalahan umum.** Menulis `(phone-aor)` tanpa `!`. Itu membuat aor sungguhan
bernama `two-devices-aor`, yang tidak dipakai siapa pun.

## Soal 3 — Perbaiki akunnya

**Soal.** Temukan tiga kesalahan di akun 107.

**Cara berpikir.** Ikuti rujukannya. Endpoint menyebut sebuah auth dan sebuah
aor: apakah keduanya ada? Lalu bandingkan nama opsinya dengan akun yang sudah
jalan.

**Solusi yang dikerjakan.**

```ini
[107](phone)
context=office
auth=107
aors=107
callerid="Lobby" <5507>

[107](phone-auth)
username=107
password=CHANGE-ME-107

[107](phone-aor)
```

1. `aors=170` seharusnya `107`.
2. Nama opsinya `username`, bukan `user`.
3. Nama template-nya `phone-aor`, bukan `phone_aor`.

**Kesalahan umum.** Memperbaiki dua yang pertama lalu kaget karena telepon lain
berhenti bekerja. Di template yang tidak dikenal pada nomor 3, Asterisk
berhenti membaca. `phones.conf` urutannya lebih belakang menurut abjad, jadi
101 sampai 104 hilang.

## Tantangan — Satu password untuk menemukan semuanya

**Soal.** Cetak nama akun yang memakai password `CHANGE-ME`.

**Cara berpikir.** `grep` menemukan baris password, tapi namanya ada di baris
sebelumnya, di `username=`. Cetak satu baris sebelum setiap baris yang cocok,
ambil hanya baris-baris itu, lalu potong bagian depannya.

**Solusi yang dikerjakan.**

```bash
grep -B1 'password=CHANGE-ME' exercises/11/pjsip.d/phones.conf | grep username | cut -d= -f2
```

Output:

    101
    102
    103
    104

**Kesalahan umum.** Mengandalkannya begitu saja. Perintah ini hanya jalan
selama `username` berada tepat di atas `password`.

## Selesai?

Akun-akunnya sudah pendek dan mudah dibaca. Dialplan layak mendapat perhatian
yang sama: [Bab 12](12-structured-dialplan.html) memberinya struktur yang
membuat izin terlihat jelas.
