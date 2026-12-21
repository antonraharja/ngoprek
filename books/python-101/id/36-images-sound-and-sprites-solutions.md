# 36. Gambar, suara, dan game state: Solusi pekerjaan rumah

Jalankan solusi dari folder kerjamu dengan path dari baris `Run with:`
di file-nya, misalnya:

```bash
python exercises/36/homework/solutions/01-coin-row.py
```

Gambar dan suara dimuat dengan path yang diawali `exercises/36/`, jadi
perintahnya harus dijalankan di folder kerja.

## Coba ini: Escape hanya di layar judul

**Cara berpikir.** Arti sebuah tombol bergantung pada state,
seperti Space. Tambahkan pemeriksaan `KEYDOWN` kedua untuk Escape di
event loop, dan akhiri program hanya saat `state == "title"`. Di state
lain pemeriksaan itu tidak cocok dengan apa pun, jadi Escape tidak
melakukan apa-apa.

**Salah satu jawaban** untuk langkah event:

```python
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN and event.key == pygame.K_SPACE:
            if state == "title":
                score = 0
                time_left = ROUND_TIME
                state = "play"
            elif state == "play":
                score += 1
            elif state == "game_over":
                state = "title"
        if event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE:
            if state == "title":
                running = False
```

**Kesalahan umum.**

- Menaruh pemeriksaan Escape di dalam pemeriksaan Space. `event.key`
  tidak bisa bernilai kedua tombol sekaligus, jadi kodenya tidak pernah
  berjalan.
- Menulis `pygame.quit()` di pemeriksaan Escape. Loop lalu tetap
  berjalan dan langkah menggambar berikutnya gagal; atur
  `running = False` dan biarkan loop berakhir.

## Soal 1: Deretan koin

**Soal.** Gambar koin 10 kali berderet, dengan jarak 10 pixel.

**Cara berpikir.** Setiap koin dimulai selebar satu koin ditambah
10 pixel di sebelah kanan koin sebelumnya. Hitung langkah itu sekali
dari `get_width()`; lalu koin nomor `i` ada di `x = 20 + i * step`,
dengan `i` dari 0 sampai 9.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Coin row")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
step = coin_image.get_width() + 10

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((30, 30, 30))
    for i in range(10):
        screen.blit(coin_image, (20 + i * step, 20))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Memuat gambar di dalam loop `for` atau game loop. Program tetap
  jalan, tetapi membaca file sampai 600 kali per detik.
- Menulis langkahnya 40 secara manual. Kalau `coin.png` diganti dengan
  gambar yang lebih besar, koin-koinnya saling tumpang tindih.

## Soal 2: Suara klik dan koin

**Soal.** Setiap klik kiri memutar suara dan meninggalkan koin di posisi
mouse saat itu.

**Cara berpikir.** Klik terjadi di event loop, tetapi koin harus
digambar di setiap frame. Jadi event loop menyimpan setiap posisi di
sebuah list, dan langkah menggambar menelusuri list itu.
`get_rect(center=pos)` menaruh titik tengah setiap koin di posisi
kliknya.

**Solusi.**

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Click sound and coins")
clock = pygame.time.Clock()

coin_image = pygame.image.load("exercises/36/coin.png").convert_alpha()
coin_sound = pygame.mixer.Sound("exercises/36/coin.wav")
positions = []

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            coin_sound.play()
            positions.append(event.pos)

    screen.fill((30, 30, 30))
    for pos in positions:
        screen.blit(coin_image, coin_image.get_rect(center=pos))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

**Kesalahan umum.**

- Mem-blit koin di dalam event loop. Koin hanya tampil selama satu
  frame; `screen.fill` berikutnya menghapusnya.
- `screen.blit(coin_image, pos)`. Itu menaruh sudut kiri atas koin di
  posisi klik, jadi koin berada di bawah kanan mouse.

## Tantangan: Jeda

**Soal.** P berpindah antara bermain dan state baru, paused.

**Cara berpikir.** Tambahkan state baru di tiga tempat yang
dipengaruhi state: event (P saat bermain pindah ke paused, P saat
paused pindah ke play), update (tidak ada; waktu hanya berkurang di
state play, jadi sudah otomatis berhenti), dan langkah menggambar
(layar jeda). Space di state paused tidak cocok dengan cabang `if` mana
pun, jadi tidak melakukan apa-apa.

**Solusi.**

```python
import pygame

WIDTH = 800
HEIGHT = 600
ROUND_TIME = 5          # seconds


def draw_centered(surface, font, text, y):
    image = font.render(text, True, (255, 255, 255))
    surface.blit(image, image.get_rect(center=(WIDTH // 2, y)))


pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Game states")
clock = pygame.time.Clock()
font = pygame.font.Font(None, 48)

state = "title"
score = 0
time_left = 0.0

running = True
while running:
    dt = clock.tick(60) / 1000

    # 1. Events: what a key does depends on the state
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN and event.key == pygame.K_SPACE:
            if state == "title":
                score = 0
                time_left = ROUND_TIME
                state = "play"
            elif state == "play":
                score += 1
            elif state == "game_over":
                state = "title"
        if event.type == pygame.KEYDOWN and event.key == pygame.K_p:
            if state == "play":
                state = "paused"
            elif state == "paused":
                state = "play"

    # 2. Update: only the play state changes anything
    if state == "play":
        time_left -= dt
        if time_left <= 0:
            state = "game_over"

    # 3. Draw: each state has its own screen
    screen.fill((20, 20, 40))
    if state == "title":
        draw_centered(screen, font, "Space Race", 250)
        draw_centered(screen, font, "Press Space to start", 330)
    elif state == "play":
        draw_centered(screen, font, f"Press Space! Score: {score}", 250)
        draw_centered(screen, font, f"Time: {time_left:.1f}", 330)
    elif state == "game_over":
        draw_centered(screen, font, f"Game over. Score: {score}", 250)
        draw_centered(screen, font, "Press Space for the title", 330)
    elif state == "paused":
        draw_centered(screen, font, "Paused", 250)
        draw_centered(screen, font, "Press P to go on", 330)

    # 4. Show
    pygame.display.flip()

pygame.quit()
```

**Kesalahan umum.**

- Menulis pengecekan P dengan dua `if` terpisah: `if state == "play":
  state = "paused"` lalu `if state == "paused": state = "play"`.
  `if` kedua langsung melihat state yang baru dan mengembalikannya, jadi
  game tidak pernah terjeda. Pakai `elif`.
- Mengatur `time_left = ROUND_TIME` saat keluar dari jeda. Ronde jadi
  dimulai dari awal, bukan dilanjutkan.

## Selesai?

Lanjut ke [Bab 36a](36a-sprites-and-groups.html).
