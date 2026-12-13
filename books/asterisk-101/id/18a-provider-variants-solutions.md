# 18a. Tidak ada dua provider yang sama — Solusi PR

Coba dulu setiap soal sendiri. Untuk setiap kalimat, tanyakan apakah isinya tentang
login, mengirim atau menerima.

## Soal 1 — Baca petunjuknya

**Soal.** Ubah empat kalimat menjadi konfigurasi.

**Cara berpikir.** "Reach you" berarti menerima, jadi `identify` dan dialplan.
"Identify you" berarti mengirim, jadi `auth` dan `registration`.

**Solusi yang dikerjakan.**

1. Dua baris di `identify`: `match=203.0.113.21` dan `match=203.0.113.22`.
2. Hapus bagian `registration` dan `auth` serta baris `outbound_auth` di endpoint.
   Server-mu membutuhkan alamat publik yang tetap.
3. Satu baris lagi di pintu masuk:

        exten = _21X.,1,Goto(0${EXTEN},1)

    Di sini tidak ada yang dibuang, jadi `${EXTEN}` tetap utuh.
4. `send_pai=yes` di endpoint, dan `CALLERID(num)` harus berisi salah satu nomormu
   sendiri sebelum `Dial`. `[dial-out]` di Bab 19 melakukannya.

**Kesalahan umum.** Menulis kedua alamat dari nomor 1 di `contact`. Di sebuah `aor`,
`contact` menentukan ke mana *kita* mengirim panggilan.

## Soal 2 — Nomor mana yang berdering?

**Soal.** Tampilkan di layar bahwa panggilannya untuk bagian penjualan.

**Cara berpikir.** Layar menampilkan `CALLERID(name)`. Nama yang lama harus tetap
ada, jadi ia masuk ke nilai yang baru.

**Solusi yang dikerjakan.**

```ini
[from-provider]
exten = 02100001004,1,NoOp(Call for sales from ${CALLERID(all)})
    same = n,Gosub(clean-caller,s,1)
    same = n,Set(CALLERID(name)=Sales ${CALLERID(name)})
    same = n,Goto(internal,5501,1)
```

Yang diterima telepon:

    From: "Sales Outside Caller" <sip:9084000000001@192.168.1.12>

**Kesalahan umum.** Mengubah `CALLERID(num)` menjadi "Sales". Itu juga terlihat, tapi
tidak ada lagi yang bisa menelepon balik.

## Tantangan — Siapa yang bisa mengirim panggilan?

**Soal.** Tebak apa yang terjadi dengan panggilan dari alamat asing.

**Cara berpikir.** Asterisk mencari endpoint-nya dulu, baru setelah itu
extension-nya.

**Solusi yang dikerjakan.** Tidak ada endpoint yang cocok, jadi penelepon mendapat
`401 Unauthorized`, dan dialplan tidak pernah dimulai. Di `messages.log`:

    NOTICE: res_pjsip/pjsip_distributor.c: Request 'INVITE' from '<sip:084000000001@192.168.1.32>' failed for '192.168.1.32:5060' (callid: cb87325e18) - No matching endpoint found

Dengan `match=0.0.0.0/0`, setiap alamat menjadi milik endpoint `provider`. Orang asing
sampai ke `[from-provider]`, dan setiap kesalahan di sana, misalnya `FILTER` yang
hilang, terbuka untuk mereka semua. Telepon-teleponmu sendiri juga berhenti
berfungsi, karena Asterisk melihat alamat sebelum username. Telepon 101 menghubungi
88, dan panggilannya tiba di context yang salah:

    -- Executing [88@from-provider:1] NoOp("PJSIP/provider-00000001", "Outside call to unknown number 88") in new stack

**Kesalahan umum.** Mengira firewall kantor mencegahnya. Port untuk SIP terbuka untuk
provider, dan kalau aturannya tidak menyebut alamat, port itu terbuka untuk semua.

## Selesai?

Sekarang provider boleh memakai dialeknya sendiri. Berikutnya, panggilan yang
membutuhkan biaya: [Bab 19](19-outbound-routes.html).
