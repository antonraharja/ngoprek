# 06a. Sebuah akun, setting demi setting — Solusi PR

Coba dulu setiap soal sendiri. `pjsip show endpoints` menunjukkan bagian mana yang ditemukan
Asterisk: `InAuth` untuk password, `Aor` untuk alamat.

## Soal 1 — Empat akun, empat kesalahan

**Soal.** Temukan satu kesalahan di setiap akun dan tebak akibatnya.

**Cara berpikir.** Untuk setiap akun, ikuti nama-namanya: dari endpoint ke auth, dari endpoint ke
aor. Lalu baca setiap kata sebelum tanda sama dengan.

**Solusi yang dikerjakan.**

| Akun | Kesalahan | Tersambung? | Tekan 1000 |
|---|---|---|---|
| 111 | Aor-nya bernama `111-aor`. | tidak, `AOR '111' not found` | berhasil |
| 112 | `auth=112` tidak ada. | ya, dengan password apa pun | berhasil |
| 113 | `context=ofice` | ya | gagal, `not found in context 'ofice'` |
| 114 | `remove_exisiting` | tidak, `AOR '114' not found` | berhasil |

111 dan 114 menunjukkan pesan yang sama karena alasan yang berbeda. Log punya satu baris lagi untuk
114, yang ditulis saat mulai:

    ERROR[...] config_options.c: Could not find option suitable for category '114' named 'remove_exisiting' at line 86 of /etc/asterisk/hw06a-1.conf

Setelah itu, hapus file-nya dan baris `#include`-nya. 112 terbuka untuk semua orang.

**Kesalahan umum.** Menganggapnya selesai kalau keempatnya bisa menekan 1000. 112 sudah bisa sejak
awal.

## Soal 2 — Nama yang sulit ditebak

**Soal.** Nama lain untuk login, dan nomor yang sama.

**Cara berpikir.** Endpoint, aor dan caller ID tetap seperti sebelumnya. Hanya bagian auth yang tahu
nama login-nya.

**Solusi yang dikerjakan.**

```ini
[101]
type=auth
auth_type=userpass
username=desk-7f3k
password=CHANGE-ME-101
```

Di telepon sekarang ada dua kolom yang berbeda: *username*-nya masih 101, dan *authentication name*
(juga *auth ID* atau *login*) adalah `desk-7f3k`. Kalau telepon memakai 101 di keduanya, log mengatakan
`Failed to authenticate`. Kalau memakai `desk-7f3k` di keduanya, log mengatakan
`No matching endpoint found`.

Ini membuatnya lebih sulit ditebak. Ini tidak menggantikan password yang panjang.

**Kesalahan umum.** Ikut mengganti nama bagiannya. Maka `auth=101` di endpoint menunjuk ke bagian yang
tidak ada. Log mengatakan `Couldn't find auth '101'`, dan teleponnya ditolak. Itu setidaknya aman,
tidak seperti endpoint tanpa `auth=` sama sekali.

## Tantangan — Pintu yang terbuka

**Soal.** Temukan endpoint tanpa password.

**Cara berpikir.** Di bawah setiap baris `Endpoint:` harus ada baris `InAuth:`. Cetak setiap endpoint
dengan baris di bawahnya.

**Solusi yang dikerjakan.**

```bash
sudo asterisk -rx "pjsip show endpoints" | grep -A 1 'Endpoint:  [0-9]'
```

Output:

     Endpoint:  111/111                                  Unavailable   0 of inf
         InAuth:  111/111
    --
     Endpoint:  112/112                                  Unavailable   0 of inf
            Aor:  112                                                1

Dengan 80 akun, kamu tidak mau membaca berpasang-pasang. `awk` bisa mengingat baris sebelumnya:

```bash
sudo asterisk -rx "pjsip show endpoints" | awk '/Endpoint:  [0-9]/ { e = $2; next } e { if ($1 != "InAuth:") print e; e = "" }'
```

Output:

    112/112

**Kesalahan umum.** Mencari akun tanpa `password=` di file-nya. 112 punya password. Hanya saja tidak ada
yang menanyakannya.

## Selesai?

Kamu tahu apa guna setiap baris di sebuah akun. Berikutnya, lebih banyak telepon:
[Bab 7](07-phone-to-phone-calls.html).
