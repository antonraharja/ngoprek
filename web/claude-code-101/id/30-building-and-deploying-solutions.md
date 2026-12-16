# 30. Build dan deploy — Solusi PR

File solusinya ada di `exercises/30/homework/solutions/`.

## Soal 1 — Alamat client

**Soal.** Buat `ClientIP` memakai `X-Forwarded-For`, tetapi hanya kalau
aman.

**Cara berpikirnya.** Dua pertanyaan menentukan apa yang boleh dipercaya
fungsi ini:

1. Siapa yang membuka koneksi TCP? `r.RemoteAddr` tidak bisa dipalsukan:
   itu ujung lain dari koneksi. Kalau itu bukan salah satu proxy-mu,
   request-nya datang langsung dari client, dan header apa pun di
   dalamnya ditulis oleh client itu.
2. Bagian mana dari header yang ditulis proxy-mu? Proxy *menambahkan*
   alamat yang mengirim koneksi kepadanya. Semua yang ada di sebelah
   kirinya berasal dari client, atau dari proxy yang tidak kamu kendalikan.
   Hanya entri terakhir yang ditulis proxy-mu.

Sebelum perubahan, `go test` mencetak, di antara baris lain:

    --- FAIL: TestClientIP (0.00s)
        --- FAIL: TestClientIP/through_the_proxy (0.00s)
            clientip_test.go:36: got "127.0.0.1", want "203.0.113.9"
        --- FAIL: TestClientIP/through_the_proxy,_a_list (0.00s)
            clientip_test.go:36: got "127.0.0.1", want "203.0.113.9"
        --- FAIL: TestClientIP/through_the_proxy,_two_header_lines (0.00s)
            clientip_test.go:36: got "127.0.0.1", want "203.0.113.9"
        --- FAIL: TestClientIP/IPv6_proxy (0.00s)
            clientip_test.go:36: got "::1", want "2001:db8::5"
    FAIL

**Contoh solusi.**
`exercises/30/homework/solutions/clientip/clientip.go`:

```go
func ClientIP(r *http.Request, trusted []netip.Prefix) string {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	if err != nil {
		return r.RemoteAddr
	}
	remote, err := netip.ParseAddr(host)
	if err != nil || !isTrusted(remote, trusted) {
		return host
	}

	values := r.Header.Values("X-Forwarded-For")
	if len(values) == 0 {
		return host
	}
	parts := strings.Split(values[len(values)-1], ",")
	last := strings.TrimSpace(parts[len(parts)-1])
	addr, err := netip.ParseAddr(last)
	if err != nil {
		return host
	}
	return addr.String()
}
```

`isTrusted` mencocokkan alamat dengan setiap prefix memakai
`netip.Prefix.Contains`, setelah `Unmap`, jadi alamat IPv4 yang ditulis
dalam bentuk IPv6 tetap cocok dengan prefix IPv4. Header bisa datang
sebagai satu baris dengan koma atau sebagai beberapa baris; baris
terakhir, entri terakhir, adalah yang benar di kedua kasus. Nilai yang
tidak bisa di-parse sebagai alamat kembali ke alamat koneksi dan tidak
pernah ditulis apa adanya ke log.

    ok  	example.com/clientip	0.002s

**Kenapa alamat terakhir, bukan yang pertama.** Banyak contoh di web
mengambil entri pertama, "client aslinya". Entri itu berisi apa pun yang
dikirim client. Dengan entri pertama, penyerang mengirim
`X-Forwarded-For: 192.0.2.1`, lalu `192.0.2.2`, dan seterusnya, dan
mendapat batas login baru untuk setiap request. Caddy, seperti yang
diuji di bab ini, mengganti header dari client yang tidak tepercaya,
tetapi proxy lain, atau Caddy dengan setting lain, menambahkan ke
header itu. Mengambil entri terakhir benar di kedua kasus.

**Kesalahan umum.**

- Mempercayai header ketika `trusted` kosong. Kosong harus berarti
  "tidak percaya siapa pun", yaitu perilaku sekarang.
- Membandingkan `RemoteAddr` dengan string `"127.0.0.1"`. Itu melewatkan
  `::1` dan tidak bekerja untuk proxy di mesin lain.
- Mengubah test supaya lolos. Di sini test-nya adalah spesifikasinya.

## Soal 2 — Review file unit

**Soal.** Temukan masalah di `02-review-this.service`.

**Contoh solusi.** Baris demi baris:

| Baris | Masalah | Akibat |
|---|---|---|
| tidak ada `User=` | Berjalan sebagai root | Bug yang membuat penyerang bisa menulis file atau menjalankan perintah, melakukannya sebagai root |
| `-addr :4000` | Mendengarkan di semua interface | Siapa pun bisa menjangkau app di port 4000 secara langsung: HTTP biasa, tanpa Caddy, `X-Forwarded-For` palsu |
| `-db /usr/local/bin/snipbox.db` | Data di samping binary | Dengan `ProtectSystem=strict` directory itu read-only dan service gagal saat start. Tanpa itu, directory binary harus bisa ditulisi service |
| tidak ada `-secure-cookies` | Cookie juga dikirim lewat HTTP | Cookie session bisa bocor lewat request HTTP biasa |
| `Restart=always` tanpa `RestartSec` | Restart bahkan setelah berhenti normal, dengan interval default | Service yang gagal saat start terus di-restart sampai start limit systemd menghentikannya; journal penuh dengan error yang sama |
| `Environment=SNIPBOX_ADMIN_PASSWORD=...` | Secret di dalam unit | Snipbox sama sekali tidak membacanya. Secret di `Environment=` terlihat oleh siapa pun yang bisa menjalankan `systemctl show snipbox`, dan file unit sering masuk version control |
| tidak ada `UMask`, tidak ada `StateDirectory` | Mode file default | Database bisa dibaca setiap user di mesin itu |

Unit yang sudah diperbaiki ada di
`exercises/30/homework/solutions/02-review-this.service`. Isinya unit dari
bab ini dengan baris hardening yang lebih sedikit; keduanya benar.

**Kesalahan umum.** Memperbaiki alamatnya tetapi melewatkan secret-nya.
Baris yang tidak melakukan apa-apa tetap membocorkan nilai yang
dimuatnya.

## Soal 3 — Jadwal backup

**Contoh solusi.** Dua file di `exercises/30/homework/solutions/`:

`snipbox-backup.service` menjalankan script sekali (`Type=oneshot`)
sebagai user `snipbox`. Service ini memakai `ProtectSystem=strict`, jadi
directory backup harus disebut di `ReadWritePaths=`. Directory itu juga
harus sudah ada dan dimiliki `snipbox`:

```bash
sudo install -d -o snipbox -g snipbox -m 0700 /var/backups/snipbox
sudo install -m 0755 deploy/backup.sh /usr/local/bin/snipbox-backup.sh
```

`snipbox-backup.timer`:

```text
[Timer]
OnCalendar=*-*-* 03:00:00
Persistent=true
```

`Persistent=true` menjalankan backup yang terlewat pada boot berikutnya
kalau server mati pukul 03:00. Pemeriksaannya:

```bash
systemd-analyze verify snipbox-backup.service snipbox-backup.timer
systemd-analyze calendar "*-*-* 03:00:00"
```

Output:

    snipbox-backup.service: Command /usr/local/bin/snipbox-backup.sh is not executable: No such file or directory
    Normalized form: *-*-* 03:00:00
        Next elapse: Thu 2026-12-17 03:00:00 WIB
           (in UTC): Wed 2026-12-16 20:00:00 UTC
           From now: 14h left

Satu-satunya keluhan adalah script yang belum dipasang di mesin test.
Waktunya mengikuti zona waktu lokal server: periksa dengan `timedatectl`
sebelum kamu mengandalkan "03:00".

**Kesalahan umum.** Backup lama tidak pernah dihapus dan memenuhi disk.
Tambahkan langkah pembersihan, misalnya `find /var/backups/snipbox -name
'snipbox-*.db' -mtime +30 -delete`, setelah kamu memutuskan berapa hari
backup disimpan. Angka itu keputusanmu, bukan keputusan Claude.

## Tantangan — Proxy tepercaya di Snipbox

Tidak ada kode referensi untuk yang ini; yang penting adalah cara kamu
memeriksa hasilnya. Diff yang baik:

- Menambahkan `-trusted-proxy` dengan default kosong, mem-parse-nya sekali
  saat start dengan `netip.ParsePrefix` untuk setiap nilai yang dipisah
  koma, dan keluar dengan error yang menyebut nilai yang salah.
- Menyimpan prefix-nya di `app` dan meneruskannya ke `ClientIP`. Setiap
  pemanggilan `clientIP` berubah, termasuk baris security log.
- Punya handler test dengan dua client di belakang proxy tepercaya
  (`RemoteAddr` sama, `X-Forwarded-For` berbeda) yang mendapat batas
  login terpisah, dan satu test di mana header palsu dari client langsung
  diabaikan.
- Memperbarui `deploy/snipbox.service` dengan `-trusted-proxy 127.0.0.1/32`
  dan bagian `[Unreleased]` di `changelog.md`.

Kalau versi Claude memberi flag itu default seperti `127.0.0.1/32`, minta
ia menghapus default-nya: default yang mempercayai sebuah proxy adalah
keputusan keamanan yang diambil untuk user tanpa bertanya.
