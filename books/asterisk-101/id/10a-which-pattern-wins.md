# 10a. Pattern mana yang menang

Di dialplan sungguhan, satu nomor sering cocok dengan beberapa pattern. Bab 10
mengatakan bahwa yang paling spesifik menang. Halaman ini menjelaskan apa arti
"spesifik", menunjukkan cara bertanya kepada Asterisk, dan cara memilih nomor
supaya pertanyaan itu tidak muncul.

Context-context-nya ada di `exercises/10/practice/10a-pattern-test.conf`.
Tidak ada telepon yang memakainya. Semuanya hanya untuk `dialplan show`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/10/practice/10a-pattern-test.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

## Enam pattern untuk satu nomor

```ini
[pattern-test]
exten = _X.,1,NoOp(anything with two or more digits)
exten = _5X.,1,NoOp(5 and at least two more)
exten = _55XX,1,NoOp(55 and two digits)
exten = _550X,1,NoOp(550 and one digit)
exten = _550[1-4],1,NoOp(5501 to 5504)
exten = 5501,1,NoOp(exactly 5501)
```

5501 cocok dengan semuanya. Tanyakan mana yang dipakai:

```bash
sudo asterisk -rx "dialplan show 5501@pattern-test"
```

Output:

      '5501' =>         1. NoOp(exactly 5501)
      '_550[1-4]' =>    1. NoOp(5501 to 5504)
      '_550X' =>        1. NoOp(550 and one digit)
      '_55XX' =>        1. NoOp(55 and two digits)
      '_5X.' =>         1. NoOp(5 and at least two more)
      '_X.' =>          1. NoOp(anything with two or more digits)

`dialplan show` menampilkan semua yang cocok dalam urutan yang dipakai Asterisk.
**Baris pertama adalah yang dijalankan.** Di file, urutannya terbalik. Urutan di
dalam file tidak berpengaruh.

Nomor lain gugur dari daftar mulai dari atas:

| Nomor | Yang pertama cocok | Kenapa yang di atasnya tidak cocok |
|---|---|---|
| 5501 | `5501` | |
| 5504 | `_550[1-4]` | bukan 5501 |
| 5507 | `_550X` | 7 tidak ada di `[1-4]` |
| 5512 | `_55XX` | digit ketiganya bukan 0 |
| 55012 | `_5X.` | punya lima digit, yang lain empat |
| 12 | `_X.` | tidak diawali 5 |

## Aturannya

Bandingkan dua pattern dari kiri, karakter demi karakter. Di tempat pertama yang
berbeda, yang **mengizinkan lebih sedikit karakter** menang. Apa yang ada setelah
tempat itu tidak dihitung lagi.

Dari kuat ke lemah:

| Karakter | Mengizinkan |
|---|---|
| sebuah digit, seperti `5` | 1 karakter |
| sebuah himpunan, seperti `[1-4]` | sebanyak isinya |
| `N` | 8 |
| `Z` | 9 |
| `X` | 10 |
| `.` | sisa apa pun, minimal satu karakter |
| `!` | sisa apa pun, boleh kosong |

Pada `_550[1-4]` dan `_550X`, tiga karakter pertamanya sama. Di tempat keempat,
empat kemungkinan melawan sepuluh.

"Dari kiri" itu penting. Mana yang menang untuk 5501?

```ini
[pattern-test-2]
exten = _5X01,1,NoOp(5X01)
exten = _55XX,1,NoOp(55XX)
```

Kebanyakan orang menjawab `_5X01`, karena punya tiga digit tetap sedangkan yang
lain hanya dua. Asterisk menjawab:

```bash
sudo asterisk -rx "dialplan show 5501@pattern-test-2"
```

Output:

      '_55XX' =>        1. NoOp(55XX)
      '_5X01' =>        1. NoOp(5X01)

Karakter kedua yang menentukan: `5` lebih kuat dari `X`. Angka `01` di akhir
tidak pernah dibandingkan.

::: try-this
Tutup kolom kedua dan tentukan untuk setiap pasangan pattern mana yang menang.
Lalu tulis pasangan-pasangan itu di sebuah context percobaan dan tanyakan kepada
Asterisk.

| Pasangan | Pemenang |
|---|---|
| `_55.` dan `_55XX` | `_55XX`, di karakter ketiga |
| `_5N1` dan `_5X1` | `_5N1`, 8 melawan 10 |
| `_9X.` dan `_90X.` | `_90X.`, di karakter kedua |
:::

## Himpunan adalah daftar karakter

Sebuah himpunan di dalam kurung siku mewakili **satu** karakter:

| Himpunan | Cocok | Tidak cocok |
|---|---|---|
| `_[135]` | 1, 3, 5 | 13 |
| `_[1-3]` | 1, 2, 3 | 4 |
| `_[1-38]` | 1, 2, 3, 8 | 7, 38 |

`[1-38]` tidak berarti "dari 1 sampai 38". Artinya rentang 1 sampai 3, dan 8.
Untuk 1 sampai 38 kamu membutuhkan tiga pattern: `_Z` untuk 1 sampai 9, `_[12]X`
untuk 10 sampai 29, dan `_3[0-8]` untuk 30 sampai 38.

Ini cara umum untuk rentang yang tidak berakhir di angka bulat: potong menjadi
bagian-bagian yang hanya berubah di digit-digit terakhirnya.

| Rentang | Pattern |
|---|---|
| 200 sampai 299 | `_2XX` |
| 200 sampai 249 | `_2[0-4]X` |
| 200 sampai 255 | `_2[0-4]X`, `_25[0-5]` |

## Pilih nomor yang tidak tumpang tindih

Kalau setiap digit pertama punya satu arti, kamu tidak pernah membutuhkan aturan
tadi:

| Digit pertama | Arti | Pattern |
|---|---|---|
| 2 | grup dan queue | `_2XXX` |
| 5 | rekan kerja | `_55XX` |
| 6 | ruang konferensi | `_61XX` |
| 7, 8 | layanan | `_7X`, `_8X` |
| 9 | nomor di luar | `_9X.` |

Sisa buku ini mengikuti rencana tersebut. Dua aturan menjaganya tetap rapi:

- Jangan memberi rekan kerja nomor yang diawali 9. Angka 9 untuk panggilan ke
  luar.
- Sediakan lebih banyak dari yang dibutuhkan. Kantor dengan 30 orang mengambil
  5500 sampai 5599, bukan 5501 sampai 5530.

Tumpang tindih berguna dalam satu keadaan: aturan umum dengan pengecualian.
`_55XX` membuat telepon berdering, dan `5555` adalah lift, yang dijawab oleh
perusahaan lain. Nomor persis menang, jadi pengecualiannya tidak membutuhkan
kondisi tambahan.

## Sebelum mempercayai sebuah pattern

Uji dengan lebih dari satu nomor yang terpikir olehmu:

1. Sebuah nomor di tengah rentang.
2. Nomor pertama dan terakhir.
3. Nomor tepat sebelum dan sesudah rentang. Keduanya **tidak boleh** cocok.
4. Nomor dengan satu digit lebih, dan satu digit kurang.

Untuk `_550[1-4]` nomornya adalah 5502, 5501, 5504, 5500, 5505, 55011, dan 550.
Satu baris shell menanyakan semuanya dan hanya menampilkan pemenangnya:

```bash
for n in 5502 5501 5504 5500 5505 55011 550; do echo "$n:"; sudo asterisk -rx "dialplan show $n@pattern-test" | grep -m 1 "=>"; done
```

`grep -m 1` berhenti setelah kecocokan pertama. Tiga nomor pertama harus
menampilkan `_550[1-4]` atau nomor persis `5501`, yang lainnya sesuatu yang lain.

## PR

::: homework
### Soal 1 — Siapa yang menang?

Sebuah context berisi `_0X.`, `_08X.`, `_0[27]1X.`, `_021X.`, dan `_0N1X.`.
Tulis untuk setiap nomor pattern mana saja yang cocok, dan mana yang menang.

1. 0210000
2. 0840000
3. 0710000
4. 0550000

### Soal 2 — Telepon di lift

5500 sampai 5549 adalah rekan kerja, 5550 sampai 5559 ruang rapat, 5555 adalah
lift. Nomor lainnya tidak boleh ada.
`exercises/10/homework/10a-01-overlap.conf`.

### Tantangan — Dari 17 sampai 128

Tulis pattern sesedikit mungkin untuk nomor 17 sampai 128.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](10a-which-pattern-wins-solutions.html).
