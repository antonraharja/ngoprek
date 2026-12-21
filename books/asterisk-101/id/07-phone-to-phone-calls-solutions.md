# 07. Panggilan antartelepon — Solusi PR

Coba setiap soal sendiri dulu, lalu bandingkan.

## Soal 1 — Telepon keempat

**Soal.** Tambahkan akun 104, "Warehouse", di context `warehouse`.

**Cara berpikir.** Setiap akun punya tiga bagian yang sama. Salin dari 103 dan
ubah setiap tempat yang memuat 103: nama bagian, `auth`, `aors`, `username`,
`callerid`.

**Solusi yang dikerjakan.**

```ini
[104]
type=endpoint
context=warehouse
disallow=all
allow=g722,ulaw,alaw
auth=104
aors=104
callerid="Warehouse" <104>

[104]
type=auth
auth_type=userpass
username=104
password=CHANGE-ME-104

[104]
type=aor
max_contacts=1
remove_existing=yes
qualify_frequency=60
```

Setelah `pjsip reload`, `pjsip show endpoints` menampilkan 104.

**Kesalahan umum.** Ada satu 103 yang tertinggal. Dengan `aors=103`, panggilan
ke gudang berdering di toko. Dengan `auth=103`, telepon itu membutuhkan
password milik toko.

## Soal 2 — Siapa yang boleh menelepon gudang?

**Soal.** Kantor dan toko bisa menelepon 104. Gudang bisa menelepon 101 dan
103.

**Cara berpikir.** Terjemahkan setiap kalimat menjadi "context X berisi
extension Y". *Penelepon* menentukan context-nya, *telepon yang dihubungi*
adalah extension-nya.

**Solusi yang dikerjakan.**

```ini
[office]
exten = 104,1,Dial(PJSIP/104,20)
    same = n,Hangup()

[store]
exten = 104,1,Dial(PJSIP/104,20)
    same = n,Hangup()

[warehouse]
exten = 101,1,Dial(PJSIP/101,20)
    same = n,Hangup()

exten = 103,1,Dial(PJSIP/103,20)
    same = n,Hangup()
```

**Kesalahan umum.** Menambahkan 104 ke `[warehouse]`. Itu membuat gudang bisa
menelepon dirinya sendiri, dan tidak ada orang lain yang bisa menghubunginya.

## Tantangan — Uji setiap pasangan

**Soal.** Cari tahu telepon mana yang bisa menelepon telepon mana, tanpa
menelepon.

**Cara berpikir.** Sebuah panggilan berhasil kalau context penelepon berisi
nomornya. `dialplan show NUMBER@CONTEXT` menjawab pertanyaan itu.

**Solusi yang dikerjakan.**

| Penelepon | 101 | 102 | 103 | 104 |
|---|---|---|---|---|
| 101 (`office`) | ya | ya | ya | ya |
| 102 (`office`) | ya | ya | ya | ya |
| 103 (`store`) | ya | tidak | tidak | ya |
| 104 (`warehouse`) | ya | tidak | ya | tidak |

Untuk "tidak", Asterisk menjawab:

```bash
sudo asterisk -rx "dialplan show 102@store"
```

Output:

    There is no existence of 102@store extension

**Kesalahan umum.** Menanyakan `dialplan show 102` tanpa context. Asterisk lalu
mencari *context* bernama 102, dan mengatakan bahwa context itu tidak ada.

## Selesai?

Kamu punya sistem telepon yang berfungsi untuk kantor dengan empat orang.
Sebelum sistemnya bertambah besar, [Bab 8](08-asterisk-console.html)
menunjukkan cara melihat ke dalamnya.
