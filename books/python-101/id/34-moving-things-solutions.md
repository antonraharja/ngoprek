# 34. Menggerakkan benda: Solusi pekerjaan rumah

Jalankan solusi dari folder kerjamu dengan path dari baris `Run with:`
di file-nya, misalnya:

```bash
python exercises/34/homework/solutions/01-clamped-mover.py
```

## Coba ini: Bola memantul

**Cara memikirkannya.** Bola adalah sebuah `Rect` yang bergerak sejauh
`dx` dan `dy` di setiap frame. Setelah bergerak, empat pemeriksaan
pantul dari bab ini mengembalikannya ke tepi yang dilewatinya dan
mengatur arahnya menjauhi tepi itu.

**Salah satu jawaban.**

```python
ball = pygame.Rect(380, 280, 40, 40)
dx = 3
dy = 2

# In the update step:
ball.x += dx
ball.y += dy
if ball.left < 0:
    ball.left = 0
    dx = abs(dx)
if ball.right > 800:
    ball.right = 800
    dx = -abs(dx)
if ball.top < 0:
    ball.top = 0
    dy = abs(dy)
if ball.bottom > 600:
    ball.bottom = 600
    dy = -abs(dy)

# In the draw step:
pygame.draw.circle(screen, (255, 200, 0), ball.center, 20)
```

**Kesalahan umum.**

- Membuat `Rect` dan `dx`, `dy` di dalam game loop. Nilainya lalu
  di-reset di setiap frame dan bola tidak pernah ke mana-mana.

## Soal 1: Penggerak yang dibatasi

**Soal.** Sebuah kotak yang bergerak dengan tombol panah dan tidak
pernah keluar dari jendela.

**Cara memikirkannya.** Gerakkan dulu, lalu perbaiki posisinya: setelah
pemeriksaan `get_pressed`, kotak mungkin sudah beberapa pixel melewati
tepi, dan pemeriksaan itu mendorongnya kembali sebelum digambar. Empat
pemeriksaan dan `clamp_ip` melakukan pekerjaan yang sama; solusi ini
menyimpan pemeriksaan itu sebagai komentar supaya kamu bisa
membandingkan.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Clamped Mover")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 60, 60)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        rect.x -= speed
    if keys[pygame.K_RIGHT]:
        rect.x += speed
    if keys[pygame.K_UP]:
        rect.y -= speed
    if keys[pygame.K_DOWN]:
        rect.y += speed

    # Step 1: the four checks
    # if rect.left < 0:
    #     rect.left = 0
    # if rect.right > 800:
    #     rect.right = 800
    # if rect.top < 0:
    #     rect.top = 0
    # if rect.bottom > 600:
    #     rect.bottom = 600

    # Step 2: one line does the same
    rect.clamp_ip(screen.get_rect())

    screen.fill((20, 20, 40))
    pygame.draw.rect(screen, (100, 200, 255), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Memeriksa `rect.x > 800` untuk tepi kanan. `rect.x` adalah tepi kiri;
  saat itu kotak sudah 60 pixel di luar. Gunakan `rect.right`, yaitu
  `rect.x + rect.width`.
- Menulis `rect.clamp_ip(screen)`. Argumennya harus `Rect`; `screen`
  adalah Surface. Gunakan `screen.get_rect()`.

## Soal 2: Dua bola

**Soal.** Dua bola yang memantul sendiri dari keempat dinding.

**Cara memikirkannya.** Setiap bola punya variabel titik tengah dan
kecepatannya sendiri. Pemeriksaan pantulnya sama seperti di bab ini,
tetapi posisinya adalah titik tengah lingkaran, jadi tepi kiri bola
adalah `ax - radius` dan tepi kanannya `ax + radius`. Tulis pemeriksaan
untuk satu bola, uji, lalu salin untuk bola kedua dan ganti nama
variabelnya. (Bab 34a mengubah pengulangan ini menjadi kelas `Ball`.)

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Two Balls")
clock = pygame.time.Clock()

WIDTH = 800
HEIGHT = 600
radius = 20

# Ball a: center (ax, ay), velocity (adx, ady)
ax = 200
ay = 150
adx = 4
ady = 3

# Ball b: center (bx, by), velocity (bdx, bdy)
bx = 600
by = 400
bdx = -3
bdy = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    ax += adx
    ay += ady
    if ax - radius < 0:
        ax = radius
        adx = abs(adx)
    if ax + radius > WIDTH:
        ax = WIDTH - radius
        adx = -abs(adx)
    if ay - radius < 0:
        ay = radius
        ady = abs(ady)
    if ay + radius > HEIGHT:
        ay = HEIGHT - radius
        ady = -abs(ady)

    bx += bdx
    by += bdy
    if bx - radius < 0:
        bx = radius
        bdx = abs(bdx)
    if bx + radius > WIDTH:
        bx = WIDTH - radius
        bdx = -abs(bdx)
    if by - radius < 0:
        by = radius
        bdy = abs(bdy)
    if by + radius > HEIGHT:
        by = HEIGHT - radius
        bdy = -abs(bdy)

    screen.fill((10, 10, 10))
    pygame.draw.circle(screen, (255, 80, 80), (ax, ay), radius)
    pygame.draw.circle(screen, (80, 180, 255), (bx, by), radius)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Memeriksa `ax < 0` alih-alih `ax - radius < 0`. Titik tengah bisa
  masih di dalam jendela padahal setengah bola sudah di luar.
- Lupa satu variabel saat menyalin pemeriksaan untuk bola b, misalnya
  `bx += adx`. Kedua bola lalu memakai satu kecepatan yang sama.

## Soal 3: Ikuti mouse

**Soal.** Sebuah kotak bergerak menuju mouse, paling jauh `speed` pixel
per frame di setiap sumbu.

**Cara memikirkannya.** `gap_x = mx - rect.centerx` adalah seberapa jauh
mouse berada di kanan titik tengah kotak (negatif: di kiri). Kalau
selisihnya lebih besar dari satu langkah, ambil satu langkah menuju
mouse. Kalau lebih kecil, satu langkah akan melewati mouse, jadi
letakkan titik tengah tepat di mouse. Lakukan hal yang sama untuk y.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Follow Mouse")
clock = pygame.time.Clock()

rect = pygame.Rect(370, 270, 50, 50)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    mx, my = pygame.mouse.get_pos()
    gap_x = mx - rect.centerx
    gap_y = my - rect.centery

    # Far away: take one step. Close: land exactly on the mouse.
    if gap_x > speed:
        rect.x += speed
    elif gap_x < -speed:
        rect.x -= speed
    else:
        rect.centerx = mx

    if gap_y > speed:
        rect.y += speed
    elif gap_y < -speed:
        rect.y -= speed
    else:
        rect.centery = my

    screen.fill((20, 20, 20))
    pygame.draw.rect(screen, (255, 200, 50), rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Selalu mengambil satu langkah penuh, tanpa cabang `else`. Di dekat
  mouse, kotak melangkah melewatinya, lalu kembali, dan bergetar.
- Membandingkan dengan `rect.x` alih-alih `rect.centerx`. Kotak lalu
  berhenti dengan sudut kiri atasnya di mouse, bukan titik tengahnya.

## Tantangan: Ambil target

**Soal.** Menyentuh target mencetak `collected!` dan memindahkan target
ke tempat yang tidak bertumpuk dengan pemain.

**Cara memikirkannya.** `random.randint(a, b)` (Bab 13) memilih posisi
baru. Target harus muat di dalam jendela, jadi x-nya dari 0 sampai
`800 - target.width`. Untuk menghindari pemain, gunakan pola
tanya-sampai-valid dari Bab 18: terus pilih posisi baru sampai ada yang
tidak bertumpuk, lalu `break`.

**Solusi.**

```python
import random

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Collect Target")
clock = pygame.time.Clock()

player = pygame.Rect(370, 270, 50, 50)
target = pygame.Rect(100, 100, 40, 40)
speed = 5

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        player.x -= speed
    if keys[pygame.K_RIGHT]:
        player.x += speed
    if keys[pygame.K_UP]:
        player.y -= speed
    if keys[pygame.K_DOWN]:
        player.y += speed
    player.clamp_ip(screen.get_rect())

    if player.colliderect(target):
        print("collected!")
        # Pick positions until one does not overlap the player
        while True:
            target.x = random.randint(0, 800 - target.width)
            target.y = random.randint(0, 600 - target.height)
            if not target.colliderect(player):
                break

    screen.fill((20, 20, 30))
    pygame.draw.circle(screen, (255, 220, 0), target.center, target.width // 2)
    pygame.draw.rect(screen, (100, 200, 255), player)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Mengambil target sekali mencetak ini.

Output:

```text
collected!
```

**Kesalahan umum.**

- Memakai `random.randint(0, 800)` untuk x. Target lalu bisa muncul
  sebagian atau seluruhnya di luar jendela.
- Tidak memeriksa posisi baru terhadap pemain. Kalau target jatuh di
  bawah pemain, target terambil lagi di frame berikutnya, dan
  `collected!` tercetak dua kali untuk satu sentuhan.

## Selesai?

Lanjutkan ke [Bab 34a](34a-delta-time-and-a-player-class.html).
