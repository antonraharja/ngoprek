# 15a. Panggilan gagal, pesan demi pesan

Bab 15 membaca sebuah panggilan yang berhasil. Panggilan yang gagal lebih pendek,
dan setiap jenisnya punya bentuk sendiri. Halaman ini menunjukkan enam di
antaranya, supaya kamu langsung mengenali yang berikutnya.

Rekamannya ada di `exercises/15/practice/`. Telepon 101 beralamat 192.168.1.101,
dan telepon 104, yang dihubungi, beralamat 192.168.1.104.

## Satu baris untuk setiap pesan

Log SIP dari panggilan pendek berisi 200 baris. `exercises/15/ladder.sh`
menyimpan baris pertama setiap pesan, arahnya, dan `CSeq`:

```bash
bash exercises/15/ladder.sh exercises/15/practice/15a-not-found.txt
```

Output:

    192.168.1.101   --> server  INVITE *725505              17568 INVITE
    192.168.1.101   <-- server  401 Unauthorized            17568 INVITE
    192.168.1.101   --> server  ACK *725505                 17568 ACK
    192.168.1.101   --> server  INVITE *725505              17569 INVITE
    192.168.1.101   <-- server  404 Not Found               17569 INVITE
    192.168.1.101   --> server  ACK *725505                 17569 ACK

Nomor di akhir memberitahumu sebuah jawaban milik pertanyaan yang mana. Empat
baris pertama ada di setiap panggilan: telepon bertanya, diminta membuktikan siapa
dirinya, lalu bertanya lagi. Di bawah ini baris-baris itu dihilangkan.

**Not found.** `404` datang dari server, dan hanya satu telepon yang muncul. Leg
kedua tidak pernah dimulai. Nomornya tidak ada di context penelepon.

## Sibuk

    192.168.1.101   <-- server  100 Trying                  14893 INVITE
    192.168.1.104   <-- server  INVITE 104                  6382 INVITE
    192.168.1.104   --> server  486 Busy Here               6382 INVITE
    192.168.1.104   <-- server  ACK 104                     6382 ACK
    192.168.1.101   <-- server  486 Busy Here               14893 INVITE
    192.168.1.101   --> server  ACK 5504                    14893 ACK

Sekarang ada dua leg, dengan dua alamat dan dua nomor. Telepon mengatakan `486`
ke server, dan server mengatakan `486` ke penelepon. Kelihatannya server
meneruskan jawaban itu. Bukan begitu: dialplan menjalankan `Busy(10)`, dan `Busy`
mengirim `486`. Dengan dialplan lain, penelepon akan mendapat sesuatu yang lain.

## Ditolak

    192.168.1.104   --> server  180 Ringing                 18456 INVITE
    192.168.1.101   <-- server  180 Ringing                 25918 INVITE
    192.168.1.104   --> server  603 Decline                 18456 INVITE
    192.168.1.104   <-- server  ACK 104                     18456 ACK
    192.168.1.101   <-- server  200 OK                      25918 INVITE
    192.168.1.101   --> server  ACK                         25918 ACK
    192.168.1.101   <-- server  BYE 101                     1173 BYE

Teleponnya berdering, dan seseorang menekan tombol merah. Lihat apa yang didapat
penelepon: `200 OK`. Bagi telepon penelepon, panggilan ini *dijawab*, dan
layarnya menghitung detik. Itu dilakukan `Playback(vm-nobodyavail)`, karena
`Playback` menjawab panggilan sebelum memutar suara.

::: warn
`200 OK` di leg pertama tidak berarti ada orang yang menjawab. Selalu lihat leg
kedua. Kalau penelepon membayar panggilannya, pesan seperti "tidak ada orang" juga
memakan biaya.
:::

## Penelepon menyerah

    192.168.1.104   --> server  180 Ringing                 32462 INVITE
    192.168.1.101   <-- server  180 Ringing                 31555 INVITE
    192.168.1.101   --> server  CANCEL 5504                 31555 CANCEL
    192.168.1.101   <-- server  200 OK                      31555 CANCEL
    192.168.1.101   <-- server  487 Request Terminated      31555 INVITE
    192.168.1.104   <-- server  CANCEL 104                  32462 CANCEL
    192.168.1.104   --> server  200 OK                      32462 CANCEL
    192.168.1.104   --> server  487 Request Terminated      32462 INVITE

`CANCEL` menghentikan panggilan yang belum dijawab. Pesan ini mendapat *dua*
jawaban: `200 OK` berarti "CANCEL-nya saya mengerti", dan `487` menutup
`INVITE`-nya sendiri. Nomor di akhir menunjukkan mana yang mana. Lalu hal yang
sama terjadi di leg kedua.

`BYE` mengakhiri panggilan yang sudah dijawab, `CANCEL` mengakhiri panggilan yang
masih berdering.

## Tidak ada jawaban sama sekali

    192.168.1.104   <-- server  INVITE 104                  21571 INVITE
    192.168.1.104   <-- server  INVITE 104                  21571 INVITE
    192.168.1.104   <-- server  INVITE 104                  21571 INVITE
    192.168.1.104   <-- server  INVITE 104                  21571 INVITE

Nomor yang sama empat kali: ini satu request yang dikirim berulang-ulang. UDP
tidak menjanjikan sebuah paket sampai, jadi SIP mengulanginya, dengan jeda yang
makin panjang, sampai ada yang kembali. Tidak ada yang kembali.

Telepon itu baru saja kehilangan listrik atau jaringannya. Server masih menyimpan
alamatnya, karena registrasinya belum habis masa berlakunya. Penelepon tidak
pernah mendapat `180 Ringing` dan tidak mendengar apa-apa. Setelah 20 detik,
`Dial` berhenti.

Di log, panggilan ini terlihat hampir sama dengan panggilan yang tidak diangkat
siapa pun. Hanya baris `is ringing` yang tidak ada.

## Dikirim ke tempat lain

Di rekaman terakhir, 5502 menghubungi 5504. Penerusan menyala, bukan dengan `*72`
tapi di menu teleponnya sendiri:

    192.168.1.104   <-- server  INVITE 104                  10124 INVITE
    192.168.1.104   --> server  302 Moved Temporarily       10124 INVITE
    192.168.1.101   <-- server  181 Call Is Being Forwarded 20574 INVITE
    192.168.1.101   <-- server  INVITE 101                  30919 INVITE

`302` punya header `Contact` berisi tujuan yang baru, 5501. Di console:

    -- Now forwarding PJSIP/102-00000000 to 'Local/5501@warehouse' (thanks to PJSIP/104-00000001)

Asterisk mencari nomor yang baru di `warehouse`, context milik telepon yang
meneruskan. Jadi 104 hanya bisa meneruskan ke nomor yang boleh dihubunginya
sendiri. Gudang tidak bisa mengirim panggilan ke nomor mahal di luar. Tapi
database tidak tahu apa-apa tentang penerusan ini: `database show forward`
kosong. Kalau panggilan pergi ke tempat yang aneh dan database-nya kosong, periksa
teleponnya.

## Dari jawaban ke `DIALSTATUS`

Dialplan tidak melihat SIP. `Dial` menerjemahkan jawaban telepon:

| Telepon menjawab | `DIALSTATUS` | Di log |
|---|---|---|
| `486 Busy Here`, `600 Busy Everywhere` | `BUSY` | `1:1/0/0` |
| `480 Temporarily Unavailable` | `NOANSWER` | `1:0/0/0` |
| `403`, `404`, `408`, `488`, `500`, `603` | `CHANUNAVAIL` | `1:0/0/1` |
| `503 Service Unavailable` | `CONGESTION` | `1:0/1/0` |
| tidak ada, sampai waktunya habis | `NOANSWER` | `Nobody picked up` |

Enam jawaban yang berbeda menjadi `CHANUNAVAIL`. Dialplan tidak bisa
membedakannya dari nilai ini, dan kamu juga tidak. Itulah saatnya menyalakan log
SIP.

Angka yang tepat ada di variabel lain, `HANGUPCAUSE`: 17 untuk sibuk, 21 untuk
ditolak, 1 untuk `404`, 58 untuk `488`. Tambahkan satu baris setelah `Dial` untuk
melihatnya:

    same = n,NoOp(${DIALSTATUS} with cause ${HANGUPCAUSE})

## Panggilanmu sendiri

Selama log SIP menyala, pesan-pesannya juga masuk ke `full.log` dari Bab 14, dan
skripnya bisa membacanya di sana:

```bash
sudo asterisk -rx "pjsip set logger on"
```

Output:

    (make the call)

```bash
sudo asterisk -rx "pjsip set logger off"
sudo bash exercises/15/ladder.sh /var/log/asterisk/full.log | tail -n 20
```

::: try-this
Hubungi telepon keduamu dan tolak panggilannya di sana. Nomor apa yang
dikirimnya, 486 atau 603? Lalu nyalakan "do not disturb" dan hubungi lagi. Setiap
telepon berbeda dalam hal ini, dan sekarang kamu tahu kenapa penelepon tidak
selalu mendengar hal yang sama.
:::

## PR

::: homework
### Soal 1 — Apa yang dikatakan telepon?

Buat ladder dari `exercises/15/homework/15a-01-call.txt`. Apa jawaban telepon 104?
Apakah teleponnya berdering? `DIALSTATUS` apa yang didapat dialplan, dan apa yang
didengar penelepon dengan dialplan dari Bab 13?

### Soal 2 — Sebuah penolakan

`exercises/15/homework/15a-02-call.txt`. Kenapa panggilan ini gagal? Baris mana di
file yang membuktikannya? Siapa yang harus mengubah sesuatu?

### Tantangan — Sebutkan alasannya

Tulis sebuah extension 3155 yang menghubungi 102 lalu mengucapkan sesuatu yang
berbeda untuk "ditolak" dan untuk "tidak terhubung". `DIALSTATUS`-nya sama untuk
keduanya. Pakai `HANGUPCAUSE`.
`exercises/15/homework/15a-03-say-the-reason.conf`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](15a-failed-calls-solutions.html).
