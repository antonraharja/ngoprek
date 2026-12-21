# 06. Persiapan

Sebelum menulis Python, ada tiga hal yang perlu ada di komputer:

1. **Python** itu sendiri: program yang menjalankan file `.py`. Buku ini
   memakai **Python 3.14**; versi yang lebih baru juga bisa.
2. **Editor kode**, program tempat kamu menulis kode. Buku ini memakai
   Visual Studio Code.
3. **Terminal**, jendela tempat kamu mengetik perintah, bukan mengeklik.

Bab ini memandu persiapan ketiganya di **Windows 11** atau **Ubuntu 26.04**
(atau yang lebih baru). Kalau
langkahnya berbeda, setiap sistem mendapat paragrafnya sendiri, ditandai
*Windows:* atau *Ubuntu:*. Ikuti yang sesuai dengan komputermu dan lewati yang
lain.

## 1. Buka terminal

Perintah install diketik di terminal, jadi buka terminal dulu.

- **Windows 11:** tekan **tombol Windows**, ketik **`Terminal`**, lalu buka
  aplikasi **Terminal**. Aplikasi ini menjalankan **PowerShell**, bahasa
  perintah bawaan Windows.
- **Ubuntu:** tekan **Ctrl + Alt + T**. Terminal ini menjalankan **bash**,
  bahasa perintah bawaan Ubuntu.

Akan muncul sebaris teks dengan kursor berkedip. Itu tandanya terminal sedang
menunggu perintah. Untuk menjalankan perintah dari buku ini, ketik perintahnya
(atau salin dengan tombol salin di blok kode lalu tempel) dan tekan **Enter**.

## 2. Install Python

### Windows 11

Di Windows, Python di-install dengan **Python install manager** dari
python.org. Alat ini meng-install Python dan menjaganya tetap terbaru, dan
memberimu perintah `python` dan `py`.

Windows 11 sudah punya `winget`, alat untuk meng-install program dari terminal.
Ketik:

```bash
winget install 9NQ7512CXL7T -e --accept-package-agreements --disable-interactivity
```

Ini perintah yang diberikan python.org. `9NQ7512CXL7T` adalah ID Python
install manager di Microsoft Store, dan `-e` menyuruh `winget` memakai persis
ID itu. `--accept-package-agreements` menyetujui ketentuan lisensi Store untuk
install manager, dan `--disable-interactivity` membuat proses install berjalan
tanpa berhenti untuk bertanya. Saat pertama kali memakai `winget`, ia mungkin
tetap bertanya `Do you agree to all the source agreements terms?`. Ketik `Y`
lalu tekan **Enter**.

Tunggu sampai `winget` menyatakan install selesai. Lalu **tutup terminal dan
buka yang baru**. Terminal hanya menemukan program yang sudah ter-install sebelum
terminal itu dibuka, jadi jendela lama belum bisa menemukan `python`.

Di terminal baru, ketik:

```bash
python --version
```

Pada kali pertama, install manager mungkin mengajukan beberapa pertanyaan di
terminal:

- Saat ia bertanya apakah sebuah folder perlu ditambahkan ke `PATH` (daftar
  folder tempat Windows mencari perintah) atau apakah Python terbaru perlu
  di-install, ketik `Y` lalu tekan **Enter**.
- Saat ia bertanya apakah kamu ingin melihat bantuan online, ketik `N` lalu
  tekan **Enter**.
- Pertanyaan lain bisa dijawab dengan **Enter** saja, yang memilih jawaban
  bawaannya.

Sebuah jendela Windows mungkin juga bertanya apakah aplikasi ini boleh membuat
perubahan pada perangkatmu. Mengeklik **Yes** tidak masalah. Setelah itu
install manager mengunduh Python, yang bisa memakan waktu beberapa menit. Kalau sudah selesai, baris
versinya muncul (lihat *Periksa versinya* di bawah).

Kalau terminal berkata `'winget' is not recognized`, install install manager
secara manual: buka <https://www.python.org/downloads/>, unduh
**Python install manager**, jalankan file yang diunduh, lalu klik **Install**.
Setelah itu buka terminal baru dan ketik `python --version`.

::: note
python.org juga menyediakan installer jenis lama, "Windows installer"
terpisah untuk setiap versi Python. Installer itu sedang dihentikan: versi
terakhir yang masih mendapatkannya adalah Python 3.15. Pakai install manager.
:::

### Ubuntu

Ubuntu sudah dilengkapi Python. Perintahnya bernama `python3`. Buku ini
menulis `python` di mana-mana, supaya perintah yang sama berjalan di Windows
dan Ubuntu. Satu paket kecil membuat `python` juga berjalan di Ubuntu.

Program di-install dengan `sudo`. `sudo` menjalankan satu perintah sebagai
administrator komputer, jadi ia meminta **password login-mu sendiri**
terlebih dahulu. Tidak ada yang muncul di layar saat kamu mengetik password,
bahkan titik pun tidak. Itu normal: ketik saja lalu tekan **Enter**.

Ketik dua perintah ini, satu per satu:

```bash
sudo apt update
sudo apt install python-is-python3
```

Perintah pertama mengambil daftar program terbaru. Perintah kedua meng-install
`python-is-python3`, yang membuat perintah `python` menjalankan `python3`.
Kalau muncul pertanyaan `Do you want to continue? [Y/n]`, tekan **Enter**.

### Periksa versinya

Di sistem mana pun, ketik:

```bash
python --version
```

Ubuntu 26.04 mencetak ini.

Output:

```text
Python 3.14.4
```

Angkamu bisa berbeda. Yang penting barisnya dimulai dengan `Python 3.` dan
angka sesudahnya **14 atau lebih**.

Di Ubuntu yang lebih lama angkanya lebih kecil: Ubuntu 24.04 dilengkapi
Python 3.12. Kalau punyamu di bawah 3.14, upgrade Ubuntu ke 26.04 atau yang
lebih baru sebelum lanjut.

::: warn
Kalau terminal tidak menemukan Python, pesannya menyebut `python` dan
mengatakan perintah itu tidak dikenali atau tidak ditemukan.

Di Windows pesannya berisi `'python' is not recognized` atau
`Python was not found`. Tutup terminal, buka yang baru, lalu coba
`python --version` lagi. Kalau masih gagal, coba `py --version`: `py` adalah
perintah lain yang disediakan install manager. Kalau `py` berjalan tapi
`python` tidak, tekan **tombol Windows**, buka
**Manage app execution aliases**, dan pastikan entri milik Python install
manager, seperti **Python (default)**, dalam keadaan aktif. Lalu buka
terminal baru. Selama belum berhasil, kamu bisa mengetik `py` di setiap
tempat buku ini menulis `python`.

Di Ubuntu pesannya berisi `Command 'python' not found`. Jalankan
`sudo apt install python-is-python3` lagi dan pastikan perintah itu selesai
tanpa error.
:::

## 3. Install VS Code

Gunakan **Visual Studio Code** (disingkat *VS Code*). Gratis dan berjalan di
Windows maupun Ubuntu.

Windows:

```bash
winget install --exact --id Microsoft.VisualStudioCode
```

Ubuntu:

```bash
sudo snap install code --classic
```

Di Windows tanpa `winget`, unduh installer dari <https://code.visualstudio.com>,
jalankan, dan biarkan **Add to PATH** tetap dicentang. Di Ubuntu kamu juga bisa
membuka **App Center**, mencari **Visual Studio Code**, lalu mengeklik
**Install**.

Buka VS Code dari menu Start (Windows) atau daftar aplikasi (Ubuntu). Kalau VS
Code sudah terbuka saat kamu meng-install Python, tutup lalu buka lagi supaya VS
Code menemukan Python.

## 4. Install ekstensi Python

**Ekstensi** menambahkan fitur ke VS Code. Ekstensi Python mengajari VS Code
tentang Python:

1. Klik ikon **Extensions** di bilah kiri (empat kotak kecil), atau tekan
   **Ctrl + Shift + X**.
2. Ketik **`python`** di kotak pencarian.
3. Temukan ekstensi bernama **Python** yang diterbitkan oleh **Microsoft**
   (nama penerbit terlihat di bawah judul).
4. Klik **Install**.

Dengan ekstensi ini, VS Code mewarnai kode Python, menyarankan nama saat kamu
mengetik, dan memberi garis bawah merah pada kesalahan.

## 5. Buat folder kerja

Semua file Python-mu disimpan di satu **folder kerja**: `C:\Workspace\Python`
di Windows, `~/Workspace/Python` di Ubuntu. (`~` adalah nama singkat Ubuntu
untuk folder home-mu, misalnya `/home/keiko`.) Buat folder itu di terminal.

Windows:

```bash
mkdir C:\Workspace\Python
```

Ubuntu:

```bash
mkdir -p ~/Workspace/Python
```

Di Windows, `mkdir` mencetak tabel pendek yang menyebut folder barunya; itu
normal. Di Ubuntu perintah itu tidak mencetak apa-apa.

Sekarang buka folder itu di VS Code:

1. Pilih **File → Open Folder...**.
2. Masuk ke folder `Workspace` (di Windows ada di drive `C:`, di Ubuntu ada di
   folder home-mu), klik sekali folder `Python` di dalamnya, lalu klik
   **Select Folder** (Windows) atau **Open** (Ubuntu).
3. VS Code bertanya **Do you trust the authors of the files in this
   folder?**. Klik **Yes, I trust the authors**. Folder itu milikmu, dan kalau
   kamu menjawab tidak, VS Code mematikan sebagian fitur ekstensi Python.

VS Code punya terminal sendiri di bagian bawah jendela. Buka lewat menu
**Terminal → New Terminal**, atau dengan pintasan **Ctrl + `** (tombol backtick,
di bawah `Esc` pada kebanyakan keyboard). Terminal ini menjalankan PowerShell di
Windows dan bash di Ubuntu, sama seperti terminal yang kamu pakai tadi, dan
dimulai di folder yang sedang dibuka VS Code. Mulai sekarang, "terminal" di
buku ini berarti terminal yang ini.

Periksa bahwa terminal berada di folder kerja.

Windows:

```bash
Get-Location
```

Output:

```text
Path
----
C:\Workspace\Python
```

Ubuntu:

```bash
pwd
```

Output:

```text
/home/keiko/Workspace/Python
```

Di Ubuntu kamu melihat nama user-mu sendiri sebagai ganti `keiko`. Setiap
perintah di buku ini dijalankan dari folder ini.

## 6. Program pertamamu

1. Tekan **Ctrl + N** untuk membuat file baru yang kosong.
2. Langsung simpan dengan **Ctrl + S**. Beri nama `hello.py`, pastikan
   tersimpan di folder `Python`, lalu klik **Save**. Menyimpan lebih dulu
   memberi tahu VS Code bahwa ini file Python, jadi ekstensi Python langsung
   membantu sejak baris pertama.
3. Ketik programnya:

```python
print("Hello, world!")
```

VS Code menambahkan penutup `)` atau `"` untukmu. Kalau kamu tetap
mengetiknya, VS Code melompatinya. Kalau tetap jadi ada dua, hapus satu.

4. Simpan lagi dengan **Ctrl + S**.

Di terminal, jalankan programnya:

```bash
python hello.py
```

Output:

```text
Hello, world!
```

Kalau baris itu muncul, seluruh persiapan berfungsi.

::: warn
**Simpan sebelum menjalankan.** Terminal menjalankan file sebagaimana
tersimpan di disk, bukan yang kamu lihat di editor. Titik (●) di sebelah
nama file di bagian atas editor berarti ada perubahan yang belum disimpan.
Tekan **Ctrl + S** sebelum setiap kali menjalankan, atau nyalakan
**File → Auto Save** supaya VS Code menyimpan sendiri.
:::

VS Code mungkin juga menampilkan tombol kecil ▷ (Run) di kanan atas editor.
Tombol itu juga menjalankan file, tapi buku ini selalu memakai perintah di
terminal, karena cara itu sama di mana pun.

::: try-this
Ubah `hello.py` supaya mencetak namamu sendiri, misalnya
`print("Hello, Keiko!")`. Simpan lalu jalankan `python hello.py` lagi.
:::

## 7. Ambil file contoh

Buku ini dilengkapi file contoh, starter PR, dan solusi untuk setiap bab.
Bab-bab berikutnya membuka file-file itu, jadi ambil sekarang. Cara paling
mudah adalah mengunduh semuanya sekaligus: unduh
[`python-101-files.zip`](../python-101-files.zip). Browser-mu menyimpannya di
folder **Downloads**. Lalu ekstrak ke folder kerja.

Windows: buka **File Explorer**, masuk ke **Downloads**, lalu pindahkan
`python-101-files.zip` ke `C:\Workspace\Python` (seret ke sana, atau cut lalu
paste). Klik kanan file itu di `C:\Workspace\Python` dan pilih
**Extract All...**. Windows menyarankan folder baru yang berakhiran
`\python-101-files`: hapus bagian itu, supaya kotaknya berisi
`C:\Workspace\Python`, lalu klik **Extract**.

Ubuntu: di terminal VS Code, di dalam folder kerja, ketik:

```bash
unzip ~/Downloads/python-101-files.zip
```

Kalau terminal berkata `Command 'unzip' not found`, install dulu dengan
`sudo apt install unzip` lalu jalankan perintah `unzip` itu lagi. Kamu juga
bisa membuka aplikasi **Files**, mengeklik kanan file zip-nya, lalu memilih
**Extract**. Hasilnya satu folder, `python-101-files`, yang berisi `exercises`
dan `projects`. Pindahkan dua folder itu ke `~/Workspace/Python`.

Sekarang folder kerjamu berisi dua folder, `exercises` dan `projects` (ditambah
`hello.py`). Kamu bisa melihatnya di panel **Explorer** di sisi kiri VS Code.
Klik sebuah folder di sana untuk membukanya, dan klik sebuah file untuk
membukanya di editor.

### Bagaimana kode contoh diorganisasi

Setiap bab yang punya kode mendapat folder tersendiri di bawah `exercises/`,
**diberi nomor sesuai bab**: kode Bab 7 ada di `exercises/07/`, Bab 20 ada di
`exercises/20/`, dan seterusnya. (Bagian 1 semuanya di atas kertas, jadi kode
dimulai dari Bab 7.) Mini-proyek ada terpisah di `projects/`.

Folder setiap bab menyimpan tiga jenis file:

- **File contoh** di tingkat atas, seperti
  `exercises/08/01-comment-styles.py`. Ini adalah program kecil yang diminta
  oleh kotak **Coba ini** di setiap bab.
- **Folder `homework/`** berisi file starter untuk setiap soal PR, seperti
  `exercises/08/homework/01-annotate.py`.
- **Folder `homework/solutions/`** berisi jawaban yang sudah dikerjakan untuk
  setiap soal PR. Coba dulu sendiri: jawaban ada di sana kalau kamu buntu atau
  ingin mengecek pekerjaanmu.

Setiap perintah di buku ini diketik di folder kerja, dengan path ke file-nya,
misalnya `python exercises/07/01-hello.py`.

Kamu juga bisa melihat [file latihan](../exercises/) secara online dan
menyimpan satu file saja: klik kanan tautannya lalu pilih
**Save link as...**. Simpan di tempat yang sama di dalam folder kerjamu,
misalnya `exercises/08/homework/01-annotate.py`. Namanya harus berakhiran
`.py`. Di Windows, periksa namanya setelah disimpan: secara bawaan Windows
menyembunyikan akhiran nama file, dan file yang tersimpan sebagai
`01-annotate.py.txt` tetap terlihat seperti `01-annotate.py`. Untuk melihat
nama lengkapnya, buka **File Explorer** dan nyalakan
**View → Show → File name extensions**.

## Python saja: `>>>`

Kalau kamu mengetik `python` tanpa nama file, Python mulai dalam
**mode interaktif**. Ia mencetak sebaris teks berisi nomor versinya lalu
menampilkan prompt `>>>`, tempat ia menunggu kamu mengetik satu baris Python
setiap kali. Mode ini berguna untuk mencoba-coba, tapi buku ini tidak
memakainya. Kalau kamu tidak sengaja masuk ke sana, ketik `exit()` lalu tekan
**Enter** untuk kembali ke terminal.

## Apa yang tidak dicakup bab ini

- **pygame.** Bagian terakhir buku ini memakai pygame untuk membuat game
  dengan grafis. Bab 31 meng-install-nya. Untuk sekarang, semua berjalan sebagai
  program teks di terminal.
- **Editor lain.** Editor lain juga bisa dipakai (misalnya IDLE atau Sublime
  Text), tapi buku ini mengasumsikan
  VS Code mulai dari sini. Dengan editor berbeda, pintasan keyboard berubah,
  tapi kodenya identik.

Berikutnya [Bab 7](07-hello-world.html), yang membahas setiap bagian dari
program `Hello, world!`.
