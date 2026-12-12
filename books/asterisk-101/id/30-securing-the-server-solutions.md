# 30. Mengamankan server — Solusi PR

Coba setiap soal sendiri dulu.

## Soal 1 — Baca aturannya

**Soal.** Tentukan koneksi mana yang diizinkan firewall.

**Cara berpikir.** Ada tiga hal yang penting: arahnya, alamat pengirimnya, dan
port-nya. Yang tidak diizinkan aturan mana pun ditolak, tapi hanya untuk lalu
lintas data yang *masuk* ke server.

**Solusi yang dikerjakan.**

1. Diizinkan: "SIP from the office".
2. Ditolak. Alamatnya tidak ada di 192.168.1.0/24.
3. Diizinkan: "SIP from the provider".
4. Tidak terpengaruh. Lalu lintas data ini sama sekali tidak menuju server
   telepon.

**Kesalahan umum.** Mengira firewall di satu server melindungi seluruh kantor.
Firewall hanya melindungi server tempatnya berjalan.

## Soal 2 — Temukan celahnya

**Soal.** Temukan bahaya di sebuah context untuk panggilan masuk.

**Cara berpikir.** Ikuti include-nya. Apa isi `office`? Semua yang bisa
dihubungi kantor, termasuk panggilan keluar.

**Solusi yang dikerjakan.** Kalau provider meneruskan nomor yang ditekan
penelepon, atau seseorang mengirim panggilan ke server yang terlihat seperti
berasal dari provider, penelepon bisa menghubungi setiap nomor yang bisa
dihubungi kantor, misalnya nomor ponsel atau nomor di negara lain. Yang
membayar adalah kamu. Hapus include-nya dan tolak sisanya:

    [from-provider]
    exten = 02100001000,1,Goto(ivr-main,s,1)
    exten = _X.,1,Hangup(1)

**Kesalahan umum.** Berkata "provider kami hanya mengirim nomor kami sendiri".
Hari ini mungkin begitu. Dialplan harus tetap aman saat keadaannya tidak lagi
begitu.

## Tantangan — Daftarmu sendiri

**Soal.** Daftar periksa berisi sepuluh baris.

**Cara berpikir.** Setiap baris butuh perintah yang output-nya jelas benar
atau salah. "Apakah password-nya bagus?" bukan pemeriksaan. "Apakah
`grep CHANGE-ME` tidak mencetak apa pun?" adalah pemeriksaan.

**Solusi yang dikerjakan.** Script `projects/06-office-pbx/check.sh` memeriksa
enam belas hal. Bandingkan daftarmu dengan script itu. Dua baris yang tidak
bisa diperiksa script: batas di provider-mu, dan apakah kamu bisa me-restore
backup-nya.

**Kesalahan umum.** Daftar yang terlalu panjang sehingga tidak ada yang
memakainya dua kali.

## Selesai?

Server tertutup bagi orang asing. Tapi di dalam jaringanmu dan di perjalanan
ke telepon di rumah, siapa pun masih bisa menyadap. Lanjutkan dengan
[Bab 31](31-encrypted-calls.html).
