# 17. Trunk antara dua server

Perusahaan membuka kantor cabang dengan server Asterisk sendiri. Orang di kedua
tempat harus bisa saling menelepon dengan empat digit. Sambungan antara dua
sistem telepon disebut **trunk**. Setelah kamu bisa membuat trunk ke server
keduamu sendiri, trunk ke perusahaan telepon hanya tinggal satu langkah kecil.

## Server kedua

Buat salinan mesin virtualmu. Matikan, klik kanan di VirtualBox, lalu pilih
**Clone**. Pilih *Full clone* dan *Generate new MAC addresses for all network
adapters*. Jalankan **hanya hasil clone-nya** dan ubah:

```bash
sudo hostnamectl set-hostname branch
sudo nano /etc/netplan/50-office.yaml
```

Di file itu, ganti alamat 192.168.1.12 menjadi 192.168.1.22, simpan, lalu
restart:

```bash
sudo reboot
```

Lalu jalankan lagi yang pertama.

| | Kantor pusat | Cabang |
|---|---|---|
| Nama | `pbx` | `branch` |
| Alamat | 192.168.1.12 | 192.168.1.22 |
| Telepon | 101 sampai 104 | 201 |
| Extension | 5501 sampai 5504 | 5601 |

Extension adalah kunci untuk solusi yang sederhana: 55XX selalu kantor pusat
dan 56XX selalu cabang. Dari dua digit pertama, setiap server tahu ke mana
sebuah panggilan harus pergi.

## Trunk di pjsip.conf

Trunk adalah endpoint, sama seperti telepon, dengan satu perbedaan: sisi lain
punya alamat tetap dan tidak melakukan registrasi. Di server pusat,
`exercises/17/main/pjsip.d/branch.conf`:

```ini
[branch]
type=endpoint
context=from-branch
disallow=all
allow=g722,ulaw,alaw
direct_media=no
aors=branch

; Where to send calls: a fixed address instead of a registration.
[branch]
type=aor
contact=sip:192.168.1.22:5060
qualify_frequency=60

; Requests from this address belong to the endpoint "branch".
[branch]
type=identify
endpoint=branch
match=192.168.1.22
```

- **aor** punya `contact`. Telepon memberi tahu alamatnya ke Asterisk, di sini
  kamu yang menuliskannya.
- **identify** bekerja ke arah sebaliknya. Saat sebuah request datang dari
  192.168.1.22, request itu milik endpoint `branch`. Tanpa bagian ini, Asterisk
  tidak tahu siapa yang menelepon dan menolaknya.
- Tidak ada `auth`. Alamatnya adalah buktinya. Itu bisa diterima di dalam
  jaringanmu sendiri. Lewat internet, pakai VPN di antara kedua kantor, atau
  TLS dan password.
- `context=from-branch`: apa yang boleh dilakukan panggilan dari cabang di
  sini.

File untuk cabang, `exercises/17/branch/pjsip.d/main.conf`, adalah
kebalikannya: sebuah endpoint `main` dengan alamat 192.168.1.12.

## Trunk di dialplan

```ini
[to-branch]
exten = _56XX,1,NoOp(Call from ${CALLERID(num)} to the branch: ${EXTEN})
    same = n,Dial(PJSIP/${EXTEN}@branch,30)
    same = n,Hangup()

; Calls that arrive from the branch may only reach our phones.
[from-branch]
include = internal
```

`Dial(PJSIP/5601@branch)` berarti: hubungi 5601 melalui endpoint `branch`.
Bandingkan dengan `Dial(PJSIP/101)`, yang menghubungi endpoint itu sendiri.

`[from-branch]` hanya meng-include `internal`. Cabang bisa menghubungi telepon
kita dan tidak lebih dari itu. Yang terpenting, `to-branch` tidak di-include
di sana. Panggilan yang datang dari sebuah server tidak boleh kembali ke
server itu. Kalau kedua sisi mengizinkannya, panggilan ke nomor yang salah
bisa bolak-balik di antara kedua server sampai semua channel terpakai.

::: warn
Selalu beri trunk masuk context-nya sendiri. Kalau sebuah trunk mulai di
`[office]`, semua orang di sisi lain bisa melakukan semua yang bisa dilakukan
kantormu, termasuk panggilan yang memakan biaya.
:::

Context `to-branch` di-include di `[office]` dan `[store]`, di
`exercises/17/main/extensions.d/phones.conf`.

## Pasang

Di **server pusat**:

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/17/main/pjsip.d/*.conf /etc/asterisk/pjsip.d/
sudo install -o asterisk -g asterisk -m 640 exercises/17/main/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "core reload"
```

Di **server cabang**, hapus dulu file-file milik kantor pusat:

```bash
sudo sh -c 'rm /etc/asterisk/pjsip.d/*.conf /etc/asterisk/extensions.d/*.conf'
nano exercises/17/branch/pjsip.d/phones.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/17/branch/pjsip.d/*.conf /etc/asterisk/pjsip.d/
sudo install -o asterisk -g asterisk -m 640 exercises/17/branch/extensions.d/*.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "core restart now"
```

`pjsip.conf` dan `extensions.conf` sudah ikut dari hasil clone dan tidak perlu
diubah. Registrasikan salah satu perangkatmu sebagai 201 di 192.168.1.22.

Periksa di kedua sisi:

```bash
sudo asterisk -rx "pjsip show contacts"
```

Output:

      Contact:  branch/sip:192.168.1.22:5060       718788686f Avail         0.412

`Avail` berarti server yang lain menjawab.

## Lakukan panggilan

Dari 101, tekan 5601. Di server pusat:

    -- Executing [5601@office:1] NoOp("PJSIP/101-00000000", "Call from 5501 to the branch: 5601") in new stack
    -- Executing [5601@office:2] Dial("PJSIP/101-00000000", "PJSIP/5601@branch,30") in new stack
    -- Called PJSIP/5601@branch
    -- PJSIP/branch-00000001 answered PJSIP/101-00000000

Dari 201, tekan 5503. Di server pusat lagi:

    -- Executing [5503@from-branch:1] NoOp("PJSIP/branch-00000002", "Internal call from 5601 to 5503") in new stack

Panggilannya tiba di `from-branch`. Caller ID-nya 5601, jadi toko bisa
menelepon balik.

::: try-this
Nyalakan `pjsip set logger on` di kedua server dan lakukan panggilan dari 101
ke 5601. Berapa request `INVITE` yang dikirim seluruhnya, dan di antara siapa
saja? Telepon juga dihitung.
:::

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| Contact-nya `Unavail` | Alamatnya, `ping`, dan apakah Asterisk berjalan di sisi lain. |
| `No matching endpoint found` di sisi penerima | `match=` di `identify`. Lihat alamat di pesannya. |
| `extension not found in context 'from-main'` | Trunk-nya bekerja. Dialplan cabang tidak berisi nomor itu. |
| Panggilan hanya berhasil di satu arah | Setiap arah membutuhkan file-nya sendiri. Periksa sisi yang menerima. |

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [17a Satu panggilan, dua server](17a-one-call-two-servers.html)

## PR

::: homework
### Soal 1 — Lacak satu panggilan

Sebuah telepon di cabang menekan 5502. Tulis setiap context dan extension yang
dilewati panggilan itu, di kedua server, sampai teleponnya berdering.

### Soal 2 — Cabang kedua

Satu cabang lagi dibuka di 192.168.1.32 dengan extension 57XX. Tulis file-file
untuk server pusat.
`exercises/17/homework/01-second-branch.conf`.

### Tantangan — Cabang ke cabang

Cabang 1 (56XX) menekan 5701, sebuah telepon di cabang 2. Tidak ada trunk di
antara kedua cabang. Apa yang harus ditambahkan di server pusat supaya server
itu menghubungkan keduanya? Kenapa ini tidak menimbulkan loop?
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](17-trunk-between-two-servers-solutions.html).
