# 10a. Pattern mana yang menang — Solusi PR

Coba setiap soal sendiri dulu. Semuanya bisa kamu periksa dengan sebuah context
percobaan dan `dialplan show NUMBER@CONTEXT`.

## Soal 1 — Siapa yang menang?

**Soal.** Tentukan pemenang di antara `_0X.`, `_08X.`, `_0[27]1X.`, `_021X.`,
dan `_0N1X.`.

**Cara berpikir.** Coret dulu pattern yang tidak cocok. Lalu bandingkan sisanya
dari kiri. Semuanya diawali 0, jadi karakter kedua yang menentukan.

**Solusi yang dikerjakan.**

| Nomor | Cocok | Pemenang |
|---|---|---|
| 0210000 | `_021X.`, `_0[27]1X.`, `_0N1X.`, `_0X.` | `_021X.`: satu digit di tempat kedua |
| 0840000 | `_08X.`, `_0X.` | `_08X.` |
| 0710000 | `_0[27]1X.`, `_0N1X.`, `_0X.` | `_0[27]1X.`: 2 kemungkinan melawan 8 dan 10 |
| 0550000 | `_0X.` | `_0X.` |

**Kesalahan umum.** Menganggap 0840000 cocok dengan `_0N1X.`. Angka 8 termasuk
`N`, tapi karakter ketiganya harus 1.

## Soal 2 — Telepon di lift

**Soal.** Tiga kelompok di 55XX, dan tidak ada yang lain.

**Cara berpikir.** Rekan kerja punya 0 sampai 4 di tempat ketiga, ruang rapat
punya 5. Lift adalah pengecualian di antara ruang-ruang itu, jadi nomor persis
sudah cukup.

**Solusi yang dikerjakan.**

```ini
[hw10a]
exten = _55[0-4]X,1,NoOp(a colleague)
exten = _555X,1,NoOp(a meeting room)
exten = 5555,1,NoOp(the lift)
```

`dialplan show 5560@hw10a` menjawab `There is no existence of 5560@hw10a
extension`.

**Kesalahan umum.** Menulis `_55XX` untuk rekan kerja. Itu berfungsi untuk semua
nomor di soal, tapi 5560 sampai 5599 juga jadi ada.

## Tantangan — Dari 17 sampai 128

**Soal.** Cakup 17 sampai 128 dan tidak ada yang lain.

**Cara berpikir.** Naik mulai dari 17 dan setiap kali ambil potongan terbesar
yang muat: sampai akhir puluhan, sampai akhir ratusan, lalu turun ke potongan
terakhir.

**Solusi yang dikerjakan.** Empat pattern:

| Pattern | Nomor |
|---|---|
| `_1[7-9]` | 17 sampai 19 |
| `_[2-9]X` | 20 sampai 99 |
| `_1[01]X` | 100 sampai 119 |
| `_12[0-8]` | 120 sampai 128 |

`_NX` adalah cara lain untuk menulis `_[2-9]X`.

**Kesalahan umum.** Lupa bahwa pattern dengan dua dan tiga karakter tidak pernah
bersaing. `_1[7-9]` tidak bisa mengambil 170.

## Selesai?

Kamu tahu baris mana yang berjalan. Halaman berikutnya tentang nilai-nilai di
dalamnya: [10b](10b-working-with-values.html).
