# 34a. Delta time dan kelas Player: Solusi pekerjaan rumah

Jalankan solusi dari folder kerjamu dengan path dari baris `Run with:`
di file-nya, misalnya:

```bash
python exercises/34/homework/solutions/05-dt-ball.py
```

## Soal 1: Bola dengan delta time

**Soal.** Sebuah bola yang bergerak dalam pixel per detik dan memantul
dari tepi.

**Cara memikirkannya.** Kerjakan semuanya dengan posisi tepat `x`, `y`:
gerakkan sejauh `vx * dt` dan `vy * dt`, periksa tepinya, dan baru di
akhir salin ke rect. `x` dan `y` adalah sudut kiri atas bola 40x40, jadi
tepi kanan tercapai ketika `x` lebih besar dari `800 - 40`.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Delta time ball")
clock = pygame.time.Clock()

x = 380.0
y = 280.0
vx = 240    # pixels per second, along x
vy = 160    # pixels per second, along y
ball = pygame.Rect(round(x), round(y), 40, 40)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    x += vx * dt
    y += vy * dt

    # x and y are the top-left corner; the ball is 40 pixels wide and tall
    if x < 0:
        x = 0
        vx = abs(vx)
    if x > 800 - 40:
        x = 800 - 40
        vx = -abs(vx)
    if y < 0:
        y = 0
        vy = abs(vy)
    if y > 600 - 40:
        y = 600 - 40
        vy = -abs(vy)

    ball.x = round(x)
    ball.y = round(y)

    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 200, 0), ball.center, 20)
    pygame.display.flip()

pygame.quit()
```

**Kesalahan umum.**

- Menggerakkan rect dengan `ball.x += vx * dt`. Rect membuang desimal:
  pada 60 fps langkah 240 x 0.016 = 3.84 pixel menjadi 3 di Windows dan
  4 di Ubuntu, jadi kecepatannya salah dan berbeda antar sistem.
- Memeriksa tepi pada `ball` tetapi mengubah `x`. Rect masih menyimpan
  posisi frame sebelumnya, jadi pemeriksaannya selalu terlambat satu
  frame.

## Soal 2: Kelas Ball

**Soal.** Kelas `Ball` dengan `update` dan `draw`, dan tiga bola dalam
sebuah list.

**Cara memikirkannya.** Semua yang di solusi dua bola Bab 34 disimpan di
variabel terpisah (`ax`, `ay`, `adx`, ...) menjadi attribute: `self.x`,
`self.y`, `self.vx`, `self.vy`. Kode pantul ditulis sekali, di `update`,
dan berlaku untuk setiap bola, karena `self` adalah bola mana pun yang
method-nya dipanggil.

**Solusi.**

```python
import pygame

WIDTH = 800
HEIGHT = 600


class Ball:
    def __init__(self, x, y, vx, vy, color):
        self.x = x          # center, can have decimals
        self.y = y
        self.vx = vx        # pixels per second
        self.vy = vy
        self.color = color
        self.radius = 20

    def update(self, dt):
        self.x += self.vx * dt
        self.y += self.vy * dt
        if self.x - self.radius < 0:
            self.x = self.radius
            self.vx = abs(self.vx)
        if self.x + self.radius > WIDTH:
            self.x = WIDTH - self.radius
            self.vx = -abs(self.vx)
        if self.y - self.radius < 0:
            self.y = self.radius
            self.vy = abs(self.vy)
        if self.y + self.radius > HEIGHT:
            self.y = HEIGHT - self.radius
            self.vy = -abs(self.vy)

    def draw(self, surface):
        center = (round(self.x), round(self.y))
        pygame.draw.circle(surface, self.color, center, self.radius)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Ball class")
clock = pygame.time.Clock()

balls = [
    Ball(200, 150, 240, 180, (255, 80, 80)),
    Ball(600, 400, -180, 300, (80, 180, 255)),
    Ball(400, 300, 120, -240, (120, 220, 120)),
]

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    for ball in balls:
        ball.update(dt)

    screen.fill((10, 10, 10))
    for ball in balls:
        ball.draw(screen)
    pygame.display.flip()

pygame.quit()
```

List-nya memakai satu baris per bola supaya setiap bola mudah dibaca dan
diubah.

**Kesalahan umum.**

- Lupa `self.` di dalam method, misalnya `x += vx * dt`. Itu memberi
  `UnboundLocalError` atau `NameError`, karena `x` bukan variabel di
  dalam method itu.
- Menggambar di dalam `update`. Memang jalan, tetapi layar diisi warna
  setelah langkah update dan bola-bolanya tertimpa. Pisahkan
  menggerakkan dan menggambar ke method yang berbeda, dipanggil di
  langkah update dan langkah draw.

## Tantangan: Lari cepat

**Soal.** Tahan Shift kiri untuk bergerak dua kali lebih cepat dengan
warna berbeda.

**Cara memikirkannya.** `update` sudah menerima `keys`, jadi kelas itu
bisa memeriksa `keys[pygame.K_LSHIFT]` sendiri. Jangan ubah
`self.speed`: itu kecepatan normal dan harus tetap sama. Hitung
kecepatan untuk frame ini di variabel lokal `speed` dan pakai itu untuk
keempat gerakan.

**Solusi.**

```python
import pygame


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # normal speed, pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

    def update(self, dt, keys, area):
        if keys[pygame.K_LSHIFT]:
            speed = self.speed * 2
            self.color = (255, 160, 60)
        else:
            speed = self.speed
            self.color = (80, 160, 255)

        if keys[pygame.K_LEFT]:
            self.x -= speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += speed * dt
        if keys[pygame.K_UP]:
            self.y -= speed * dt
        if keys[pygame.K_DOWN]:
            self.y += speed * dt
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)
        # Keep the player inside area, and copy the fixed position back
        if not area.contains(self.rect):
            self.rect.clamp_ip(area)
            self.x = self.rect.x
            self.y = self.rect.y

    def draw(self, surface):
        pygame.draw.rect(surface, self.color, self.rect)


pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Sprint")
clock = pygame.time.Clock()

player = Player(380, 280)

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    keys = pygame.key.get_pressed()
    player.update(dt, keys, screen.get_rect())

    screen.fill((30, 30, 30))
    player.draw(screen)
    pygame.display.flip()

pygame.quit()
```

**Kesalahan umum.**

- Menggandakan dengan `self.speed = self.speed * 2` selama Shift
  ditahan. Itu menggandakan kecepatan lagi di setiap frame: setelah
  setengah detik pemain terlalu cepat untuk dilihat.
- Memakai `KEYDOWN` untuk Shift. Lari cepat berlangsung selama tombol
  ditahan, dan itu tugas `get_pressed`.

## Selesai?

Berikutnya [Bab 35](35-score-and-text.html).
