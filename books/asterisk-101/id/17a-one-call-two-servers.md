# 17a. Satu panggilan, dua server

Kalau sebuah panggilan melewati trunk, masing-masing server hanya tahu sebagian
ceritanya. Halaman ini mengikuti satu panggilan yang baik melalui keduanya, lalu
menunjukkan apa yang masih bisa dilihat kantor pusat kalau ada yang salah di cabang.

Rekamannya ada di `exercises/17/practice/17a-call-main.txt` dan
`exercises/17/practice/17a-call-branch.txt`. Keduanya menunjukkan panggilan yang
sama, dari 101 ke 5601, direkam di masing-masing server.

## Tiga panggilan yang terlihat seperti satu

Pakai `ladder.sh` dari [15a](15a-failed-calls.html) untuk file pertama:

```bash
bash exercises/15/ladder.sh exercises/17/practice/17a-call-main.txt
```

Output:

    192.168.1.101   --> server  INVITE 5601                 13634 INVITE
    192.168.1.101   <-- server  401 Unauthorized            13634 INVITE
    192.168.1.101   --> server  ACK 5601                    13634 ACK
    192.168.1.101   --> server  INVITE 5601                 13635 INVITE
    192.168.1.101   <-- server  100 Trying                  13635 INVITE
    192.168.1.22    <-- server  INVITE 5601                 13509 INVITE
    192.168.1.22    --> server  100 Trying                  13509 INVITE
    192.168.1.22    --> server  180 Ringing                 13509 INVITE
    192.168.1.101   <-- server  180 Ringing                 13635 INVITE
    192.168.1.22    --> server  200 OK                      13509 INVITE

Dan cabang, yang melihat bagian yang lain:

```bash
bash exercises/15/ladder.sh exercises/17/practice/17a-call-branch.txt
```

Output:

    192.168.1.12    --> server  INVITE 5601                 13509 INVITE
    192.168.1.12    <-- server  100 Trying                  13509 INVITE
    192.168.1.201   <-- server  INVITE 201                  31772 INVITE
    192.168.1.201   --> server  100 Trying                  31772 INVITE
    192.168.1.201   --> server  180 Ringing                 31772 INVITE
    192.168.1.12    <-- server  180 Ringing                 13509 INVITE

Ada tiga panggilan SIP yang terpisah, disebut **leg**:

| Leg | Dari | Ke | Password diminta? | Penelepon di `From` |
|---|---|---|---|---|
| 1 | telepon 101 | server pusat | ya, `401` | `101` |
| 2 | server pusat | server cabang | tidak, `identify` | `5501` |
| 3 | server cabang | telepon 201 | tidak | `5501` |

Setiap leg punya `Call-ID` sendiri. Telepon tidak pernah berbicara dengan cabang,
dan cabang tidak tahu bahwa ada telepon 101. Yang dilihatnya adalah panggilan dari
5501, yang datang dari 192.168.1.12.

Hanya leg 2 yang muncul di kedua rekaman. `Call-ID` dan nomor `CSeq`-nya, 13509,
sama di kedua sisi. Begini caranya menemukan satu panggilan di dua log:

1. Di server pusat, cari `INVITE` ke 192.168.1.22 dan salin `Call-ID`-nya.
2. Di cabang, cari `Call-ID` itu: `sudo grep -n "34c5b38c" /var/log/asterisk/full.log`.

Pesan SIP hanya ada di log selama `pjsip set logger on` aktif. Tanpa itu,
bandingkan waktunya. Untuk itu jam kedua server harus benar: jalankan
`timedatectl` di masing-masing dan cari `System clock synchronized: yes`.

## Nomornya berubah di perjalanan

| Tempat | Nomor yang dihubungi | Ditulis di mana |
|---|---|---|
| telepon 101 | 5601 | yang ditekan orangnya |
| leg 2 | 5601 | `Dial(PJSIP/${EXTEN}@branch)` |
| cabang, dialplan | 5601 | extension di `[from-main]` |
| leg 3 | 201 | `Dial(PJSIP/201)` |

Yang berjalan antara kedua server adalah **extension**, bukan akun. Kalau kamu
menulis `Dial(PJSIP/201@branch)` di server pusat, cabang mencari extension 201 di
`[from-main]` dan tidak menemukan apa-apa.

## Tujuh cara untuk gagal

Kami merusak sambungannya dengan tujuh cara dan setiap kali menghubungi 5601 dari
101. Inilah yang diketahui server pusat:

| Yang salah | Jawaban dari cabang | `DIALSTATUS` | `HANGUPCAUSE` |
|---|---|---|---|
| Teleponnya sibuk | `486 Busy Here` | `BUSY` | 17 |
| Orangnya menolak | `403 Forbidden` | `CHANUNAVAIL` | 21 |
| Tidak ada yang menjawab | `180`, lalu tidak ada apa-apa | `NOANSWER` | 0 |
| Teleponnya tidak registrasi | `404 Not Found` | `CHANUNAVAIL` | 3 |
| Extension-nya tidak ada | `404 Not Found` | `CHANUNAVAIL` | 1 |
| Server cabang baru saja mati | tidak ada sama sekali | `NOANSWER` | 0 |
| Server mati lebih dari satu menit lalu | `INVITE` tidak dikirim | `CHANUNAVAIL` | 3 |

Ada dua pasang yang mirip:

**Tidak registrasi atau tidak ada.** Cabang menjawab `404` di kedua kasus.
Penyebabnya berbeda, karena Asterisk menambahkan header yang dipahami oleh Asterisk
lain:

    Reason: Q.850;cause=3

Di tangga pesannya ada perbedaan kedua. Kalau extension-nya ada, cabang menjalankan
dialplan-nya dan lebih dulu menjawab `100 Trying`. Kalau tidak ada, `404` adalah
jawaban pertama dan satu-satunya.

**Tidak ada yang menjawab atau tidak ada server.** Selama menit pertama, Asterisk
belum tahu bahwa cabang sudah hilang. Ia mengulangi `INVITE` dan tidak mendapat
jawaban:

    192.168.1.22    <-- server  INVITE 5601                 3401 INVITE
    192.168.1.22    <-- server  INVITE 5601                 3401 INVITE
    192.168.1.22    <-- server  INVITE 5601                 3401 INVITE

`CSeq`-nya selalu sama, dan tidak ada `100 Trying`. Server yang hidup langsung
menjawab dengan `100 Trying`. `DIALSTATUS` berisi `NOANSWER` di kedua kasus,
seolah-olah orang di cabang sedang makan siang.

Setelah paling lama sekitar 60 detik, pemeriksaan dari `qualify_frequency=60`
menyadarinya. Sejak itu panggilan langsung gagal:

    Contact branch/sip:192.168.1.22:5060 is now Unreachable.

::: note
Header `Reason` berasal dari Asterisk. Sistem telepon lain di ujung sana mungkin
tidak mengirimnya. Kalau begitu, `404` memberimu penyebab 1 di kedua kasus.
:::

## Katakan apa yang salah

`exercises/17/practice/17a-trunk-answers.conf` mengubah tabel itu menjadi pesan.
Hubungi 417 dan extension-nya, jadi 4175601 menghubungi 5601:

```ini
[services]
exten = _41756XX,1,NoOp(Trunk to the branch: ${DEVICE_STATE(PJSIP/branch)})
    ; Ask first whether the other server answers at all.
    same = n,GotoIf($["${DEVICE_STATE(PJSIP/branch)}" = "UNAVAILABLE"]?down)
    same = n,Dial(PJSIP/${EXTEN:3}@branch,30)
    same = n,NoOp(${EXTEN:3}: ${DIALSTATUS} with cause ${HANGUPCAUSE})
    same = n,GotoIf($["${DIALSTATUS}" = "BUSY"]?busy)
    same = n,GotoIf($["${HANGUPCAUSE}" = "1"]?nonumber)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()
```

Label `busy`, `nonumber` dan `down` menyusul di file-nya. `DEVICE_STATE` memberi
keadaan sebuah endpoint tanpa menghubunginya. `UNAVAILABLE` berarti pemeriksaan
terakhir tidak mendapat jawaban. Dengan cabang dimatikan:

    -- Executing [4175601@office:1] NoOp("PJSIP/101-00000011", "Trunk to the branch: UNAVAILABLE") in new stack
    -- <PJSIP/101-00000011> Playing 'all-circuits-busy-now.gsm' (language 'en')

Dan dengan nomor yang tidak dimiliki cabang:

    -- Executing [4175602@office:4] NoOp("PJSIP/101-00000014", "5602: CHANUNAVAIL with cause 1") in new stack
    -- <PJSIP/101-00000014> Playing 'cannot-complete-as-dialed.gsm' (language 'en')

## `Avail` hanya satu arah

Ubah `match=` di cabang menjadi alamat yang salah, lalu restart. Di server pusat
semuanya terlihat sehat:

    Contact:  branch/sip:192.168.1.22:5060       718788686f Avail         1.098

Tapi setiap panggilan gagal. Tangga pesannya menunjukkan `401 Unauthorized`, dan
alasannya hanya ada di log **cabang**: `No matching endpoint found`.

`Avail` berarti server yang lain memberi jawaban atas `OPTIONS`. Penolakan juga
sebuah jawaban. Jadi `Avail` membuktikan jalannya ke sana, bukan izinnya. Uji trunk
dengan satu panggilan di setiap arah.

## Seperti apa rupa sebuah loop

Bab 17 memperingatkan tentang dua server yang saling mengirim nomor yang tidak
dikenal. Kami membuat kesalahan itu di jaringan percobaan: cabang mengirim kembali
semua 56XX, dan `[from-branch]` meng-include `to-branch`. Lalu 101 menghubungi 5699,
**satu kali**.

Server pusat menjalankan `Dial` 51 kali untuk satu panggilan ini, dalam beberapa
detik. Setelah itu port untuk suara, 10000 sampai 10200 dari Bab 16, habis:

    ERROR: res_rtp_asterisk.c: Oh dear... we couldn't allocate a port for RTP instance

Konfigurasi bawaan punya 10000 port, jadi di sana loop-nya akan berjalan jauh lebih
lama. Kalau port-nya habis, tidak ada orang lain yang bisa menelepon. Extension yang
sama berkali-kali di log, setiap kali dari `PJSIP/branch-...`, adalah tanda sebuah
loop.

SIP punya penghitung untuk mencegah loop, `Max-Forwards`. Di sini ia tidak membantu,
karena setiap server memulai leg baru dengan angka 70 yang baru. Hanya context yang
melindungimu.

::: try-this
Hubungi 5601 dari 101 dan temukan `Call-ID` leg 2 di kedua server. Lalu hubungi 5503
dari 201 dan gambar ketiga leg panggilan itu.
:::

## PR

::: homework
### Soal 1 — Hanya dari kantor pusat

`exercises/17/homework/17a-01-call-a.txt` dan
`exercises/17/homework/17a-01-call-b.txt` adalah dua panggilan gagal ke cabang,
direkam di server pusat. Apa yang salah di masing-masing, dan siapa yang harus
melakukan sesuatu?

### Soal 2 — Arah sebaliknya

Tulis pesan yang sama untuk cabang: 3175 dan sebuah extension menghubungi kantor
pusat. `exercises/17/homework/17a-02-from-branch.conf`.

### Tantangan — Menit pertama

Selama menit pertama setelah kerusakan, orang mendengar "tidak ada yang bisa
menerima". Temukan dua cara untuk memperpendek waktu ini, dan sebutkan satu
kekurangan dari masing-masing.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](17a-one-call-two-servers-solutions.html).
