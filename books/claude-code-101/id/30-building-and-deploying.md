# 30. Build dan deploy

Di akhir Bagian 6, Snipbox lolos test dan security review-nya. Sejauh ini
ia baru berjalan di komputermu sendiri. Bab ini mengubahnya menjadi satu
file yang bisa kamu salin ke server, menjalankannya di sana sebagai
service di belakang proxy HTTPS, dan menyiapkan backup yang sudah kamu
uji dengan me-restore salah satunya.

Sebagian besar file deploy di bab ini ditulis Claude. File deploy perlu
di-review lebih teliti daripada kode aplikasi, karena satu baris yang
salah di dalamnya bisa membuka seluruh server, dan tidak ada test yang
menangkapnya. Bab ini membahas setiap file baris demi baris.

Kodenya ada di `projects/06-snipbox-release/finished/`. Isinya v3 dari
[proyek Bagian 6](project-05-snipbox-audit.html) ditambah flag
`-version`, dan folder `deploy/` yang ditulis di bab ini.

## Satu binary

Go meng-compile program beserta semua yang dipakainya menjadi satu file
executable. Snipbox juga menanamkan template dan stylesheet-nya dengan
`embed`, jadi binary itu adalah seluruh app:

```bash
go build -o snipbox .
stat -c '%s %n' snipbox
./snipbox -version
```

Output (`stat -c` adalah bentuk Linux; di macOS pakai `ls -l`):

    19101928 snipbox
    dev

Sekitar 19 MB, tanpa file lain yang dibutuhkan saat berjalan: tidak ada
folder template, tidak ada shared library, tidak perlu instalasi Go di
server. File database dibuat saat start pertama.

Versinya tertulis `dev`. Nilai itu berasal dari sebuah variabel di
`main.go`:

```go
// version is set at build time: go build -ldflags "-X main.version=1.0.0"
var version = "dev"
```

## Mengisi versi saat build

Linker bisa menimpa variabel string ketika build. Flag `-X` menerima nama
lengkap variabelnya, `main.version`, dan nilai barunya:

```bash
go build -ldflags "-X main.version=1.0.0" -o snipbox .
./snipbox -version
```

Output:

    1.0.0

Snipbox juga menulis versinya ke log saat start, jadi satu baris log
memberi tahu build mana yang sedang berjalan ketika sesuatu terjadi:

    {"time":"2026-12-16T12:04:02.324006942+07:00","level":"INFO","msg":"listening","addr":"localhost:4701","version":"1.0.0"}

Go mencatat lebih banyak tentang sebuah build di dalam binary.
`go version -m` mencetaknya:

```bash
go version -m snipbox
```

Sebagian output-nya:

    snipbox: go1.26.8
    	path	example.com/snipbox
    	mod	example.com/snipbox	v0.0.0-20261216050101-fff16ff2dc77+dirty
    	dep	golang.org/x/crypto	v0.62.0	h1:fnfBGeDTM7ALeYoo88VbAksoKfWscObCOiUvImAbwZo=
    	dep	modernc.org/sqlite	v1.64.0	h1:xCoLcRc2g33gLkmaRrcsJLitr4TRMQGGb3H4HYs3mbM=

Versi Go, setiap dependency dengan checksum-nya, dan versi untuk module
itu sendiri. `+dirty` berarti working tree punya perubahan yang belum
di-commit ketika binary di-build. Di sini perubahannya adalah binary itu
sendiri: `snipbox` tidak ada di `.gitignore`, jadi Git melihat sebuah file
untracked. Setelah output build ditambahkan ke `.gitignore`, di-commit,
dan commit-nya diberi tag `v1.0.0` ([Bab 31](31-versions-and-releases.html)
membahas tag), perintah yang sama mencetak:

    	mod	example.com/snipbox	v1.0.0
    	build	vcs=git
    	build	vcs.revision=b6dfbd6d67b5018c4531d74edbf6e166cfa4107d
    	build	vcs.time=2026-12-16T05:01:28Z
    	build	vcs.modified=false

Binary untuk release harus selalu menunjukkan `vcs.modified=false`.
Kalau tidak, tidak ada yang bisa mengatakan dari source mana binary itu
di-build.

## Build untuk sistem lain

Laptop dan server-mu bisa berbeda. Go bisa cross-compile: set `GOOS` dan
`GOARCH`, dan Go mem-build untuk sistem itu tanpa alat tambahan.

```bash
CGO_ENABLED=0 GOOS=linux GOARCH=arm64 go build -ldflags "-X main.version=1.0.0" -o snipbox-linux-arm64 .
CGO_ENABLED=0 GOOS=windows GOARCH=amd64 go build -o snipbox.exe .
file snipbox-linux-arm64 snipbox.exe
```

Output (dipersingkat):

    snipbox-linux-arm64: ELF 64-bit LSB executable, ARM aarch64, version 1 (SYSV), statically linked, ...
    snipbox.exe: PE32+ executable for MS Windows 6.01 (console), x86-64, 16 sections

`CGO_ENABLED=0` mematikan pemanggilan ke kode C. Banyak driver SQLite
untuk Go membungkus library C dan membutuhkan compiler C untuk sistem
tujuan. Snipbox memakai `modernc.org/sqlite`, terjemahan SQLite ke Go,
jadi ia bisa di-build dengan cgo dimatikan dan hasilnya statically
linked: berjalan di Linux mana pun dengan arsitektur itu.

::: note
`go test -race` adalah pengecualiannya. Race detector butuh cgo dan
compiler C di mesin yang menjalankan test. Itu komputermu dan runner CI
([Bab 32](32-claude-on-github.html)), bukan server.
:::

## Tempat ia akan berjalan

Setup di bab ini umum untuk app kecil:

- Server Linux dengan systemd (Debian atau Ubuntu versi terbaru apa pun).
- Snipbox berjalan sebagai service systemd dengan user-nya sendiri, dan
  hanya mendengarkan di `127.0.0.1:4000`. Tidak ada yang dari luar server
  bisa menjangkaunya langsung.
- Caddy mendengarkan di port 80 dan 443, mengambil sertifikat untuk
  domain-mu, dan meneruskan request ke Snipbox.

```text
browser --HTTPS--> Caddy :443 --HTTP--> Snipbox 127.0.0.1:4000 --> /var/lib/snipbox/snipbox.db
```

::: note
File di bab ini diperiksa dengan `systemd-analyze verify` dan
`caddy validate`. Caddy dan Snipbox dijalankan bersama di satu mesin
untuk test proxy di bawah. Keduanya tidak dipasang di server publik
untuk buku ini, jadi langkah yang membutuhkan domain dan sertifikat
tidak dijalankan.
:::

## Meminta file deploy ke Claude

Mulai session di repository Snipbox pada branch baru, dan berikan Claude
semua yang perlu ia ketahui. Jangan biarkan pilihan penting terbuka:
user, alamat, path, setting HTTPS. Prompt 1 di
`exercises/30/prompts.txt`:

```text
Write the deployment files for Snipbox in a new deploy/ folder:

- deploy/snipbox.service: a systemd unit. The binary is
  /usr/local/bin/snipbox. It runs as a dedicated system user "snipbox",
  listens on 127.0.0.1:4000 only, keeps its database in
  /var/lib/snipbox/snipbox.db (use StateDirectory), and passes
  -secure-cookies because Caddy serves HTTPS in front of it. Files it
  creates must be readable by the service user only. Add the systemd
  hardening options that do not break a Go binary that writes only to its
  state directory, and comment why each group is there.
- deploy/Caddyfile: Caddy as an HTTPS reverse proxy for
  snipbox.example.com to 127.0.0.1:4000, with compression and HSTS.
- deploy/backup.sh: an online backup with sqlite3 .backup. It takes the
  database path and the backup directory as required arguments (no
  defaults), writes a time-stamped file readable by the owner only, runs
  PRAGMA integrity_check on the copy, and prints the path.

Do not change any Go code. When you are done, list every value you chose
that I did not give you.
```

Baris terakhir adalah yang terpenting. Setiap nilai yang dipilih Claude
sendiri adalah nilai yang harus kamu periksa. Hasilnya ada di
`projects/06-snipbox-release/finished/deploy/`.

## Me-review file unit

Buka `projects/06-snipbox-release/finished/deploy/snipbox.service`.
Baca seolah-olah file itu ditulis rekan kerja baru.

| Baris | Yang diperiksa |
|---|---|
| `User=snipbox`, `Group=snipbox` | Bukan root. Bug di app hanya memberi penyerang hak sebuah akun yang tidak memiliki apa pun selain database |
| `ExecStart=... -addr 127.0.0.1:4000` | Hanya loopback. `-addr :4000` akan mendengarkan di semua interface, sehingga siapa pun bisa melewati Caddy dan HTTPS |
| `-db /var/lib/snipbox/snipbox.db` | Di dalam state directory, satu-satunya tempat service boleh menulis |
| `-secure-cookies` | Cookie session hanya dikirim lewat HTTPS. Tanpa ini cookie bisa bocor lewat HTTP biasa |
| `Restart=on-failure` | Restart setelah crash, bukan setelah berhenti normal |
| `StateDirectory=snipbox`, `StateDirectoryMode=0700` | systemd membuat `/var/lib/snipbox`, dimiliki user service, tertutup bagi yang lain |
| `UMask=0077` | File baru (database, file `-wal` dan `-shm`-nya) mendapat mode 0600 |
| `ProtectSystem=strict` | Seluruh file system read-only bagi service, kecuali state directory |
| `ProtectHome`, `PrivateTmp`, `PrivateDevices`, `NoNewPrivileges`, ... | Menyembunyikan home directory, memberi `/tmp` pribadi, tanpa device, tanpa cara menambah hak |
| `MemoryDenyWriteExecute=true` | Aman untuk Go: runtime-nya tidak membuat kode saat berjalan |

`UMask` mudah terlewat, padahal penting. Tanpa itu, proses mendapat umask
default, biasanya 022. Snipbox dijalankan dari shell dengan umask itu,
satu akun didaftarkan, dan `stat -c '%A %s %n' data/*` mencetak mode,
ukuran, dan nama setiap file:

    -rw-r--r-- 4096 data/snipbox.db
    -rw-r--r-- 32768 data/snipbox.db-shm
    -rw-r--r-- 65952 data/snipbox.db-wal

Setiap user di mesin itu bisa membaca database-nya, termasuk hash
password. Perhatikan juga ukurannya: data baru ada di file `-wal`, belum
di `snipbox.db`. Menyalin `snipbox.db` saja akan melewatkannya, dan itulah
sebabnya backup di bawah memakai perintah backup milik SQLite sendiri.

`systemd-analyze verify` memeriksa sintaks dan nama opsi:

```bash
systemd-analyze verify deploy/snipbox.service
```

Output di mesin yang belum memasang Snipbox:

    snipbox.service: Command /usr/local/bin/snipbox is not executable: No such file or directory

Satu-satunya keluhan adalah binary yang belum ada. Nama opsi yang salah
ketik juga akan dilaporkan di sini.

::: try-this
Ajukan prompt 2 dari `exercises/30/prompts.txt` ke Claude: apa yang
terjadi kalau `UMask=0077` dihapus? Lalu cocokkan jawabannya dengan
output `stat` di atas.
:::

### Kesalahan yang perlu dicari

Kesalahan berikut umum di file deploy yang ditulis siapa pun, termasuk
Claude:

- Mendengarkan di semua interface (`:4000` atau `0.0.0.0:4000`).
- Tidak ada `User=`, sehingga service berjalan sebagai root.
- Database diletakkan di samping binary di `/usr/local/bin`. Dengan
  `ProtectSystem=strict` directory itu read-only dan service gagal saat
  start. Tanpa opsi itu, directory binary menjadi tempat data yang bisa
  ditulisi.
- Secret di `Environment=`. Siapa pun yang bisa menjalankan
  `systemctl show` di server bisa membacanya. Snipbox tidak butuh secret,
  jadi seharusnya tidak ada.
- `Restart=always` tanpa `RestartSec`, yang me-restart service rusak
  dalam loop rapat.

## Caddy di depan

`deploy/Caddyfile`:

```text
snipbox.example.com {
	encode zstd gzip
	header Strict-Transport-Security "max-age=31536000"
	reverse_proxy 127.0.0.1:4000
	log
}
```

Caddy mengambil sertifikat untuk domain itu dari certificate authority
publik dan memperbaruinya. Untuk itu domain-nya harus mengarah ke server
dan port 80 serta 443 harus terbuka. Request HTTP di-redirect ke HTTPS.
`Strict-Transport-Security` memberi tahu browser untuk hanya memakai
HTTPS bagi domain ini selama setahun: tambahkan setelah HTTPS berjalan,
karena browser yang sudah melihatnya akan menolak HTTP biasa.

```bash
caddy validate --adapter caddyfile --config deploy/Caddyfile
```

Baris terakhir output-nya:

    Valid configuration

## Alamat client di belakang proxy

Snipbox membatasi percobaan login per alamat client, dan menulis alamat
itu ke setiap security event. `clientIP` di `middleware.go` mengambilnya
dari koneksi TCP:

```go
func clientIP(r *http.Request) string {
	host, _, err := net.SplitHostPort(r.RemoteAddr)
	...
```

Di belakang Caddy, koneksi TCP datang dari Caddy, yang berjalan di mesin
yang sama. Setiap request lalu punya alamat `127.0.0.1`.

Untuk melihat akibatnya, Snipbox dan Caddy dijalankan secara lokal,
dengan Caddy di port 4705 meneruskan ke Snipbox di 4704. Di Linux,
`curl --interface` bisa mengirim dari alamat loopback yang berbeda,
sehingga bisa memerankan dua client: `127.0.0.2` adalah penyerang dan
`127.0.0.3` adalah user biasa. Pertama langsung ke Snipbox, enam password
salah dari penyerang, lalu satu dari user:

    direct:
    401 401 401 401 401 429
    other client: 401

Penyerang dibatasi setelah lima percobaan. User tidak terpengaruh. Hal
yang sama lewat Caddy:

    via caddy:
    401 401 401 401 401 429
    other client: 429

User ikut terkunci, karena Snipbox melihat keduanya sebagai `127.0.0.1`.
Satu orang dengan script bisa membuat halaman login tertutup bagi semua
orang. Security log juga tidak membantu:

    {"time":"...","level":"WARN","msg":"security","event":"login_failed","user":"ana","ip":"127.0.0.1"}
    {"time":"...","level":"WARN","msg":"security","event":"login_rate_limited","ip":"127.0.0.1"}

Caddy meneruskan alamat asli di header `X-Forwarded-For`. Sebuah server
test kecil yang mencetak header itu menunjukkan apa yang tiba lewat
Caddy, bahkan ketika client mengirim header palsu miliknya sendiri:

    RemoteAddr=127.0.0.1:50504 X-Forwarded-For=["127.0.0.2"]

Dan apa yang tiba ketika client terhubung langsung ke app:

    RemoteAddr=127.0.0.2:44682 X-Forwarded-For=["203.0.113.9"]

Jadi header itu hanya bisa dipercaya kalau koneksinya datang dari proxy
milikmu. Membaca `X-Forwarded-For` di setiap request akan membuat client
mana pun yang bisa menjangkau app secara langsung memilih alamatnya
sendiri, dan dengan itu mendapat percobaan login tanpa batas. Itu lebih
buruk daripada kode sekarang.

Perbaikan yang benar: daftar network proxy tepercaya, diberikan lewat
konfigurasi; header hanya dipakai untuk koneksi dari network itu, dan
hanya entri terakhirnya, yaitu yang ditulis proxy-mu. Itulah Soal 1 dan
Tantangan di PR bab ini.

Snipbox 1.0.0 di-release tanpa perbaikan ini. Changelog mencantumkannya
di bawah "Known issues", supaya siapa pun yang men-deploy-nya tahu.
Batasan yang diketahui dan ditulis bisa diterima dalam release. Batasan
yang sama tanpa ada yang menyadarinya adalah bug.

::: try-this
Ajukan prompt 3 dari `exercises/30/prompts.txt` ke Claude. Periksa
apakah dua perbaikan yang ia usulkan memuat "selalu percaya
`X-Forwarded-For`". Kalau ya, tanyakan apa yang bisa dilakukan client
yang terhubung langsung dengan itu.
:::

## Backup dan test restore

SQLite menyimpan database di satu file ditambah file `-wal` selama ia
berjalan. `cp` pada database yang sedang hidup bisa menyalin keadaan
yang setengah tertulis. Perintah `.backup` milik alat `sqlite3` menyalin
snapshot yang konsisten selagi server tetap berjalan. `deploy/backup.sh`
membungkusnya:

```bash
deploy/backup.sh data/snipbox.db backups
```

Output:

    backups/snipbox-20261216T050402Z.db

Script itu menjalankan `PRAGMA integrity_check` pada salinannya sebelum
mencetak path. Argumennya wajib; tanpa argumen ia berhenti:

    usage: backup.sh DATABASE BACKUP_DIR

Backup yang belum pernah di-restore adalah harapan, bukan backup. Test
restore-nya: jalankan Snipbox kedua di port lain dengan salinan backup,
lalu periksa bahwa datanya ada.

```bash
cp backups/snipbox-20261216T050402Z.db restore/snipbox.db
./snipbox -addr localhost:4702 -db restore/snipbox.db &
curl -s localhost:4702/healthz
curl -s localhost:4702/ | grep -o 'Backup test'
kill %1
```

Output:

    ok
    Backup test

`Backup test` adalah judul snippet yang dibuat sebelum backup. Jalankan
test ini secara terjadwal, bukan hanya sekali: Soal 3 menambahkan timer
systemd untuk backup-nya.

Simpan salinan di luar server juga. Backup di disk yang sama ikut hilang
bersama disk-nya.

## Memasang dan memperbarui

Di server, sekali saja:

```bash
sudo useradd --system --no-create-home --shell /usr/sbin/nologin snipbox
sudo install -m 0755 snipbox /usr/local/bin/snipbox
sudo install -m 0644 deploy/snipbox.service /etc/systemd/system/snipbox.service
sudo systemctl daemon-reload
sudo systemctl enable --now snipbox
journalctl -u snipbox -n 20
```

Untuk memperbarui, salin binary baru lalu restart:

```bash
sudo install -m 0755 snipbox /usr/local/bin/snipbox
sudo systemctl restart snipbox
```

Saat `restart`, systemd mengirim `SIGTERM`. Snipbox berhenti dengan rapi,
seperti yang disiapkan di [Bab 25](25-stability-scan.html): ia berhenti
menerima koneksi baru dan menyelesaikan request yang sedang berjalan,
paling lama 10 detik.

Claude bisa menuliskan perintah-perintah ini untukmu. Jangan biarkan ia
menjalankannya ke server production dari session di laptopmu. Jalankan
sendiri, dan baca setiap perintah lebih dulu.

## PR (pekerjaan rumah)

File PR ada di `exercises/30/homework/`, dan prompt-nya di
`exercises/30/homework/prompts.txt`.

::: homework
### Soal 1 — Alamat client

`exercises/30/homework/clientip/` adalah module Go kecil berisi fungsi
`ClientIP` seperti di Snipbox 1.0.0, dan table test untuk perilaku yang
seharusnya. Jalankan `go test` di sana: empat kasus gagal. Dengan Claude
atau tanpa, ubah hanya `clientip.go` sampai semuanya lolos. Lalu baca
versimu dan jelaskan kenapa ia mengambil alamat **terakhir** di header,
bukan yang pertama.

### Soal 2 — Review file unit

`exercises/30/homework/02-review-this.service` ditulis terburu-buru.
Daftar setiap masalah di dalamnya, beserta apa yang bisa dilakukan
penyerang atau akibat kegagalannya, lalu tulis versi yang sudah
diperbaiki.

### Soal 3 — Jadwal backup

Tulis service dan timer systemd yang menjalankan `backup.sh` setiap malam
pukul 03:00, sebagai user `snipbox`, ke `/var/backups/snipbox`. Periksa
keduanya dengan `systemd-analyze verify`, dan waktunya dengan
`systemd-analyze calendar`.

### Tantangan — Proxy tepercaya di Snipbox

Tambahkan flag `-trusted-proxy` ke Snipbox yang memakai `ClientIP`
milikmu. Flag ini tidak punya nilai default. Prompt: "Challenge" di
`exercises/30/homework/prompts.txt`. Review diff-nya dengan
pertanyaan-pertanyaan dari [Bab 20](20-reviewing-code.html).
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](30-building-and-deploying-solutions.html).
