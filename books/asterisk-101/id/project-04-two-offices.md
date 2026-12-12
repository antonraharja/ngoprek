# Mini-proyek Bagian 5: Dua kantor, satu saluran telepon

Perusahaan punya kantor pusat dan sebuah cabang. Hanya kantor pusat yang punya
kontrak dengan provider. Cabang melakukan panggilan keluar lewat kantor pusat,
dan ikut membantu menjawab nomor kantor.

## Apa yang harus dibuat

Tiga server: kantor pusat, cabang, dan provider latihan. Clone mesin virtualnya
sekali lagi:

| Server | Alamat |
|---|---|
| Kantor pusat | 192.168.1.12 |
| Provider latihan | 192.168.1.22, seperti di Bab 18 |
| Cabang | 192.168.1.32 |

Kalau komputermu tidak cukup kuat untuk tiga mesin, buat konfigurasinya dan
periksa dengan `dialplan show`.

Persyaratan:

- Telepon cabang (201, extension 5601) dan kantor pusat saling menelepon dengan
  empat digit.
- Cabang bisa melakukan panggilan lokal, interlokal dan seluler lewat kantor
  pusat. Panggilan internasional ditolak.
- Panggilan darurat dari cabang berhasil.
- Kantor pusat yang memutuskan panggilan mana yang diizinkan. Cabang hanya
  meneruskannya.
- 5500 berdering di meja depan selama 15 detik, lalu di meja cabang selama 20
  detik, lalu memutar sebuah pesan.
- Kalau sambungan ke kantor pusat terputus, orang di cabang mendengar sebuah
  pesan, bukan keheningan.

## File

Di `projects/04-two-offices/`:

- `projects/04-two-offices/main/`: file-file yang berubah di server pusat,
  dibandingkan dengan Bab 19.
- `projects/04-two-offices/branch/`: file-file untuk cabang. Cabang juga
  membutuhkan `exercises/11/pjsip.conf` dan `exercises/09/extensions.conf`.

Kali ini tidak ada file awal. Mulai dari file-filemu dari Bab 17 sampai 19. Di
file proyek, cabang punya alamat 192.168.1.22. Ubah menjadi 192.168.1.32 kalau
kamu menjalankan ketiga server.

## Petunjuk

- Gambar jalur sebuah panggilan dari cabang ke nomor seluler. Panggilan itu
  melewati tiga server. Context mana yang dimasukinya di setiap server?
- `[from-branch]` adalah kelas layanan, seperti `[store]`. Beri tepat context
  yang dibutuhkan cabang.
- Di cabang, satu pattern untuk semua yang dimulai dengan 9 sudah cukup. Kantor
  pusat yang memeriksa nomornya.
- Jangan include `to-branch` di `[from-branch]`.
- Caller ID untuk panggilan keluar ditentukan di `[dial-out]` di kantor pusat.
  Cabang tidak perlu melakukan apa-apa.
- Untuk persyaratan terakhir, lihat `DIALSTATUS` di cabang.

## Daftar uji

| Dari | Tekan | Hasil yang diharapkan |
|---|---|---|
| 201 | 5503 | toko berdering |
| 101 | 5601 | cabang berdering |
| 201 | 92000000 | provider membacakan kembali 2000000 |
| 201 | 900, lalu sepuluh digit | "cannot be completed" |
| 103 | 5500, 101 tidak menjawab | setelah 15 detik cabang berdering |
| 201 | 5501, Asterisk dihentikan di kantor pusat | sebuah pesan. Pada menit pertama, pesannya baru muncul setelah menunggu sekitar 30 detik. |

## Yang belum bisa kamu pakai

Ring group dan queue, yang memungkinkan beberapa orang menjawab satu nomor
dengan cara yang lebih baik. Keduanya dibahas di bagian berikutnya.

## Selesai?

Kalau semua panggilan berjalan seperti di daftar, lihat jumlah panggilan yang
diizinkan MAX_OUTSIDE_CALLS. Sekarang jumlah itu harus cukup untuk dua kantor.
Lanjutkan ke Bagian 6: [Bab 21](21-call-records.html).
