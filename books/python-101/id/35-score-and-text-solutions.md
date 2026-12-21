# 35. Skor dan teks: Solusi pekerjaan rumah

Jalankan solusi dari folder kerjamu dengan path dari baris `Run with:`
di file-nya, misalnya:

```bash
python exercises/35/homework/solutions/01-score-display.py
```

## Coba ini: Skor klik

**Cara berpikir.** Tiga bagian, satu di setiap langkah loop:
tambah `score` di event loop, render dan blit skor di langkah draw, dan
blit `Done!` hanya `if score >= 5`.

**Salah satu jawaban** untuk langkah event dan draw:

```python
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                score += 1

    screen.fill((20, 20, 40))
    score_text = font.render(f"Score: {score}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))

    if score >= 5:
        done_text = font.render("Done!", True, (255, 220, 0))
        screen.blit(done_text, done_text.get_rect(center=(400, 300)))
```

**Kesalahan umum.**

- `if score == 5`. Itu juga jalan, tetapi `>= 5` membuat `Done!` tetap
  di layar ketika pemain terus mengklik.

## Soal 1: Tampilan skor

**Soal.** Sebuah angka di layar yang diubah oleh tombol panah atas dan
bawah, tidak pernah kurang dari 0.

**Cara berpikir.** Satu variabel angka, dua pemeriksaan `KEYDOWN`.
Render angkanya di setiap frame, supaya layar menampilkan nilai baru di
frame berikutnya.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Score Display")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 72)

value = 0

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_UP:
                value += 1
            if event.key == pygame.K_DOWN:
                value = max(0, value - 1)

    screen.fill((20, 20, 40))
    text = font.render(str(value), True, (255, 255, 255))
    screen.blit(text, (10, 10))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

`max(0, value - 1)` memberi yang lebih besar dari `0` dan `value - 1`,
jadi nilainya tidak pernah kurang dari 0 tanpa `if` terpisah.

**Kesalahan umum.**

- Memakai `get_pressed` untuk tombol panah. Nilainya `True` di setiap
  frame selama tombol ditahan, jadi tekanan singkat pun menambah
  beberapa. `KEYDOWN` terjadi sekali per tekanan.
- `font.render(value, ...)` dengan angkanya langsung. `render` butuh
  string: `str(value)`.

## Soal 2: Hitung mundur

**Soal.** Hitung mundur dari 10 sampai 0 dengan `dt`, lalu tampilkan
`Time's up!`.

**Cara berpikir.** `time_left` mulai dari `10.0` dan berkurang
`dt` di setiap frame. Nilainya tidak akan tepat jatuh di 0, jadi ketika
kurang dari 0, ubah menjadi 0; sejak itu, pemeriksaan
`if time_left > 0` menghentikan hitungan. Di layar,
`math.ceil(time_left)` menampilkan `10` selama detik pertama, `9`
selama detik berikutnya, dan seterusnya, dan `0` setelah waktu habis.

**Solusi.**

```python
import math

import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Countdown")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 120)
small_font = pygame.font.Font(None, 48)

time_left = 10.0

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if time_left > 0:
        time_left -= dt
        if time_left < 0:
            time_left = 0

    screen.fill((20, 20, 40))

    seconds = math.ceil(time_left)
    number = font.render(str(seconds), True, (255, 255, 255))
    screen.blit(number, number.get_rect(center=(400, 260)))

    if time_left == 0:
        message = small_font.render("Time's up!", True, (255, 100, 100))
        screen.blit(message, message.get_rect(center=(400, 360)))

    pygame.display.flip()

pygame.quit()
```

**Kesalahan umum.**

- Menampilkan `int(time_left)` alih-alih `math.ceil(time_left)`. `int`
  memotong desimal, jadi `9.98` tampil `9`: hitung mundur mulai dari 9
  dan menampilkan 0 selama seluruh detik terakhir.
- Menghitung frame dan menganggap ada 60 per detik. Di komputer yang
  lebih lambat, hitung mundurnya lebih lama dari 10 detik. `dt` mengukur
  waktu sebenarnya.
- Tidak berhenti di 0, jadi angkanya terus ke `-1`, `-2`, ...

## Soal 3: Tombol terakhir

**Soal.** Pesan di tengah yang menampilkan nama tombol terakhir yang
ditekan.

**Cara berpikir.** Pesannya adalah variabel string. Event loop
mengubahnya; langkah draw merender apa pun isinya dan menempatkan
hasilnya di tengah. Karena rect dibuat dari teks yang dirender di setiap
frame, posisi tengahnya benar untuk panjang berapa pun.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Last Key")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 64)

message = "Press a key"

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            message = f"Last key: {pygame.key.name(event.key)}"

    screen.fill((20, 20, 40))
    text = font.render(message, True, (255, 255, 255))
    text_rect = text.get_rect(center=screen.get_rect().center)
    screen.blit(text, text_rect)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Merender teks sekali sebelum loop. Surface-nya lalu tidak pernah
  berubah, tombol apa pun yang ditekan.
- Menempatkan di tengah dengan `(400, 300)` sebagai sudut kiri atas:
  `screen.blit(text, (400, 300))` meletakkan awal teks di tengah, jadi
  teksnya bergeser ke kanan.

## Tantangan: Tiga nyawa

**Soal.** Hindari tiga musuh yang mengejar pemain; tiga nyawa; skornya
adalah waktu bertahan.

**Cara berpikir.** Tulis `Enemy` seperti `Player`: posisi tepat
`self.x`, `self.y`, sebuah rect, dan method `update` dan `draw`. Di
setiap frame, musuh membandingkan titik tengahnya dengan titik tengah
pemain dan mengambil langkah sejauh `speed * dt` ke arahnya, di setiap
sumbu. Kalau jarak di sebuah sumbu satu langkah atau kurang, musuh tidak
melangkah di sumbu itu; kalau tidak, musuh akan melewati titik tengah,
mundur lagi, dan bergetar satu atau dua pixel.

Muncul ulang memakai pola bertanya-sampai-valid lagi: pilih tempat
acak di bawah baris-baris teks, dan kalau rect musuh menyentuh zona aman di sekitar pemain, pilih lagi.
Method yang sama menempatkan setiap musuh di awal, jadi tidak ada musuh
yang mulai di atas pemain juga.

**Solusi.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Player:
    def __init__(self, x, y):
        self.x = x              # exact position, can have decimals
        self.y = y
        self.speed = 300        # pixels per second
        self.rect = pygame.Rect(round(x), round(y), 40, 40)
        self.color = (80, 160, 255)

    def update(self, dt, keys, area):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        if keys[pygame.K_UP]:
            self.y -= self.speed * dt
        if keys[pygame.K_DOWN]:
            self.y += self.speed * dt
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)
        # Keep the player inside area, and copy the fixed position back
        if not area.contains(self.rect):
            self.rect.clamp_ip(area)
            self.x = self.rect.x
            self.y = self.rect.y

    def draw(self, surface):
        pygame.draw.rect(surface, self.color, self.rect)


class Enemy:
    def __init__(self, player_rect):
        self.speed = 100        # pixels per second
        self.rect = pygame.Rect(0, 0, 40, 40)
        self.respawn(player_rect)

    def respawn(self, player_rect):
        # A rect 150 pixels bigger than the player on every side
        safe_zone = player_rect.inflate(300, 300)
        # Pick places until one is outside the safe zone; y starts at 80,
        # under the two text lines
        while True:
            self.x = random.randint(0, WIDTH - self.rect.width)
            self.y = random.randint(80, HEIGHT - self.rect.height)
            self.rect.x = self.x
            self.rect.y = self.y
            if not self.rect.colliderect(safe_zone):
                break

    def update(self, dt, player_rect):
        step = self.speed * dt
        # Step only when the gap is larger than one step, so the enemy
        # does not jump back and forth over the player's center
        gap_x = player_rect.centerx - self.rect.centerx
        gap_y = player_rect.centery - self.rect.centery
        if gap_x > step:
            self.x += step
        elif gap_x < -step:
            self.x -= step
        if gap_y > step:
            self.y += step
        elif gap_y < -step:
            self.y -= step
        self.rect.x = round(self.x)
        self.rect.y = round(self.y)

    def draw(self, surface):
        pygame.draw.rect(surface, (220, 50, 50), self.rect)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Three Lives")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player = Player(380, 280)
enemies = []
for _ in range(3):
    enemies.append(Enemy(player.rect))
lives = 3
survived = 0.0          # seconds
game_over = False

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_ESCAPE:
                running = False

    if not game_over:
        survived += dt
        keys = pygame.key.get_pressed()
        player.update(dt, keys, screen.get_rect())
        for enemy in enemies:
            enemy.update(dt, player.rect)
            if enemy.rect.colliderect(player.rect):
                lives -= 1
                enemy.respawn(player.rect)
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    for enemy in enemies:
        enemy.draw(screen)
    player.draw(screen)

    score_text = font.render(f"Score: {int(survived)}", True, (255, 255, 255))
    screen.blit(score_text, (10, 10))
    lives_text = font.render(f"Lives: {lives}", True, (255, 200, 200))
    screen.blit(lives_text, (10, 44))

    if game_over:
        over_text = big_font.render("Game Over", True, (255, 80, 80))
        screen.blit(over_text, over_text.get_rect(center=(WIDTH // 2, HEIGHT // 2)))

    pygame.display.flip()

pygame.quit()
```

Musuh-musuh disimpan di sebuah list, dan game loop meng-update dan
menggambar masing-masing. Beberapa musuh bisa menyentuh pemain di frame
yang sama; masing-masing mengambil satu nyawa. `lives = 0` setelah
pemeriksaan mencegah tampilan menunjukkan angka negatif dalam kasus itu.

**Kesalahan umum.**

- Memunculkan ulang di tempat yang benar-benar acak. Musuh bisa muncul
  di atas pemain dan langsung mengambil nyawa kedua.
- Memakai `elif` untuk langkah y setelah langkah x. Musuh lalu hanya
  bergerak di sumbu x sampai sejajar dengan pemain, baru kemudian di
  sumbu y.
- Menambah `survived` setelah `game_over`. Skornya terus bertambah di
  layar Game Over.

## Selesai?

Berikutnya proyek [Pengumpul Koin](project-06-coin-collector.html), lalu
[Bab 36](36-images-sound-and-sprites.html).
