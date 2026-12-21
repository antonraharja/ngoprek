# 26b. Anggota, istirahat dan queue yang penuh

Sebuah queue hanya sebaik daftar anggotanya. Pagi hari orang login, siang hari mereka
makan, dan sore hari ada yang lupa logout. Halaman ini memberi mereka nomor pendek untuk
semua itu, dan memberi penelepon jawaban yang masuk akal kalau tidak ada yang bisa
mengangkat telepon.

File-nya `exercises/26/practice/26b-queues.conf` dan
`exercises/26/practice/26b-members.conf`:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26b-queues.conf /etc/asterisk/
sudo install -o asterisk -g asterisk -m 640 exercises/26/practice/26b-members.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "queue reload all"
sudo asterisk -rx "dialplan reload"
```

`queues.conf` membutuhkan baris `#include "26?-queues.conf"` dari
[26a](26a-strategies-and-timing.html). Queue yang baru bernama `helpdesk`. Ia tidak punya
anggota tetap.

## Satu nomor untuk datang dan pergi

Bab 26 punya `*80` dan `*81`. Satu nomor lebih mudah diingat:

```ini
exten = *84,1,Answer()
    same = n,Wait(1)
    same = n,Set(ME=PJSIP/${CHANNEL(endpoint)})
    same = n,AddQueueMember(helpdesk,${ME},,,${CALLERID(name)})
    same = n,GotoIf($["${AQMSTATUS}" = "MEMBERALREADY"]?leave)
    same = n,Playback(agent-loginok)
    same = n,Hangup()
    same = n(leave),RemoveQueueMember(helpdesk,${ME})
    same = n,Playback(agent-loggedoff)
    same = n,Hangup()
```

`AddQueueMember` menyimpan hasilnya di `AQMSTATUS`. Kalau teleponnya sudah ada di queue,
nomor yang sama membuatnya logout. Argumen terakhir adalah sebuah nama. Dengan itu,
`queue show` dan log menulis `Store` sebagai ganti `PJSIP/103`.

## Istirahat dengan alasan

`*851` untuk kopi, `*852` makan siang, `*853` pekerjaan kertas, dan `*86` mengakhiri
istirahat:

```ini
exten = _*85[1-3],1,Answer()
    same = n,Wait(1)
    same = n,Set(REASON=${CUT(BREAKS,-,${EXTEN:3})})
    same = n,PauseQueueMember(,PJSIP/${CHANNEL(endpoint)},,${REASON})
    same = n,GotoIf($["${PQMSTATUS}" = "NOTFOUND"]?nobody)
    same = n,Playback(activated)
    same = n,Hangup()
```

`BREAKS` adalah variabel global dengan nilai `coffee-lunch-paperwork`.
`CUT(BREAKS,-,2)` membaginya di setiap `-` dan mengambil bagian kedua, `lunch`. `CUT`
meminta nama variabelnya, tanpa `${}`. Argumen pertama `PauseQueueMember`, yaitu
queue-nya, kosong. Artinya *semua* queue milik telepon ini. Orang yang sedang makan siang
tidak tersedia untuk queue mana pun.

    Store (PJSIP/103) (dynamic) (paused:lunch was 7 secs ago) (Not in use) ...

| | `*84`: logout | `*85`: istirahat |
|---|---|---|
| Telepon berdering untuk queue | tidak | tidak |
| Masih ada di daftar | tidak | ya, dengan alasannya |
| Arti | hari kerja selesai | segera kembali |

## Kapan penelepon boleh menunggu?

`joinempty` menentukan siapa yang boleh masuk, dan `leavewhenempty` siapa yang harus
keluar. Apa arti *kosong*? Kami menghubungi queue dengan satu anggota dalam empat
keadaan:

| Satu-satunya anggota | `yes` | `no` | `strict` |
|---|---|---|---|
| bebas | menunggu | menunggu | menunggu |
| sedang dalam panggilan | menunggu | menunggu | menunggu |
| dijeda | menunggu | ditolak | ditolak |
| teleponnya mati | menunggu | **menunggu** | ditolak |

`no` tidak cukup. Kalau semua telepon dimatikan di malam hari dan tidak ada yang logout,
penelepon menunggu sampai waktunya habis. `helpdesk` memakai `strict` untuk kedua
pengaturan. Dengan itu, lupa logout tidak merugikan siapa pun.

`leavewhenempty` diperiksa di antara dua percobaan. Saat kedua anggota beristirahat di
tengah sebuah panggilan, telepon yang sedang berdering berdering sampai selesai, lalu
penelepon keluar dengan `LEAVEEMPTY`.

## Jawaban untuk setiap akhir

```ini
exten = 4269,1,Answer()
    same = n,Set(WHO=${CALLERID(num)})
    same = n,Queue(helpdesk,,,,180)
    same = n,Log(NOTICE,Queue helpdesk ended for ${WHO}: ${QUEUESTATUS})
    same = n,GotoIf($["${QUEUESTATUS}" = "FULL"]?full)
    same = n,GotoIf($["${QUEUESTATUS}" = "TIMEOUT"]?timeout)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
    same = n(full),Playback(please-try-call-later)
    same = n,Hangup()
    same = n(timeout),Playback(vm-nobodyavail)
    same = n,Goto(helpdesk-keys,1,1)
```

Baris dengan `Log` hanya berjalan kalau tidak ada yang berbicara dengan penelepon. Jadi
`messages.log` menjadi daftar semua orang yang tidak terlayani:

```bash
sudo grep "Queue helpdesk ended" /var/log/asterisk/messages.log
```

Output:

    ... NOTICE[3797][C-0000001b] Ext. 4269: Queue helpdesk ended for 5501: JOINEMPTY
    ... NOTICE[4093][C-0000002c] Ext. 4269: Queue helpdesk ended for 5501: LEAVEEMPTY

Suaranya berasal dari paket. Untuk pelanggan, rekam suaramu sendiri (Bab 22) yang
menjelaskan apa yang harus mereka lakukan berikutnya.

## "Tolong telepon saya kembali"

Tidak ada yang suka menunggu. Pengaturan `context=helpdesk-keys` di queue mengizinkan
tombol: kalau penelepon yang menunggu menekan salah satunya, Asterisk mencarinya di
context ini.

```ini
[helpdesk-keys]
exten = 1,1,Set(DB(callback/${STRFTIME(,,%Y%m%d-%H%M%S)})=${CALLERID(num)})
    same = n,Log(NOTICE,${CALLERID(num)} asks to be called back)
    same = n,Playback(auth-thankyou&vm-goodbye)
    same = n,Hangup()
exten = 0,1,Goto(internal,5501,1)
```

1 menyimpan nomornya dengan waktu sebagai key, 0 menuju meja depan.

```bash
sudo asterisk -rx "database show callback"
```

Output:

    /callback/20261212-152730                         : 5501

Ada dua syarat: penelepon harus tahu tentang tombolnya, jadi sebutkan di
`periodic-announce`. Dan seseorang harus membaca daftarnya dan menghapus yang sudah
selesai, dengan `database del callback` dan key-nya.

## Buku harian queue

Asterisk menulis setiap kejadian dari setiap queue ke `/var/log/asterisk/queue_log`:

    1797132994|1797132994.401|helpdesk|NONE|ENTERQUEUE||084000000001|1
    1797132998|1797132994.401|helpdesk|Store|CONNECT|4|1797132994.402|4
    1797133029|1797132994.401|helpdesk|Store|COMPLETEAGENT|4|31|1

Kolomnya: waktu, nomor panggilan, queue, anggota, kejadian, dan rincian. Waktunya
menghitung detik sejak 1970. `date -d @1797132994` menerjemahkannya.

| Kejadian | Rincian |
|---|---|
| `ENTERQUEUE` | (kosong), penelepon, posisi |
| `CONNECT` | detik menunggu, channel, detik berdering |
| `COMPLETEAGENT`, `COMPLETECALLER` | detik menunggu, detik berbicara, posisi di awal. Namanya menyebut siapa yang menutup telepon. |
| `RINGNOANSWER` | milidetik berdering |
| `RINGCANCELED` | milidetik berdering, sampai penelepon pergi |
| `ABANDON` | posisi, posisi di awal, detik menunggu. Penelepon menutup telepon. |
| `EXITWITHKEY`, `EXITWITHTIMEOUT`, `EXITEMPTY` | sebuah tombol, terlalu lama, tidak ada yang tersisa |
| `PAUSE`, `UNPAUSE` | alasannya |

Di sini, 084000000001 menunggu empat detik dan berbicara dengan toko selama 31 detik.
Semua yang berasal dari satu penelepon punya kolom kedua yang sama:

```bash
sudo grep 1797132994.401 /var/log/asterisk/queue_log
```

Hitung yang ingin kamu ketahui:

```bash
sudo grep "|helpdesk|" /var/log/asterisk/queue_log | grep -c "|ABANDON|"
sudo grep "|RINGNOANSWER|" /var/log/asterisk/queue_log | cut -d'|' -f4 | sort | uniq -c
```

Perintah kedua menunjukkan siapa yang membiarkan teleponnya berdering, dan seberapa
sering. Cari alasannya dulu sebelum mencari siapa yang salah.

::: try-this
Login dengan 102 dan 103. Hubungi 4269 dari 101, dan mulai istirahat di 102 dan 103
selama 101 menunggu. Apa yang didengar penelepon, dan kapan? Temukan panggilannya di
`queue_log`.
:::

## PR

::: homework
### Soal 1 — Baca buku hariannya

`exercises/26/homework/26b-01-queue-log.txt` adalah log dari waktu kurang dari dua menit.
Ada berapa penelepon, dan apa yang terjadi pada masing-masing? Siapa yang ada di meja?

### Soal 2 — Ketua tim

3266 menyebutkan tiga angka: berapa anggota yang login ke `helpdesk`, berapa yang bebas,
dan berapa penelepon yang menunggu. Ia juga menulisnya ke log. Lihat `QUEUE_MEMBER` dan
`QUEUE_WAITING_COUNT` dengan `core show function`.
`exercises/26/homework/26b-02-team-leader.conf`.

### Tantangan — Lampu dimatikan

3267 mengeluarkan semua anggota `helpdesk`, siapa pun mereka. `QUEUE_MEMBER_LIST`
memberikan nama-namanya, dengan koma di antaranya. `SHIFT` mengambil yang pertama dari
daftar seperti itu.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](26b-members-and-full-queues-solutions.html).
