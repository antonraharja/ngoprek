# 34. Menggerakkan benda

Bab 32 dan 33 membahas menggambar dan input. Bab ini menghubungkan
keduanya: objek yang bergerak, tetap di dalam jendela, memantul dari
dinding, dan saling bersentuhan.

## Posisi dan kecepatan

Untuk menggerakkan sebuah bentuk, simpan posisinya di variabel, ubah
sedikit di setiap frame, lalu gambar bentuk itu di posisi yang baru:

```python
x = 100
y = 100
dx = 3
dy = 2

# In the update step of the game loop:
x += dx
y += dy

# In the draw step:
pygame.draw.rect(screen, (255, 100, 0), (x, y, 40, 40))
```

`dx` dan `dy` (dibaca "delta x", "delta y": perubahan x dan y) adalah
**kecepatan**: seberapa jauh bentuk itu bergerak dalam satu frame. Pada
60 frame per detik, `dx` sebesar 3 menggerakkan bentuk 3 x 60 = 180
pixel per detik ke kanan. `dx` yang negatif menggerakkannya ke kiri.

## pygame.Rect

Sebuah persegi panjang di layar butuh empat angka: x, y, lebar dan
tinggi. Untuk tahu di mana tepi kanannya atau titik tengahnya, kamu
harus menjumlahkannya sendiri. Untuk tahu apakah dua persegi panjang
bertumpuk, kamu harus membandingkan keempat sisinya. pygame mengerjakan
itu untukmu dengan **`pygame.Rect`**, sebuah objek yang menyimpan empat
angka itu dan menghitung sisanya.

```python
rect = pygame.Rect(100, 200, 60, 60)
```

Argumennya adalah x, y, lebar dan tinggi, sama seperti di
`pygame.draw.rect`.

| Atribut        | Arti                                   |
|----------------|----------------------------------------|
| `rect.x`       | x tepi kiri                            |
| `rect.y`       | y tepi atas                            |
| `rect.width`   | lebar dalam pixel                      |
| `rect.height`  | tinggi dalam pixel                     |
| `rect.left`    | sama dengan `rect.x`                   |
| `rect.top`     | sama dengan `rect.y`                   |
| `rect.right`   | x tepi kanan (`x + width`)             |
| `rect.bottom`  | y tepi bawah (`y + height`)            |
| `rect.centerx` | x titik tengah                         |
| `rect.centery` | y titik tengah                         |
| `rect.center`  | `(centerx, centery)` sebagai tuple     |

Semuanya bisa dibaca dan semuanya bisa diisi nilai baru. Mengisi salah
satunya memindahkan seluruh persegi panjang dan ukurannya tetap:

```python
rect.x += 3              # move 3 pixels right
rect.right = 800         # move it so its right edge is at 800
rect.center = (400, 300) # move it so its center is at (400, 300)
```

`pygame.draw.rect` menerima `Rect` sebagai ganti tuple:

```python
pygame.draw.rect(screen, (255, 0, 0), rect)
```

`screen.get_rect()` memberi `Rect` seukuran jendela:
`Rect(0, 0, 800, 600)` untuk jendela 800x600.

### Rect menyimpan bilangan bulat

`Rect` hanya menyimpan bilangan bulat. Desimal yang kamu berikan hilang.
Ini `exercises/34/02-whole-numbers.py`:

```python
import pygame

rect = pygame.Rect(100, 100, 40, 40)
rect.x += 0.5
print(rect.x)
rect.x += 0.5
print(rect.x)
rect.x += 2.7
print(rect.x)

# A plain variable keeps the decimals
x = 100
x += 0.5
x += 0.5
x += 2.7
print(x)
print(round(x))
```

Di Windows (pygame-ce) program ini mencetak ini setelah banner.

Output:

```text
100
100
102
103.7
104
```

pygame-ce memotong desimalnya, jadi menambahkan 0.5 dua kali membuat
rect tetap di tempatnya. pygame di Ubuntu membulatkan, jadi tiga angka
pertamanya berbeda, tetapi desimalnya juga hilang di sana. Kecepatan 0.5
pixel per frame tidak pernah menggerakkan `Rect` sama sekali di Windows.

::: warn
Kalau sebuah posisi bisa punya desimal, simpan di variabelmu sendiri,
yang menyimpan desimal, lalu salin ke `Rect` setiap frame dengan
`rect.x = round(x)` dan `rect.y = round(y)`. Bab 34a memakai cara ini.
:::

## Tetap di dalam jendela

Objek yang bergerak bisa keluar dari jendela. Salah satu cara
mencegahnya adalah memeriksa setiap tepi dan mendorong rect kembali:

```python
if rect.left < 0:
    rect.left = 0
if rect.right > 800:
    rect.right = 800
if rect.top < 0:
    rect.top = 0
if rect.bottom > 600:
    rect.bottom = 600
```

`rect.left < 0` berarti tepi kiri sudah melewati sisi kiri jendela;
`rect.left = 0` mengembalikannya ke tepi.

`Rect` punya method yang melakukan keempat pemeriksaan itu:
**`clamp_ip`**. Method ini memindahkan rect secukupnya supaya berada di
dalam rect lain. (`ip` berarti "in place": method ini mengubah `rect`
itu sendiri.) Berikan rect jendela kepadanya:

```python
rect.clamp_ip(screen.get_rect())
```

## Memantul dari dinding

Bola memantul dengan berganti arah ketika mencapai dinding. Bergerak ke
kanan berarti `dx` positif; bergerak ke kiri berarti negatif.

```python
if rect.left < 0:
    rect.left = 0
    dx = abs(dx)     # go right
if rect.right > 800:
    rect.right = 800
    dx = -abs(dx)    # go left
if rect.top < 0:
    rect.top = 0
    dy = abs(dy)     # go down
if rect.bottom > 600:
    rect.bottom = 600
    dy = -abs(dy)    # go up
```

`abs(n)` memberi `n` tanpa tanda minusnya: `abs(-3)` dan `abs(3)`
sama-sama `3`. Jadi `abs(dx)` selalu kecepatan "ke kanan" dan `-abs(dx)`
selalu kecepatan "ke kiri".

Dua hal membuat pantulan ini andal. Bola dikembalikan ke tepi, jadi
tidak pernah tergambar setengah di luar. Dan arah yang baru ditetapkan,
bukan dibalik. `dx = -dx` biasa bisa macet: kalau bola masih melewati
dinding di frame berikutnya, arahnya dibalik lagi, kembali ke arah
dinding, dan bola bergetar di tepi.

## Tabrakan: `colliderect`

`a.colliderect(b)` bernilai `True` ketika rect `a` dan `b` bertumpuk:

```python
player = pygame.Rect(100, 100, 50, 50)
coin = pygame.Rect(120, 110, 30, 30)

if player.colliderect(coin):
    print("collected!")
```

Gunakan untuk mengetahui kapan pemain menyentuh koin, musuh, atau
dinding.

## Contoh lengkap: kotak yang tetap di dalam jendela

`exercises/34/03-touch-block.py` menggerakkan sebuah kotak dengan tombol
panah, menjaganya tetap di dalam jendela, dan membuatnya merah selama
menyentuh balok abu-abu.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Touch the block")
clock = pygame.time.Clock()

player = pygame.Rect(100, 270, 60, 60)
block = pygame.Rect(500, 200, 120, 200)
speed = 4

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # 2. Update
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

    if player.colliderect(block):
        color = (255, 60, 60)
    else:
        color = (80, 160, 255)

    # 3. Draw
    screen.fill((30, 30, 30))
    pygame.draw.rect(screen, (120, 120, 120), block)
    pygame.draw.rect(screen, color, player)

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/34/03-touch-block.py
```

Kotak itu bisa bergerak melewati balok; tidak ada yang menghentikannya
di sana. Kotak berubah merah selama keduanya bertumpuk.

::: try-this
Buka `exercises/34/01-bouncing-ball.py`. Buat sebuah bola memantul
sendiri di dalam jendela. Simpan sebuah `pygame.Rect` 40x40 untuk bola
dan mulai dengan `dx = 3` dan `dy = 2`. Di setiap frame, tambahkan `dx`
dan `dy` ke posisi rect, lalu gunakan pola pantul dari bab ini. Gambar
bola dengan `pygame.draw.circle(screen, color, ball.center, 20)`.
:::

## Pekerjaan Rumah

::: homework
### Soal 1: Penggerak yang dibatasi

Buka `exercises/34/homework/01-clamped-mover.py`. Sebuah kotak bergerak
dengan tombol panah. Kotak itu tidak boleh keluar dari jendela. Tulis
dulu keempat pemeriksaan `if`, jalankan, lalu ganti dengan `clamp_ip`
dan periksa bahwa hasilnya sama.

### Soal 2: Dua bola

Buka `exercises/34/homework/02-two-balls.py`. Dua bola mulai di posisi
berbeda dengan kecepatan berbeda. Keduanya memantul sendiri dari
keempat dinding. Setiap bola punya warna berbeda. Bola-bola itu adalah
lingkaran yang disimpan sebagai titik tengah dan jari-jari, bukan
sebagai `Rect`.

### Soal 3: Ikuti mouse

Buka `exercises/34/homework/03-follow-mouse.py`. Sebuah kotak bergerak
menuju posisi mouse. Kotak tidak melompat ke mouse; kotak bergerak
paling jauh `speed` pixel per frame di sumbu x dan paling jauh `speed`
di sumbu y, dan berhenti ketika sampai. Petunjuk: hitung selisih antara
posisi mouse dan titik tengah kotak, pertama untuk x, lalu untuk y.

### Tantangan: Ambil target

Buka `exercises/34/homework/04-collect-target.py`. Sebuah kotak pemain
bergerak dengan tombol panah dan tetap di dalam jendela. Sebuah target
digambar di suatu tempat di jendela. Ketika rect pemain bertumpuk dengan
rect target, cetak `collected!` dan pindahkan target ke posisi acak yang
baru. Posisi baru itu tidak boleh bertumpuk dengan pemain, karena kalau
begitu target akan langsung terambil lagi.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](34-moving-things-solutions.html).

Lalu lanjutkan ke [Bab 34a](34a-delta-time-and-a-player-class.html):
bergerak dengan kecepatan yang sama di setiap komputer, dan kelas
`Player`.
