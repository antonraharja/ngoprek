# 09a. Label, lompatan, dan perulangan

Bab 9 memakai satu label dan satu `GotoIf`. Halaman ini melihat keduanya lebih
dekat: bagaimana langkah diberi nomor, cara-cara menulis lompatan, jawaban
tersendiri untuk setiap hasil `Dial`, dan perulangan yang berhenti sendiri.

Contoh-contohnya ada di `exercises/09/practice/09a-jumps.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/09/practice/09a-jumps.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

::: note
Extension yang diawali 4 adalah untuk latihan: 4, nomor bab, sebuah angka.
4091 adalah yang pertama dari Bab 9.
:::

## `n` menjadi berapa?

Kamu menulis `n`, Asterisk yang menghitung. `dialplan show` menampilkan
hasilnya:

```bash
sudo asterisk -rx "dialplan show 4092@office"
```

Output:

      '4092' =>         1. Set(TRY=1)
         [ring]         2. NoOp(Attempt ${TRY} of 3)
                        3. Dial(PJSIP/102,8)
                        4. Set(TRY=$[${TRY} + 1])
                        5. GotoIf($[${TRY} > 3]?give-up)
                        6. Playback(pls-hold-while-try)
                        7. Goto(ring)
         [give-up]      8. Playback(vm-nobodyavail)
                        9. Hangup()

Nomor-nomor ini sama dengan yang ditampilkan console, seperti pada
`[4092@office:3]`. Label ditulis di dalam kurung siku.

Kamu bisa menulis `Goto(2)` sebagai ganti `Goto(ring)`. Jangan lakukan itu.
Saat kamu menambahkan satu baris di atasnya, nomor 2 menjadi langkah yang lain,
dan lompatannya salah tempat. Label ikut berpindah bersama barisnya.

## Tiga cara menulis tujuan

| Ditulis | Menuju |
|---|---|
| `Goto(ring)` | label di extension yang sama |
| `Goto(4092,ring)` | label di extension lain dalam context yang sama |
| `Goto(office,4092,1)` | langkah mana pun di context mana pun |

Makin banyak bagian yang tidak ditulis, makin dekat tujuannya. Bagian terakhir
selalu berupa label atau nomor.

`GotoIf` menerima jenis tujuan yang sama, dan boleh punya dua:

    GotoIf(condition?yes:no)

| Ditulis | Kondisi benar | Kondisi salah |
|---|---|---|
| `GotoIf(...?busy)` | ke `busy` | baris berikutnya |
| `GotoIf(...?busy:free)` | ke `busy` | ke `free` |
| `GotoIf(...?:free)` | baris berikutnya | ke `free` |

## Satu jawaban untuk setiap hasil

Bab 9 hanya membedakan `BUSY` dari yang lainnya. 4091 punya jawaban untuk
setiap hasil:

```ini
exten = 4091,1,NoOp(Each result has its own answer)
    same = n,Dial(PJSIP/102,10)
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${DIALSTATUS}" = "NOANSWER"]?noanswer)
    same = n,GotoIf($["${DIALSTATUS}" = "CHANUNAVAIL"]?offline)
    same = n,Playback(something-terribly-wrong)
    same = n,Hangup()
    same = n(busy),Playback(extension&is-in-use)
    same = n,Hangup()
    same = n(noanswer),Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(offline),Playback(extension&vm-isunavail)
    same = n,Hangup()
```

Bentuknya selalu sama:

1. Satu `GotoIf` untuk setiap kemungkinan.
2. Setelah yang terakhir, apa yang terjadi kalau *tidak ada* yang cocok. Jangan
   pernah melewatkan ini. Di sini bagian itu menangani `CONGESTION`.
3. Satu blok untuk setiap label, dan setiap blok diakhiri `Hangup()`.

Saat 102 sibuk:

    -- Executing [4091@office:2] Dial("PJSIP/101-00000003", "PJSIP/102,10") in new stack
    -- Called PJSIP/102
      == Everyone is busy/congested at this time (1:1/0/0)
    -- Executing [4091@office:3] GotoIf("PJSIP/101-00000003", "1?busy") in new stack
    -- Goto (office,4091,8)
    -- Executing [4091@office:8] Playback("PJSIP/101-00000003", "extension&is-in-use") in new stack

`ANSWER` dan `CANCEL` tidak perlu blok. Setelah panggilan dijawab, atau saat
penelepon sudah menutup telepon, tidak ada lagi yang mendengarkan.

::: try-this
Hubungi 4091 tiga kali: tolak panggilannya di 102, biarkan berdering, lalu
matikan teleponnya. (Bab 7 menjelaskan kenapa setelah itu kamu harus menunggu dua menit.)
Catat nilai sebelum `?` di setiap baris `GotoIf`.
:::

## Perulangan dengan batas

4092 membuat telepon 102 berdering sampai tiga kali. Ini daftar di atas sebagai
gambar:

```flowchart
N a action 0 1 TRY = 1
N b action 1 1 Bunyikan 102|selama 8 detik
N c action 2 1 TRY = TRY + 1
N d decision 3 1 TRY > 3?
N f action 4 1 "Please hold|while I try"
N e action 4 2 "Nobody is available"
E a b
E b c
E c d
E d f label=tidak
E d e label=ya
E f b route=back
```

Setiap perulangan membutuhkan empat bagian ini:

| Bagian | Di 4092 |
|---|---|
| nilai awal, **sebelum** label | `Set(TRY=1)` |
| label tempat setiap putaran dimulai | `n(ring)` |
| perubahan di setiap putaran | `Set(TRY=$[${TRY} + 1])` |
| pemeriksaan untuk keluar dari perulangan | `GotoIf($[${TRY} > 3]?give-up)` |

Akhir putaran ketiga:

    -- Executing [4092@office:2] NoOp("PJSIP/101-00000005", "Attempt 3 of 3") in new stack
    -- Executing [4092@office:3] Dial("PJSIP/101-00000005", "PJSIP/102,8") in new stack
    -- Nobody picked up in 8000 ms
    -- Executing [4092@office:4] Set("PJSIP/101-00000005", "TRY=4") in new stack
    -- Executing [4092@office:5] GotoIf("PJSIP/101-00000005", "1?give-up") in new stack
    -- Goto (office,4092,8)

Nilai `TRY` di akhir adalah 4, padahal teleponnya berdering tiga kali:
pemeriksaannya ada setelah penambahan. Kalau sebuah perulangan berjalan satu
kali terlalu banyak atau kurang, lihat nilai awalnya dan `>` atau `>=`-nya.

::: warn
Perulangan tanpa akhir berjalan sampai penelepon menutup telepon. Kalau tidak
ada yang memakan waktu di dalamnya, perulangan itu berjalan ribuan kali per
detik dan membuat prosesor sibuk. `Wait(1)` di dalam perulangan membatasi
kerugiannya. Sebuah penghitung mencegahnya.
:::

## Saat langkahnya habis

4093 tidak punya `Hangup()` sebelum labelnya, dan tidak ada juga di akhir:

```ini
exten = 4093,1,GotoIf($["${CALLERID(num)}" = "101"]?desk)
    same = n,Playback(beep)
    same = n(desk),Playback(hello-world)
```

Telepon 101 hanya mendengar "hello world", karena melompat. Telepon 102
mendengar keduanya:

    -- Executing [4093@office:1] GotoIf("PJSIP/102-0000004e", "0?desk") in new stack
    -- Executing [4093@office:2] Playback("PJSIP/102-0000004e", "beep") in new stack
    -- Executing [4093@office:3] Playback("PJSIP/102-0000004e", "hello-world") in new stack
    -- Auto fallthrough, channel 'PJSIP/102-0000004e' status is 'UNKNOWN'

Label hanyalah sebuah nama. Label tidak menghentikan langkah-langkah di atasnya
untuk terus masuk ke sana. `Auto fallthrough` berarti: tidak ada langkah
berikutnya, jadi Asterisk mengakhiri panggilan. Panggilannya tetap berakhir,
tapi tulislah `Hangup()`. Pembaca berikutnya jadi tahu bahwa itu memang
maksudmu.

## Label yang tidak ada

4094 melompat ke `goodbye`, padahal labelnya bernama `bye`:

    -- Executing [4094@office:2] Goto("PJSIP/101-0000000a", "goodbye") in new stack
    NOTICE[...]: pbx.c: No such label 'goodbye' in extension '4094' in context 'office'
    WARNING[...]: pbx.c: Priority 'goodbye' must be a number > 0, or valid label
      == Spawn extension (office, 4094, 2) exited non-zero on 'PJSIP/101-0000000a'

Panggilannya terputus. `dialplan reload` tidak mengeluh, karena Asterisk baru
mencari label saat ada panggilan yang sampai di sana. Jadi setelah sebuah perubahan,
coba setiap cabang satu kali, bukan hanya yang kamu perkirakan.

## PR

::: homework
### Soal 1 — Sibuk, coba lagi

3095 membuat telepon 102 berdering. Kalau sibuk, 3095 mengucapkan
`pls-hold-while-try`, menunggu lima detik, lalu mencoba lagi, paling banyak
empat kali. `exercises/09/homework/09a-01-busy-retry.conf`.

### Soal 2 — Perulangan yang tidak pernah selesai

3096 seharusnya mengucapkan 1, 2, 3, dan goodbye. Ada dua kesalahan di dalamnya.
Tebak apa yang akan kamu dengar sebelum menelepon.
`exercises/09/homework/09a-02-fix-the-loop.conf`.

### Tantangan — Balikkan

Tulis `GotoIf` pertama dari 4093 supaya bunyi bip hanya diputar untuk telepon
101, tanpa menambah baris. Tabel dengan `?yes:no` membantu.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](09a-labels-and-loops-solutions.html).
