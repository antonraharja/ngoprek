# 31. Dari Python ke pygame

Selama ini setiap program yang kamu tulis berjalan di terminal, mencetak
output, lalu selesai. Mulai sekarang, program membuka sebuah jendela dan
terus berjalan sampai pemain menutupnya. Alat untuk ini adalah
**pygame**, sebuah library Python untuk membuat game 2D.

## Apa itu pygame

**Library** adalah kode yang ditulis orang lain supaya kamu bisa
memakainya di program kamu sendiri. `math` dan `random` juga library,
tetapi keduanya sudah ikut bersama Python (standard library). pygame
tidak. pygame adalah sebuah **package**: library yang diterbitkan di
Python Package Index (PyPI), sebuah website publik berisi package
Python. Kamu meng-install package sekali, lalu program apa pun di
komputer kamu bisa meng-`import`-nya.

pygame memberi program kamu kemampuan untuk:

- Membuka jendela.
- Menggambar bentuk, gambar, dan teks.
- Membaca input keyboard dan mouse.
- Memainkan suara.
- Mengatur seberapa cepat program berjalan.

Kamu memakai Python yang sudah kamu kenal (`if`, `for`, fungsi, kelas),
dan pygame menyediakan jendela serta alat untuk mengisinya.

## Meng-install pygame

Buka VS Code, buka folder kerja kamu (`C:\Workspace\Python\` di
Windows, `~/Workspace/Python/` di Ubuntu) dengan **File → Open Folder...**,
lalu buka terminal dengan **Terminal → New Terminal**. Terminal mulai di
folder kerja. Ketik perintah untuk sistem kamu.

Windows:

```bash
python -m pip install pygame-ce
```

Ubuntu:

```bash
sudo apt install python3-pygame
```

Di Windows, **pip** adalah installer package milik Python. pip
mengunduh package dari PyPI dan meng-install-nya untuk Python yang
menjalankannya. `python -m pip` artinya "jalankan pip dengan `python`
ini", jadi package-nya masuk ke Python yang sama dengan yang menjalankan
program kamu. Di Ubuntu, package manager milik sistem, `apt`, yang
meng-install pygame; `apt` meminta password kamu.

Ada dua versi pygame, dan keduanya dipakai dengan `import pygame`:

- **pygame-ce** (community edition) adalah yang kamu install di
  Windows. Versi ini mendukung Python 3.14.
- **pygame** adalah proyek aslinya. `python3-pygame` di Ubuntu adalah
  pygame 2.6.1. Di Windows, `python -m pip install pygame` gagal di
  Python 3.14 dengan error yang panjang, karena pygame 2.6.1 tidak punya
  package siap pakai untuk Python 3.14 dan pip mencoba mem-build-nya dari
  source.

Setiap program di buku ini berjalan di keduanya.

::: warn
Di Windows, jangan install keduanya. Kalau sebelumnya kamu sudah
menjalankan `python -m pip install
pygame`, hapus dulu, lalu install pygame-ce:

```bash
python -m pip uninstall pygame
```

```bash
python -m pip install pygame-ce
```
:::

## Mengecek hasil install

Buat file bernama `check_pygame.py` di folder kerja kamu:

```python
import pygame

print(pygame.version.ver)
```

Jalankan:

```bash
python check_pygame.py
```

Di Windows hasilnya kira-kira seperti ini.

Output:

```text
pygame-ce 2.5.8 (SDL 2.32.10, Python 3.14.11)
2.5.8
```

Baris pertama adalah banner yang dicetak pygame setiap kali di-import.
Baris kedua adalah `print` kamu. Nomor versi kamu bisa berbeda.

Di Ubuntu hasilnya kira-kira seperti ini.

Output:

```text
<frozen importlib._bootstrap>:491: RuntimeWarning: Your system is avx2 capable but pygame was not built with support for it. The performance of some of your blits could be adversely affected. Consider enabling compile time detection with environment variables like PYGAME_DETECT_AVX2=1 if you are compiling without cross compilation.
pygame 2.6.1 (SDL 2.32.10, Python 3.14.4)
Hello from the pygame community. https://www.pygame.org/contribute.html
2.6.1
```

RuntimeWarning tentang avx2 itu tidak berbahaya. Di komputer yang
prosesornya mendukung avx2, ia muncul setiap kali program pygame
dijalankan di Ubuntu. Banner di sana dua baris, dan baris
terakhir adalah `print` kamu.

Kalau kamu melihat nomor versi, pygame sudah berfungsi.

### Kalau muncul ModuleNotFoundError

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/check_pygame.py", line 1, in <module>
    import pygame
ModuleNotFoundError: No module named 'pygame'
```

Python yang menjalankan file itu tidak bisa menemukan pygame. Cek hal
berikut secara berurutan:

1. Perintah install selesai tanpa error. Jalankan lagi dan baca
   baris-baris terakhirnya.
2. Di Windows, kamu memakai `python -m pip`, bukan `pip` saja. `pip`
   saja bisa milik Python yang lain.
3. Kamu menjalankan file dengan `python check_pygame.py` di terminal.
   Tombol **Run** di VS Code memakai interpreter yang dipilih VS Code,
   yang bisa jadi Python yang lain. Tekan **Ctrl + Shift + P**, ketik
   `Python: Select Interpreter`, lalu pilih Python yang kamu install
   pygame-nya.
4. Tidak ada file di folder kerja kamu yang bernama `pygame.py`. Bab 25
   sudah menunjukkan bahwa file dengan nama sebuah module menutupi
   module yang asli.

## Frame

Film atau buku flip terlihat bergerak, padahal isinya adalah serangkaian
gambar diam yang ditampilkan cepat satu demi satu. Setiap gambar itu
adalah sebuah **frame**. Game bekerja dengan cara yang sama: game
menggambar keadaan game, menampilkannya, mengubah sedikit hal,
menggambar gambar berikutnya, dan seterusnya, sekitar 60 kali setiap
detik. Jumlah frame per detik disebut **frame rate**, ditulis fps.

Bagian program yang membuat satu frame lalu mengulanginya disebut
**game loop**.

## Program pygame minimal

Ini program pygame terkecil yang membuka jendela, menjaganya tetap
terbuka, dan menutup saat kamu mengklik tombol X. Program ini adalah
`exercises/31/01-minimal-window.py`.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("My Game")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((0, 0, 0))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/31/01-minimal-window.py
```

Sebuah jendela hitam, lebar 800 pixel dan tinggi 600 pixel, muncul.
Tutup dengan tombol X. Terminal menampilkan banner pygame (di Ubuntu,
juga peringatan avx2) dan tidak ada yang lain.

## Apa yang dilakukan setiap baris

**`pygame.init()`** menyalakan bagian-bagian pygame (layar, keyboard,
suara). Panggil sekali, sebelum yang lain.

**`screen = pygame.display.set_mode((800, 600))`** membuka jendela
selebar 800 pixel dan setinggi 600 pixel. Pixel adalah satu titik di
layar. Nilai yang dikembalikan adalah objek **Surface**: sebuah gambar
yang bisa kamu gambari. Argumennya adalah satu tuple `(width, height)`,
jadi ada dua pasang kurung: pasangan luar adalah pemanggilan fungsi,
pasangan dalam adalah tuple.

**`pygame.display.set_caption("My Game")`** mengatur teks di title bar
jendela.

**`clock = pygame.time.Clock()`** membuat objek jam yang menjaga frame
rate tetap stabil.

**`running = True` dan `while running:`** adalah game loop. Setiap
putaran membuat satu frame. Mengatur `running = False` mengakhiri loop
setelah frame yang sedang berjalan.

**`for event in pygame.event.get():`** memeriksa setiap **event**
(tombol ditekan, klik mouse, tombol jendela) yang terjadi sejak frame
sebelumnya. Bab 33 membahas event.

**`if event.type == pygame.QUIT:`** bernilai true saat pemain mengklik
tombol X. Program mengatur `running = False` supaya loop berakhir.

**`screen.fill((0, 0, 0))`** mengecat seluruh gambar menjadi hitam.
Tuple-nya adalah warna: `(red, green, blue)`, masing-masing dari 0
sampai 255. Mengisi lebih dulu menghapus frame sebelumnya.

**`pygame.display.flip()`** menampilkan gambar yang sudah selesai di
jendela. Gambar tidak muncul di layar saat kamu menggambarnya; pygame
menggambar di gambar tersembunyi, dan `flip()` menaruh seluruh gambar
itu di jendela sekaligus. Tanpa ini pemain tidak pernah melihat apa
yang kamu gambar. Panggil sekali per frame, setelah semua gambar
selesai.

**`clock.tick(60)`** menunggu cukup lama sehingga loop berjalan paling
banyak 60 kali per detik. Tanpa ini loop berjalan secepat yang bisa
dilakukan komputer, yang memakai satu core CPU penuh tanpa guna. Di
komputer yang lambat loop bisa berjalan lebih lambat dari 60 fps, tidak
pernah lebih cepat.

**`pygame.quit()`** mematikan pygame setelah loop berakhir dan menutup
jendela.

::: try-this
Buka `exercises/31/01-minimal-window.py`. Di dalam game loop, setelah
`clock.tick(60)`, tambahkan satu baris dengan indentasi yang sama:

```python
    print("frame")
```

Jalankan. Terminal dipenuhi `frame`, sekitar 60 baris per detik, selama
jendela terbuka. Tutup jendela, ubah `clock.tick(60)` menjadi
`clock.tick(2)`, lalu jalankan lagi: sekarang muncul dua baris per
detik. Hapus baris `print` itu setelah selesai.
:::

## Pola game loop

Setiap program pygame di buku ini mengulang empat langkah yang sama di
setiap frame:

```text
1. Events   read keyboard, mouse and window events
2. Update   move things, check collisions, change the score
3. Draw     fill the background, draw everything
4. Show     flip() the picture to the window, then tick() the clock
```

Program terminal berjalan dari atas ke bawah satu kali. Game menjalankan
empat langkah ini berulang-ulang, sekitar 60 kali per detik, dan
mengubah dunia game sedikit setiap kali. Sebagian besar isi game ada di
langkah 2 dan 3.

## Pekerjaan Rumah

::: homework
### Soal 1: Ukuran jendela yang berbeda

Buka `exercises/31/homework/01-window-size.py`. Ubah jendela menjadi
1024x768. Ubah caption menjadi `"Big Window"`. Jalankan dan cek bahwa
jendelanya lebih besar.

### Soal 2: Warna latar

Buka `exercises/31/homework/02-background-color.py`. Ubah
`screen.fill(...)` ke warna yang bukan hitam. Jalankan program dua kali
dengan dua warna yang berbeda.

### Soal 3: Dua fill

Buka `exercises/31/homework/03-two-fills.py`. Di dalam game loop,
panggil `screen.fill` dua kali sebelum `pygame.display.flip()`: pertama
dengan merah `(255, 0, 0)`, lalu dengan biru `(0, 0, 255)`. Jalankan dan
lihat warna jendelanya. Jelaskan alasannya dalam sebuah komentar.

### Tantangan: Jendela yang mengecil

Buka `exercises/31/homework/04-shrinking-window.py`. Mulai dengan
jendela 500x500. Setiap kali pemain menekan tombol spasi, buat jendela
50 pixel lebih kecil di kedua arah, sampai minimal 100x100. Event
keyboard dibahas di Bab 33; untuk sekarang, dua baris ini di dalam loop
`for event` mendeteksi satu kali tekan tombol spasi:

```python
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
```

Panggil `pygame.display.set_mode(...)` lagi dengan ukuran baru untuk
mengubah ukuran jendela.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](31-from-python-to-pygame-solutions.html).
