# 06. Persiapan

Sebelum menulis Python, ada tiga hal yang perlu ada di komputer:

1. Interpreter Python (program yang menjalankan file `.py`).
2. Sebuah editor kode.
3. Terminal untuk mengetik perintah.

Bab ini memandu persiapan ketiga hal tersebut di Windows 10 atau 11.

## 1. Install interpreter Python

Ada lebih dari satu cara untuk install Python di Windows. Pilih **salah satu**
dari dua cara di bawah. Kalau cara pertama gagal, coba cara kedua.

### Cara A: winget (direkomendasikan)

Windows 10 dan 11 sudah punya `winget`, alat untuk install software dari
command line. Cara pakainya:

1. Tekan **tombol Windows**, ketik **`PowerShell`**, dan buka.
2. Ketik:

        winget search Python.Python

    Akan muncul tabel yang menampilkan paket yang cocok. Cari baris yang
    **Id**-nya berbentuk `Python.Python.3.x` dengan angka tertinggi, misalnya
    `Python.Python.3.13`. Salin nilai di kolom **Id** untuk baris itu.

3. Install dengan:

        winget install --id <tempel-id-di-sini>

    Misalnya, jika Id-nya adalah `Python.Python.3.13`, perintahnya adalah
    `winget install --id Python.Python.3.13`.

4. Tutup PowerShell dan buka jendela baru. Ini penting: jendela baru akan
   mengenali perubahan `PATH` yang dibuat oleh installer.
5. Verifikasi instalasi:

        python --version

    Kamu harusnya melihat baris yang dimulai dengan `Python 3.` diikuti nomor
    versi. Kalau sudah muncul, Python sudah terinstall. Lewati ke langkah 2.

::: warn
Kalau `python --version` menampilkan error yang berisi `The term 'python' is not
recognized`, berarti installer tidak menambahkan Python ke `PATH`. Gunakan Cara B.
Lakukan hal yang sama kalau muncul `Python was not found; run without arguments to
install from the Microsoft Store`: pesan itu berasal dari shortcut Windows, bukan
dari Python.
:::

### Cara B: unduh dari python.org

Kalau `winget` tidak berhasil, install Python secara manual:

1. Buka <https://www.python.org/downloads/> dan klik **Download Python
   install manager**. Jangan pakai tautan standalone installer di bawahnya,
   karena installer itu sedang dihentikan.
2. Jalankan file yang sudah diunduh, lalu klik **Install**.
3. Buka jendela PowerShell baru dan jalankan `python --version`. Pada
   percobaan pertama, install manager mengunduh Python terbaru, jadi ini bisa
   memakan waktu beberapa menit. Kalau ditanya apakah sebuah folder perlu
   ditambahkan ke `PATH`, jawab ya.
4. Kamu harusnya melihat versi Python.

Kalau `python` masih tidak ditemukan, tekan **tombol Windows**, buka **Manage
app execution aliases**, dan pastikan alias **Python (default)** aktif. Lalu
buka jendela PowerShell baru dan coba lagi.

## 2. Install editor kode

Gunakan **Visual Studio Code** (*VS Code* disingkat). Gratis, berjalan di
Windows, dan dipakai oleh sebagian besar programmer profesional.

1. Buka <https://code.visualstudio.com> dan unduh installer-nya.
2. Jalankan. Di layar **Select Additional Tasks**, centang **Add to
   PATH** dan **Register Code as an editor for supported file types**.
3. Buka VS Code setelah instalasi selesai.
4. Install ekstensi bahasa Python:
    - Klik ikon **Extensions** di bilah kiri (atau tekan
      **Ctrl + Shift + X**).
    - Ketik **`python`** di kotak pencarian.
    - Temukan ekstensi bernama **Python** yang diterbitkan oleh **Microsoft**
      (nama penerbit terlihat di bawah judul).
    - Klik **Install**.

Ini menambahkan pewarnaan sintaks, autocomplete, dan petunjuk error untuk
file `.py`.

## 3. Terminal

VS Code punya terminal bawaan. Buka dengan **Ctrl + `** (tombol backtick,
biasanya di bawah `Esc`).

Di sinilah kamu mengetik `python nama-file.py` untuk menjalankan skrip; outputnya
muncul di terminal yang sama.

## 4. Verifikasi semua berfungsi

Buka VS Code dan buat folder kerja:

1. Pilih **File → Open Folder...**, klik **New Folder**, beri nama
   `python-work`, klik **Select Folder**.
2. Tekan **Ctrl + N** untuk membuat file baru.
3. Ketik:

        print("Hello, world!")

4. Simpan sebagai `hello.py` di dalam folder tersebut (**Ctrl + S**).
5. Buka terminal (**Ctrl + `**) dan ketik:

        python hello.py

Kamu harusnya melihat:

    Hello, world!

Kalau sudah muncul, seluruh persiapan berfungsi. Lanjut ke Bab 7.

## Bagaimana kode contoh diorganisasi

Semua file latihan tersedia di bagian **Exercises** buku ini — kamu bisa
melihatnya secara online atau mengunduh file mana pun untuk dijalankan secara
lokal. Untuk membukanya, klik judul buku di bagian atas sidebar, lalu **Exercises**.

Untuk mengambil semua file sekaligus, unduh [`python-101-files.zip`](../python-101-files.zip), simpan di
folder `python-work`, lalu ketik ini di terminal VS Code:

    Expand-Archive python-101-files.zip -DestinationPath .

Sekarang folder `python-work` berisi `exercises/` dan `projects/`.

Setiap bab yang punya kode mendapat folder tersendiri di bawah `exercises/`,
**diberi nomor sesuai bab**: kode Bab 7 ada di `exercises/07/`, Bab 20 ada di
`exercises/20/`, dan seterusnya. (Bagian 1 semuanya di atas kertas, jadi kode
dimulai dari Bab 7.) Mini-proyek ada terpisah di `projects/`.

Folder setiap bab menyimpan tiga jenis file:

- **File contoh** di tingkat atas, seperti
  `exercises/08/01-comment-styles.py`. Ini adalah program kecil yang diminta
  oleh kotak **Coba ini** di setiap bab.
- **Folder `homework/`** berisi file starter untuk setiap soal pekerjaan
  rumah, seperti `exercises/08/homework/01-annotate.py`.
- **Folder `homework/solutions/`** berisi jawaban yang sudah dikerjakan untuk
  setiap soal pekerjaan rumah. Coba dulu sendiri — jawaban ada di sana kalau
  kamu stuck atau ingin mengecek pekerjaanmu.

Kalau bab berkata "buka `exercises/08/homework/01-annotate.py`", temukan
file tersebut di bagian Exercises, unduh, dan simpan di path yang sama di
dalam folder `python-work` kamu.

## Apa yang tidak dicakup bab ini

- **pygame.** Bagian terakhir buku ini membahas pygame untuk membuat game
  grafis. Untuk sekarang, semua berjalan sebagai program teks di terminal.
- **Editor lain.** Editor lain juga bisa dipakai (Notepad++, Sublime Text,
  IDLE), tapi buku ini mengasumsikan VS Code mulai dari sini. Dengan editor
  berbeda, pintasan keyboard berubah, tapi kodenya identik.
