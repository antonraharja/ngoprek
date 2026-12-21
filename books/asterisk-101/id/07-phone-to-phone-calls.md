# 07. Panggilan antartelepon

Satu telepon sudah bisa berbicara dengan server. Sekarang beberapa telepon
saling berbicara. Kamu juga mengenal gagasan yang menjadi dasar sisa buku ini:
sebuah telepon hanya bisa menghubungi nomor yang ada di dalam context-nya.

## Tiga akun

`exercises/07/pjsip.conf` berisi akun dari Bab 6 dan dua akun lagi:

| Akun | Nama | Context |
|---|---|---|
| 101 | Front Desk | `office` |
| 102 | Office Two | `office` |
| 103 | Store | `store` |

Masing-masing terdiri dari tiga bagian yang sama. Pengulangannya banyak. Bab 11
menghilangkannya.

## Dialplan-nya

`exercises/07/extensions.conf` berisi dua context:

```ini
; Phones in the office can call every phone, and the test number 1000.
[office]
exten = 1000,1,Answer()
    same = n,Wait(1)
    same = n,Playback(hello-world)
    same = n,Hangup()

exten = 101,1,Dial(PJSIP/101,20)
    same = n,Hangup()

exten = 102,1,Dial(PJSIP/102,20)
    same = n,Hangup()

exten = 103,1,Dial(PJSIP/103,20)
    same = n,Hangup()

; The store phone can only call the front desk.
[store]
exten = 101,1,Dial(PJSIP/101,20)
    same = n,Hangup()
```

`Dial(PJSIP/102,20)` mengerjakan tugas utama sebuah sistem telepon: memanggil
endpoint 102, menunggu jawaban sampai 20 detik, dan menghubungkan kedua leg.
`PJSIP` adalah nama driver-nya.

Telepon 101 dan 102 mulai di `[office]` dan menemukan empat extension di sana.
Telepon 103 mulai di `[store]` dan menemukan satu. Bagi toko, 102 tidak ada.

## Coba

Isi password-mu sendiri, pasang file-filenya, lalu reload:

```bash
nano exercises/07/pjsip.conf
```

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/07/*.conf /etc/asterisk/
sudo asterisk -rx "pjsip reload"
sudo asterisk -rx "dialplan reload"
```

Sambungkan perangkat kedua sebagai 102, misalnya aplikasi di ponselmu kalau 101
adalah program di komputermu. Buka console, lalu hubungi 102 dari 101:

    -- Executing [102@office:1] Dial("PJSIP/101-00000000", "PJSIP/102,20") in new stack
    -- Called PJSIP/102
    -- PJSIP/102-00000001 is ringing
    -- PJSIP/102-00000001 answered PJSIP/101-00000000
    -- Channel PJSIP/102-00000001 joined 'simple_bridge' basic-bridge <1084328e-...>
    -- Channel PJSIP/101-00000000 joined 'simple_bridge' basic-bridge <1084328e-...>

Ada dua channel, satu untuk setiap leg. Saat 102 menjawab, keduanya bergabung
ke sebuah **bridge**, yaitu hal yang membuat mereka bisa saling mendengar. Sisa
nama panjang di dalam kurung sudut adalah tanda pengenal acak.

::: note
Kalau kamu hanya punya dua perangkat, ganti akun salah satunya saat kamu
membutuhkan 103. Hapus akun di telepon itu dan masukkan akun yang lain.
:::

## Panggilan yang ditolak

Sambungkan sebuah telepon sebagai 103 dan tekan 102:

    NOTICE: ... 103: Call (UDP:192.168.1.101:5060) to extension '102' rejected
    because extension not found in context 'store'.

Tidak ada baris yang dimulai dengan `Executing`. Memang tidak ada yang bisa
dijalankan. Begitulah cara kerja izin di Asterisk: tidak ada daftar nomor
terlarang, hanya ada context yang berisi sebuah nomor atau tidak.

::: try-this
Lakukan panggilan dari 103 ke 101, lalu dari 101 ke 103. Mana dari keduanya
yang tidak lagi berfungsi kalau kamu menghapus context `[store]`? Coba.
:::

## Yang tidak ditentukan oleh context

Context sebuah telepon menentukan nomor apa yang bisa **dihubungi** telepon
itu. Context tidak menentukan siapa yang bisa menghubungi telepon itu. 103
berada di `store`, tapi kantor bisa meneleponnya, karena `[office]` berisi
baris untuk 103.

Ingat arahnya:

```flowchart
N a oval 0 0 Telepon 103|menekan 101
N b action 0 1 context 103|[store]
N c decision 0 2 101 ada di|[store]?
N d action 0 3 Dial(PJSIP/101)
N e oval 1 2 ditolak
E a b route=down
E b c route=down
E c d label=ya
E c e label=tidak
```

## Dijawab, sibuk, tidak dijawab

Coba tiga panggilan dari 101 ke 102 dan perhatikan console:

- Tolak panggilan di 102: `Everyone is busy/congested at this time`.
- Biarkan berdering: setelah 20 detik, `Nobody picked up in 20000 ms`.
- Matikan aplikasi di 102 dan tunggu dua menit: Asterisk bahkan tidak
  mencoba. Asterisk tidak punya alamat untuk 102.

Dalam ketiga kasus itu, penelepon hanya mendengar panggilannya berakhir. Bab 9
memberi mereka penjelasan.

## Lebih lanjut tentang bab ini

Satu halaman melihat `Dial` lebih dekat: beberapa telepon berurutan, batas waktu, dan
kesalahan yang sering terjadi:

- [07a Dial secara rinci](07a-dial-in-detail.html)

## PR

::: homework
### Soal 1 — Telepon keempat

Tambahkan akun 104, bernama "Warehouse", di context `warehouse`. Mulai dari
`exercises/07/homework/01-phone-104.conf`.

### Soal 2 — Siapa yang boleh menelepon gudang?

Ubah dialplan-nya:

- Kantor bisa menelepon 104.
- Toko bisa menelepon 104 dan juga 101.
- Gudang bisa menelepon 101 dan 103, tidak ada yang lain.

Mulai dari `exercises/07/homework/02-warehouse-calls.conf`.

### Tantangan — Uji setiap pasangan

Gambar sebuah tabel dengan keempat telepon sebagai baris (siapa yang menelepon)
dan sebagai kolom (siapa yang ditelepon). Isi apa yang seharusnya berhasil.
Lalu cari tahu jawaban setiap sel tanpa melakukan satu panggilan pun.
Perintahnya adalah `dialplan show 102@store`.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](07-phone-to-phone-calls-solutions.html).
