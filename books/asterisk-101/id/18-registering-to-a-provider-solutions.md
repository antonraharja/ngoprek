# 18. Registrasi ke provider — Solusi PR

Coba setiap soal sendiri dulu. Untuk menguji panggilan masuk, pakai telepon di
provider latihan. Untuk soal 2 dan tantangan, provider juga harus mengenal
nomor-nomor barunya: salin extension 02100001000 miliknya, dan buat extension
itu menghubungi `PJSIP/customer1/sip:02100001001@192.168.1.12`.

## Soal 1 — Bagian mana?

**Soal.** Cari bagian yang berkaitan dengan masing-masing dari empat masalah.

**Cara berpikir.** Langkah mana yang gagal: login, mengenali penelepon,
menyepakati suara, atau menemukan alamat?

**Solusi yang dikerjakan.**

1. `auth`, atau `client_uri` di `registration`.
2. `identify`: panggilannya datang dari alamat yang tidak ada di daftar.
3. `endpoint`: baris `allow`.
4. Tiga bagian: `server_uri` di `registration`, `contact` di `aor`, dan `match`
   di `identify`. `from_domain` juga, kalau berisi alamat itu.

**Kesalahan umum.** Hanya mengubah `server_uri` pada nomor 4. Registrasinya
berhasil, tapi panggilan tetap menuju alamat lama.

## Soal 2 — Nomor kedua

**Soal.** Buat 02100001001 berdering di toko.

**Cara berpikir.** Ini satu extension lagi di context tempat panggilan dari
provider tiba. Langkah-langkah untuk membunyikan 5503 sudah ada.

**Solusi yang dikerjakan.**

```ini
[from-provider]
exten = 02100001001,1,NoOp(Outside call from ${CALLERID(num)} to the store)
    same = n,Goto(internal,5503,1)
```

Nomornya persis, jadi menang atas `_X.` di context yang sama.

**Kesalahan umum.** Menulis `Dial(PJSIP/103)` lagi. Itu berhasil, tapi toko
kehilangan penerusan panggilannya untuk nomor ini.

## Tantangan — Penelepon tersembunyi

**Soal.** Tolak penelepon tanpa nomor.

**Cara berpikir.** Ada dua nilai yang berarti "tersembunyi": kosong sama
sekali, dan kata `anonymous`. Masing-masing diperiksa sendiri. Keduanya
melompat ke label yang sama.

**Solusi yang dikerjakan.**

```ini
[from-provider]
exten = 02100001002,1,NoOp(Call from "${CALLERID(num)}")
    same = n,GotoIf($["${CALLERID(num)}" = ""]?hidden)
    same = n,GotoIf($["${CALLERID(num)}" = "anonymous"]?hidden)
    same = n,Goto(internal,5501,1)
    same = n(hidden),Playback(privacy-unident)
    same = n,Hangup()
```

**Kesalahan umum.** Tidak menulis tanda kutip di perbandingannya. Dengan nomor
kosong, `$[ = ]` adalah error, dan itu terjadi tepat di kasus yang ingin kamu
tangkap.

## Selesai?

Dunia bisa meneleponmu. Menelepon dunia memakan biaya, jadi perlu aturan dulu:
[Bab 19](19-outbound-routes.html).
