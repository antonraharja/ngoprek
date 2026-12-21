# 12. Dialplan yang terstruktur

Sejauh ini, setiap context berisi extension-nya sendiri. Kalau kantor dan
toko sama-sama boleh memakai tes echo, extension-nya harus ditulis dua kali.
Di bab ini kamu menulis setiap extension satu kali, lalu memilih untuk setiap
kelompok telepon bagian mana yang boleh dipakainya.

## include

Sebuah context bisa menyertakan context lain:

    [office]
    include = internal
    include = services
    include = invalid

Telepon di `office` bisa menghubungi semua yang ada di `[internal]`,
`[services]`, dan `[invalid]`. Jangan tertukar dengan `#include`: yang itu
membaca sebuah **file**, sedangkan `include =` menambahkan sebuah
**context**.

## Dua macam context

Pisahkan keduanya:

- **Context berisi extension** melakukan sesuatu: `[internal]` membuat
  telepon berdering, `[services]` berisi tes echo dan jam. Tidak ada telepon
  yang ditaruh langsung di dalamnya.
- **Context untuk telepon** hanya berisi include: `[office]`, `[store]`,
  `[warehouse]`. Context ini menjawab pertanyaan "siapa boleh menghubungi
  apa?"

`exercises/12/extensions.d/phones.conf` adalah tabel dari rencana kantormu,
ditulis untuk Asterisk:

```ini
[office]
include = internal
include = services
include = invalid

[store]
include = internal
include = services
include = invalid

[warehouse]
include = internal
include = invalid
```

Gudang tidak punya `services`, jadi tidak bisa memakai 88. Untuk
mengizinkannya, kamu cukup menambahkan satu baris.

## Keempat file

| File | Context | Isi |
|---|---|---|
| `phones.conf` | `[office]`, `[store]`, `[warehouse]` | apa yang boleh dihubungi setiap kelompok |
| `internal.conf` | `[internal]` | 5501 sampai 5504 |
| `services.conf` | `[services]` | 1000, 77, 78, 86, 88, 89 |
| `invalid.conf` | `[invalid]` | semua nomor lain dengan dua digit atau lebih |

Yang baru di `services.conf`: 88 menyebutkan waktu, dan 77 merekam pesan yang
diputar kembali oleh 78:

```ini
exten = 77,1,Answer()
    same = n,Wait(1)
    same = n,Playback(vm-rec-temp)
    same = n,Record(recordings/temp-${CALLERID(num)}.wav,3,30,k)
    same = n,Wait(1)
    same = n,Playback(recordings/temp-${CALLERID(num)})
    same = n,Hangup()

exten = 78,1,Answer()
    same = n,Wait(1)
    same = n,Playback(recordings/temp-${CALLERID(num)})
    same = n,Hangup()
```

`Record` berhenti setelah hening 3 detik, setelah 30 detik, atau saat
penelepon menekan `#`. Opsi `k` tetap menyimpan rekaman kalau penelepon
langsung menutup telepon. Namanya berisi nomor penelepon, jadi setiap telepon
punya file-nya sendiri.

Direktori `recordings/` adalah milik pengguna `asterisk` dan menjadi tempat
file suaramu sendiri. Bab 22 membahasnya lagi.

## Include terakhir

```ini
[invalid]
exten = _X.,1,NoOp(${CALLERID(num)} may not dial ${EXTEN}, or it does not exist)
    same = n,Playback(cannot-complete-as-dialed)
    same = n,Congestion(5)
    same = n,Hangup()
```

`_X.` cocok dengan nomor apa pun yang terdiri dari dua digit atau lebih.
Penelepon yang menekan nomor yang tidak ada mendengar sebuah kalimat, bukan
keheningan, dan console memberi tahu kamu siapa yang mencoba apa.

## Urutan include

Asterisk lebih dulu mencari nomor di context itu sendiri. Kalau tidak
menemukan apa pun di sana, Asterisk menelusuri include **dari atas ke bawah
dan mengambil context pertama yang punya kecocokan**. Di dalam satu context,
pattern yang paling spesifik menang. Antar-include, hanya urutan yang
menentukan.

Itulah sebabnya `invalid` harus terakhir. Context itu cocok dengan hampir semua
nomor, jadi apa pun yang ada di bawahnya tidak pernah tercapai.

Tanyakan ke Asterisk bagaimana urutan pencariannya:

```bash
sudo asterisk -rx "dialplan show 88@office"
```

Output:

    [ Included context 'services' created by 'pbx_config' ]
      '88' =>           1. Answer()                        [services.conf:74]
                        2. Wait(1)                         [services.conf:75]
                        3. SayUnixTime()                   [services.conf:76]
                        4. Hangup()                        [services.conf:77]

    [ Included context 'invalid' created by 'pbx_config' ]
      '_X.' =>          1. NoOp(${CALLERID(num)} may not dial ${EXTEN}, ...
    ...

Kecocokan pertama adalah yang akan dijalankan.

## Pasang

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/12/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo rm /etc/asterisk/extensions.d/10-patterns.conf
sudo asterisk -rx "dialplan reload"
```

Kalau file PR atau file latihan dari Bab 9 dan 10 masih ada di sana, hapus juga:

```bash
sudo sh -c 'cd /etc/asterisk/extensions.d && rm -f hw*.conf 09?-*.conf 10?-*.conf'
```

File-file itu menambahkan
extension langsung ke `[office]`, dan justru itu yang dihindari bab ini.
`sh -c '...'` dibutuhkan karena ada `*`. Shell-mu sendiri tidak boleh melihat
isi direktori ini, jadi tidak bisa menemukan file-nya. Shell yang dijalankan
oleh `sudo` bisa.

Uji dari gudang, telepon 104. Tekan 88:

    -- Executing [88@warehouse:1] NoOp("PJSIP/104-00000000", "5504 may not dial 88, or it does not exist") in new stack
    -- Executing [88@warehouse:2] Playback("PJSIP/104-00000000", "cannot-complete-as-dialed") in new stack

Console menampilkan `88@warehouse`, walaupun barisnya ada di `[invalid]`.
Panggilan tetap berada di context teleponnya. Include hanya meminjamkan
extension-nya.

::: try-this
Tekan 77, sebutkan namamu, tutup telepon, lalu tekan 78. Kemudian lakukan hal
yang sama dari telepon kedua. Apakah kamu mendengar suara yang benar di
masing-masing telepon?
:::

## Mengapa ini penting

Bab-bab berikutnya menambahkan context untuk panggilan keluar: lokal,
interlokal, seluler, internasional. Biaya masing-masing berbeda, dan setiap
telepon hanya mendapat yang dibutuhkannya. Di sistem telepon lama, ini
disebut **class of service**. Kalau seseorang mengetahui password telepon
gudang, dia bisa menghubungi nomor-nomor yang boleh dihubungi gudang, dan
tidak lebih dari itu.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [12a Tingkat izin untuk kantor yang lebih besar](12a-permission-levels.html)

## PR

::: homework
### Soal 1 — Telepon di lobi

Pengunjung boleh memakai telepon lobi. Tulis context `[lobby]` yang bisa
menghubungi 5501 dan 86, dan tidak ada yang lain. Semua nomor lain memutar
pesan "cannot be completed". `exercises/12/homework/01-lobby.conf`.

### Soal 2 — Urutan yang salah

Sebuah telepon di `[meeting-room]` menekan 88 dan mendengar "cannot be
completed". Mengapa? `exercises/12/homework/02-wrong-order.conf`.

### Tantangan — Rencana yang lebih aman

Bandingkan rencana kantormu dari proyek Bagian 1 dengan context di bab ini.
Tulis `phones.conf` untuk kelompok *milikmu*. Apakah ada dua kelompok dengan
include yang sama? Apakah kamu masih membutuhkan keduanya?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](12-structured-dialplan-solutions.html).
