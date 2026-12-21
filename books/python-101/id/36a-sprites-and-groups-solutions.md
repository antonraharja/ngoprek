# 36a. Sprite dan group: Solusi pekerjaan rumah

Jalankan solusi dari folder kerjamu dengan path dari baris `Run with:`
di file-nya, misalnya:

```bash
python exercises/36/homework/solutions/04-coin-sprites.py
```

## Soal 1: Sprite koin

**Soal.** Kelas sprite `Coin`, 10 koin di sebuah group, dan jumlahnya di
layar.

**Cara memikirkannya.** Sebuah sprite hanya butuh `super().__init__()`,
`self.image` dan `self.rect`; koin ini tidak bergerak, jadi tidak butuh
`update`. Group yang mengerjakan penggambaran. `for _ in range(10)`
mengulang sepuluh kali; `_` adalah nama untuk variabel loop yang tidak
kamu pakai.

**Solusi.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Coin sprites")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coins = pygame.sprite.Group()
for _ in range(10):
    x = random.randint(20, WIDTH - 20)
    y = random.randint(60, HEIGHT - 20)
    coins.add(Coin(coin_image, x, y))

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    coins.draw(screen)
    text = font.render(f"Coins: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Posisi acaknya menjaga titik tengah koin paling sedikit 20 pixel dari
tepi, dan di bawah baris teks.

**Kesalahan umum.**

- Tidak menulis `super().__init__()`. `coins.add(...)` lalu berhenti
  dengan `AttributeError: 'Coin' object has no attribute '_Sprite__g'`.
- Menamai attribute gambar `self.picture` atau rect-nya `self.box`.
  `Group.draw` mencari tepat `image` dan `rect`.

## Soal 2: Klik koinnya

**Soal.** Klik pada sebuah koin menghapusnya dan memutar suara.

**Cara memikirkannya.** Saat klik kiri, telusuri koin-koinnya dan
tanyakan ke rect setiap koin apakah klik itu ada di dalamnya, dengan
`collidepoint`. Koin yang memuat klik itu dihapus dengan `kill()`.
Lakukan loop pada `coins.sprites()`, sebuah salinan list, supaya
penghapusan sprite tidak mengganggu loop. Saat `len(coins)` bernilai 0,
semua koin sudah habis.

**Solusi.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Coin(pygame.sprite.Sprite):
    def __init__(self, image, x, y):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(center=(x, y))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Click the coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")
coins = pygame.sprite.Group()
for _ in range(10):
    x = random.randint(20, WIDTH - 20)
    y = random.randint(60, HEIGHT - 20)
    coins.add(Coin(coin_image, x, y))

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            # sprites() gives a list copy, so kill() inside the loop is safe
            for coin in coins.sprites():
                if coin.rect.collidepoint(event.pos):
                    coin.kill()
                    coin_sound.play()

    screen.fill((30, 30, 30))
    coins.draw(screen)
    text = font.render(f"Coins: {len(coins)}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    if len(coins) == 0:
        done = font.render("All gone!", True, (255, 220, 0))
        screen.blit(done, done.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Memakai `spritecollide` untuk mouse. Fungsi itu butuh sprite dengan
  rect, bukan titik. `collidepoint` adalah pengecekan untuk titik.
- Memanggil `coins.remove(coin)` dan mengira koin itu juga hilang dari
  group lain. `kill()` menghapusnya dari setiap group.

## Tantangan: Koin yang terlewat

**Soal.** Koin yang jatuh keluar mengurangi satu nyawa; tiga nyawa, lalu
Game Over.

**Cara memikirkannya.** Di contoh, koin yang jatuh keluar memanggil
`kill()` di `update`-nya sendiri, dan game loop tidak pernah tahu. Pindahkan
pengecekan itu ke game loop: setelah `coins.update(dt)`, telusuri
`coins.sprites()`, dan untuk setiap koin yang bagian atasnya sudah di bawah
jendela, hapus koin itu dan kurangi satu nyawa. Flag `game_over` dari
Bab 35 menghentikan munculnya koin baru dan gerakan.

**Solusi.**

```python
import random

import pygame

WIDTH = 800
HEIGHT = 600


class Player(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect(midbottom=(WIDTH // 2, HEIGHT - 10))
        self.x = self.rect.x    # exact position, can have decimals
        self.speed = 400        # pixels per second

    def update(self, dt, keys):
        if keys[pygame.K_LEFT]:
            self.x -= self.speed * dt
        if keys[pygame.K_RIGHT]:
            self.x += self.speed * dt
        # Stay inside the window
        if self.x < 0:
            self.x = 0
        if self.x > WIDTH - self.rect.width:
            self.x = WIDTH - self.rect.width
        self.rect.x = round(self.x)


class FallingCoin(pygame.sprite.Sprite):
    def __init__(self, image):
        super().__init__()
        self.image = image
        self.rect = image.get_rect()
        self.rect.x = random.randint(0, WIDTH - self.rect.width)
        self.rect.bottom = 0            # start just above the window
        self.y = self.rect.y
        self.speed = random.randint(100, 250)

    def update(self, dt):
        self.y += self.speed * dt
        self.rect.y = round(self.y)


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Falling coins")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 36)
big_font = pygame.font.Font(None, 96)

player_image = pygame.image.load("exercises/36/player.png").convert_alpha()
coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")

player = Player(player_image)
players = pygame.sprite.Group(player)
coins = pygame.sprite.Group()

score = 0
lives = 3
game_over = False
spawn_timer = 0.0       # seconds until the next coin

running = True
while running:
    dt = clock.tick(60) / 1000

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    if not game_over:
        # A new coin every 0.6 seconds
        spawn_timer -= dt
        if spawn_timer <= 0:
            coins.add(FallingCoin(coin_image))
            spawn_timer = 0.6

        keys = pygame.key.get_pressed()
        player.update(dt, keys)
        coins.update(dt)

        # Coins that touch the player: removed from the group, one point each
        caught = pygame.sprite.spritecollide(player, coins, True)
        for coin in caught:
            score += 1
            coin_sound.play()

        # Coins that fell out of the window: removed, one life each
        for coin in coins.sprites():
            if coin.rect.top > HEIGHT:
                coin.kill()
                lives -= 1
        if lives <= 0:
            lives = 0
            game_over = True

    screen.fill((20, 20, 40))
    coins.draw(screen)
    players.draw(screen)
    text = font.render(f"Score: {score}   Lives: {lives}", True, (255, 255, 255))
    screen.blit(text, (10, 10))
    if game_over:
        over = big_font.render("Game Over", True, (255, 80, 80))
        screen.blit(over, over.get_rect(center=(WIDTH // 2, HEIGHT // 2)))
    pygame.display.flip()

pygame.quit()
```

**Kesalahan umum.**

- Mengurangi nyawa di `FallingCoin.update`. Koin tidak bisa mengubah
  variabel `lives` milik game loop (Bab 21: menugaskan nilai ke sebuah
  nama di dalam method membuatnya lokal).
- Memeriksa `coin.rect.bottom > HEIGHT`. Pada saat itu koin masih
  terlihat separuh; `rect.top > HEIGHT` berarti koin sudah hilang
  seluruhnya.

## Selesai?

Proyek terakhir adalah
[Kumpulkan Semua Koin](project-06a-collect-all-coins.html).
