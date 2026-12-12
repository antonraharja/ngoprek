# 20. Telepon dan saluran analog dengan DAHDI

Tidak semua gedung hanya punya telepon SIP. Mungkin ada mesin faks, telepon
analog lama, atau saluran tembaga dari perusahaan telepon. Sebuah kartu dengan
soket telepon menghubungkan semua itu ke server. Driver untuk kartu seperti ini
disebut **DAHDI** (Digium Asterisk Hardware Device Interface).

Baca bab ini kalau kamu punya kartu seperti itu. Kalau tidak, langsung saja ke
[proyek Bagian 5](project-04-two-offices.html). Tidak ada bab setelah ini yang
bergantung padanya.

::: note
Konfigurasi di bab ini tidak diuji dengan kartu sungguhan. Paket software-nya
diinstal dan driver-nya di-build di Ubuntu 26.04. Output `dahdi_hardware` dan
`dahdi_cfg` tergantung kartumu, jadi di sini output itu dijelaskan, bukan
ditampilkan.
:::

## Apakah kamu butuh kartu?

| Kamu punya | Solusi yang lebih sederhana |
|---|---|
| Dua telepon analog atau satu faks | **ATA**, kotak kecil dengan soket jaringan dan soket telepon. Alat ini registrasi seperti telepon SIP. |
| Satu saluran analog | Gateway FXO, kotak sejenis untuk arah sebaliknya. |
| Saluran digital dengan 30 channel (E1) | Kartu, atau gateway. |

ATA atau gateway bisa dipakai dengan mesin virtual dan tidak membutuhkan
driver. Kartu membutuhkan server fisik dengan slot kosong. VirtualBox tidak
bisa meneruskan kartu seperti itu ke mesin virtual. Untuk instalasi baru,
sebaiknya pilih kotaknya. Bab ini untuk kartu yang sudah ada.

## FXS dan FXO

Saluran analog punya dua ujung yang tidak sama:

- Ujung yang memberi daya dan membuat telepon berdering adalah **FXS**
  (*station*). Telepon dicolokkan ke soket FXS.
- Ujung yang menerima dering adalah **FXO** (*office*). Saluran dari perusahaan
  telepon dicolokkan ke soket FXO.

```flowchart
N a oval 0 0 Telepon analog
N b action 0 1 Port FXS
N c action 0 2 Asterisk
N d action 0 3 Port FXO
N e oval 0 4 Saluran dari|perusahaan telepon
E a b route=down
E b c route=down
E c d route=down
E d e route=down
```

::: warn
Jangan pernah mencolokkan saluran dari perusahaan telepon atau soket dinding ke
port FXS. Kedua sisi memberi daya, dan kartunya bisa rusak.
:::

Konfigurasinya memakai nama-nama ini secara terbalik: port untuk telepon
memakai **signalling** `fxo`, karena port itu harus berbicara dengan perangkat
yang berperilaku seperti FXO. Kalau jenis port-nya FXS, tulis `fxo_ks`. Kalau
FXO, tulis `fxs_ks`.

## Instal

    $ sudo apt install dahdi dahdi-dkms asterisk-dahdi linux-headers-generic

- `dahdi-dkms` mem-build driver kernel di server-mu. Driver itu di-build lagi
  setelah setiap pembaruan kernel, karena itu header kernel dibutuhkan.
- `dahdi` berisi alat-alatnya.
- `asterisk-dahdi` menghubungkan keduanya ke Asterisk.

Beberapa kartu juga membutuhkan `dahdi-firmware-nonfree`. Kalau sebuah module
mengeluh soal firmware yang tidak ada, instal paket itu.

Cari kartunya:

    $ sudo dahdi_hardware

Perintah ini mencetak satu baris per kartu, dengan nama driver-nya. Kalau tidak
mencetak apa-apa, kartunya tidak dikenali: periksa apakah kartunya terpasang
dengan benar di slot, dan cari namanya di daftar hardware yang didukung.

## Atur driver

Driver-nya harus sudah dimuat. Restart server sekali setelah instalasi, atau
muat driver yang disebut `dahdi_hardware` dengan `sudo modprobe`. Lalu:

    $ sudo dahdi_genconf
    $ sudo dahdi_cfg -vv

`dahdi_genconf` memeriksa hardware dan menulis dua file:
`/etc/dahdi/system.conf` untuk driver dan
`/etc/asterisk/dahdi-channels.conf` untuk Asterisk. `dahdi_cfg` menerapkan file
pertama dan menampilkan daftar channel-nya.

Setiap negara punya nada pilih dan nada sibuknya sendiri. `dahdi_genconf` sudah
menulis dua baris tentang ini di akhir `/etc/dahdi/system.conf`:

    loadzone = us
    defaultzone = us

Ganti `us` dengan negaramu dan jalankan `dahdi_cfg` lagi. DAHDI tidak mengenal
semua negara. Indonesia (`id`) tidak ada. Pilih yang nada sibuknya mirip,
misalnya coba `sg` atau `my`, dan uji apakah `busydetect` di bawah mengenali
akhir sebuah panggilan.

## Atur Asterisk

`exercises/20/chan_dahdi.conf` meng-include file yang dihasilkan tadi:

```ini
[trunkgroups]

[channels]
usecallerid=yes
hidecallerid=no
echocancel=yes
echocancelwhenbridged=no

; Analog lines do not say "the caller hung up". Listen for the busy tone.
busydetect=yes
busycount=6

; The file that dahdi_genconf writes.
#include dahdi-channels.conf
```

Saluran analog tidak memberi tahu bahwa sisi lain sudah menutup telepon.
Saluran itu hanya memutar nada sibuk. `busydetect` mendengarkan nada itu.
Tanpanya, sebuah saluran bisa tetap terpakai berjam-jam setelah panggilan
berakhir.

Seperti inilah kira-kira isi file yang dihasilkan untuk kartu dengan dua
telepon dan dua saluran, setelah kamu mengubah `context`, `callerid` dan
`group`:

```ini
; Port 1: an analog phone. A port for a phone uses fxo signalling.
signalling=fxo_ks
callerid="Analog Phone 1" <5511>
context=office
channel => 1

; Port 2: another analog phone.
signalling=fxo_ks
callerid="Analog Phone 2" <5512>
context=office
channel => 2

; Ports 3 and 4: lines from the phone company. They use fxs signalling.
signalling=fxs_ks
callerid=asreceived
group=0
context=from-pstn
channel => 3-4
```

`channel => 1` memakai semua pengaturan yang ditulis **di atasnya**. Di file
ini, urutan itu penting. `group=0` memasukkan kedua saluran ke satu grup,
supaya sebuah panggilan memakai saluran yang kosong.

Restart Asterisk dan lihat:

    $ sudo install -o asterisk -g asterisk -m 640 exercises/20/chan_dahdi.conf /etc/asterisk/
    $ sudo chown asterisk:asterisk /etc/asterisk/dahdi-channels.conf
    $ sudo asterisk -rx "core restart now"
    $ sudo asterisk -rx "dahdi show channels"

## Dialplan

```ini
[internal]
exten = _551[12],1,NoOp(Internal call from ${CALLERID(num)} to ${EXTEN})
    same = n,Dial(DAHDI/$[${EXTEN} - 5510],20)
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

; An analog line does not say which number was dialled, so every call arrives
; at the extension s.
[from-pstn]
exten = s,1,NoOp(Call from the phone line, caller ${CALLERID(num)})
    same = n,Goto(internal,5500,1)

; Local numbers through the first free line of group 0.
; Use this context instead of [out-local] from Chapter 19.
[out-local-dahdi]
exten = _9NXXXXX.,1,NoOp(Local call from ${CALLERID(num)} to ${EXTEN:1})
    same = n,Dial(DAHDI/g0/${EXTEN:1},60)
    same = n,Playback(all-circuits-busy-now)
    same = n,Hangup()
```

- `Dial(DAHDI/1,20)` membunyikan telepon di port 1. 5511 dikurangi 5510
  hasilnya 1.
- `DAHDI/g0/number` mengambil saluran kosong pertama dari grup 0 dan
  menghubungi nomornya di sana. `G0` mencari dari saluran terakhir ke yang
  pertama.
- Panggilan dari saluran analog tiba di extension `s`. Perusahaan telepon tidak
  memberi tahu nomor mana yang dihubungi, karena nomornya hanya satu.

Untuk memakai saluran itu sebagai pengganti provider SIP untuk panggilan lokal,
ganti `out-local` dengan `out-local-dahdi` di `phones.conf`. Saluran tembaga
juga pilihan yang baik untuk panggilan darurat. Saluran itu biasanya tetap
berfungsi saat internet mati.

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| `dahdi_hardware` tidak menampilkan apa-apa | Slotnya, dan `sudo dmesg` untuk pesan tentang kartu itu. |
| `dahdi_cfg` melaporkan error untuk sebuah channel | `fxs` dan `fxo` tertukar di `system.conf`. |
| Module tidak dimuat setelah pembaruan kernel | `sudo dkms status`, dan apakah header untuk kernel yang baru sudah terinstal. |
| Kamu mendengar suaramu sendiri | Gema. Peredam gema diatur di `system.conf`, misalnya `echocanceller=mg2,3-4`. |
| Saluran tetap sibuk setelah panggilan | `busydetect`, dan `defaultzone` untuk nada di negaramu. |
| Asterisk tidak mengenal `DAHDI` | `module show like dahdi`. Apakah `asterisk-dahdi` sudah terinstal? |

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Apa dicolokkan ke mana?

Gambar sebuah kartu dengan empat port dan tulis FXS atau FXO di samping
masing-masing: satu mesin faks, satu telepon analog di gudang, dua saluran dari
perusahaan telepon. Tambahkan signalling yang harus ditulis di file.

### Soal 2 — Dua jalan ke luar

Tulis `[dial-out]` dari Bab 19 supaya panggilan lokal memakai `DAHDI/g0` dulu,
dan provider SIP kalau semua saluran sibuk. Nilai `DIALSTATUS` mana yang kamu
perkirakan saat tidak ada saluran yang kosong?

### Tantangan — Tanpa kartu

Cari harga dan manual sebuah ATA dengan dua soket. Tulis akun yang
dibutuhkannya di `pjsip.d/phones.conf`. Apa bedanya dengan akun untuk
softphone?
:::

Lanjutkan ke [proyek Bagian 5](project-04-two-offices.html).
