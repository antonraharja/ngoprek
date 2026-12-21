# 33. Event dan input: Solusi pekerjaan rumah

Jalankan solusi dari folder kerja kamu dengan path dari baris
`Run with:`-nya, misalnya:

```bash
python exercises/33/homework/solutions/01-key-reporter.py
```

Klik jendelanya sebelum menekan tombol, supaya tekanan tombol masuk ke
game dan bukan ke terminal.

## Soal 1: Pelapor tombol

**Soal.** Di setiap frame, cetak tombol panah dan Spasi mana yang
sedang ditahan; cetak `no key` kalau tidak ada yang ditahan.

**Cara berpikir.** Periksa `pygame.key.get_pressed()` untuk setiap
tombol dari kelima tombol itu. Kumpulkan nama tombol yang ditahan di
sebuah list; list kosong berarti tidak ada yang ditahan.
`", ".join(held)` (Bab 22a) mengubah list itu menjadi satu string dengan
koma di antara nama-namanya.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Key Reporter")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    held = []
    if keys[pygame.K_LEFT]:
        held.append("left")
    if keys[pygame.K_RIGHT]:
        held.append("right")
    if keys[pygame.K_UP]:
        held.append("up")
    if keys[pygame.K_DOWN]:
        held.append("down")
    if keys[pygame.K_SPACE]:
        held.append("space")

    if held:
        print(", ".join(held))
    else:
        print("no key")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(10)   # slow tick so terminal output is readable

pygame.quit()
```

`clock.tick(10)` memperlambat loop menjadi 10 frame per detik, jadi
terminal mendapat 10 baris per detik, bukan 60.

Menahan panah kiri dan Spasi sebentar, lalu melepaskannya, mencetak
ini.

Output:

```text
no key
left, space
left, space
left, space
no key
```

**Kesalahan umum.**

- Memakai event `KEYDOWN` dan bukan `get_pressed`. `KEYDOWN` terjadi
  sekali per tekan; `get_pressed` memberikan tombol yang ditahan di
  setiap frame.
- Memakai `elif` di antara pemeriksaan tombol. Akibatnya hanya tombol
  pertama yang ditahan yang ditemukan, dan `left, space` tidak akan
  pernah tercetak.

## Soal 2: Penghitung klik

**Soal.** Hitung klik kiri dan cetak hitungannya setiap kali bertambah.

**Cara berpikir.** Variabel penghitung mulai dari 0. Saat
`MOUSEBUTTONDOWN` dengan `event.button == 1`, tambahkan 1 lalu cetak.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click Counter")
clock = pygame.time.Clock()

clicks = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                clicks += 1
                print(f"clicks: {clicks}")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Tiga klik kiri mencetak ini.

Output:

```text
clicks: 1
clicks: 2
clicks: 3
```

**Kesalahan umum.**

- Tidak menulis pemeriksaan `event.button == 1`. Klik kanan dan putaran
  roda juga membuat `MOUSEBUTTONDOWN`, dan akan ikut terhitung.
- Menaruh pemeriksaan di luar loop `for event`. `event` masih
  menyimpan event terakhir dari frame sebelumnya, jadi setelah satu klik
  hitungannya naik di setiap frame sampai ada event lain (dan klik yang
  diikuti gerakan mouse di frame yang sama terlewat).

## Soal 3: Penggerak dengan panah

**Soal.** Lingkaran yang bergerak dengan tombol panah; Escape
mengakhiri program; cetak `moved` di setiap frame saat lingkaran
bergerak.

**Cara berpikir.** Pakai `get_pressed` untuk gerakan. Variabel
penanda `moving` diawali `False` di setiap frame; setiap pemeriksaan
panah yang menggerakkan lingkaran mengaturnya menjadi `True`. Setelah
pemeriksaan, penanda itu menentukan apakah perlu mencetak (pola
penanda dari Bab 20).

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Arrow Mover")
clock = pygame.time.Clock()

cx, cy = 400, 300
speed = 4

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    keys = pygame.key.get_pressed()
    moving = False
    if keys[pygame.K_LEFT]:
        cx -= speed
        moving = True
    if keys[pygame.K_RIGHT]:
        cx += speed
        moving = True
    if keys[pygame.K_UP]:
        cy -= speed
        moving = True
    if keys[pygame.K_DOWN]:
        cy += speed
        moving = True

    if moving:
        print("moved")

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 100, 100), (cx, cy), 30)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Memeriksa Escape dengan `get_pressed`. Itu berfungsi, tetapi keluar
  dari program adalah aksi sekali jalan, dan `KEYDOWN` adalah pola untuk
  aksi seperti itu.
- Mengatur `moving = False` sekali sebelum loop dan bukan di setiap
  frame. Setelah gerakan pertama nilainya tetap `True`, dan `moved`
  tercetak terus-menerus.

## Tantangan: Pengikut mouse

**Soal.** Gambar lingkaran yang mengikuti mouse. Ubah warnanya selama
tombol kiri ditahan.

**Cara berpikir.** Catat sebuah boolean `button_held`. Atur ke
`True` saat `MOUSEBUTTONDOWN` dan kembali ke `False` saat
`MOUSEBUTTONUP`. Pakai untuk memilih warna. `A if condition else B`
adalah conditional expression dari Bab 17.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Mouse Follower")
clock = pygame.time.Clock()

button_held = False

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                button_held = True
        if event.type == pygame.MOUSEBUTTONUP:
            if event.button == 1:
                button_held = False

    mx, my = pygame.mouse.get_pos()
    color = (255, 255, 0) if button_held else (200, 200, 200)

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, color, (mx, my), 15)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

`pygame.mouse.get_pos()` memberikan posisi mouse saat ini, jadi
lingkaran digambar di posisi mouse di setiap frame.

**Kesalahan umum.**

- Tidak menulis pemeriksaan `event.button == 1`. Klik kanan, atau
  putaran roda, juga akan mengubah warnanya.
- Menggambar lingkaran sebelum `screen.fill`. Fill mengecat di atasnya
  dan tidak ada yang terlihat.

## Selesai?

[Bab 34](34-moving-things.html) membuat objek bergerak sendiri, menjaganya tetap di dalam
jendela, dan memeriksa kapan dua objek bersentuhan.
