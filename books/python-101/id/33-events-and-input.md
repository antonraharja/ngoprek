# 33. Event dan input

Game yang mengabaikan keyboard dan mouse hanyalah gambar bergerak. Bab
ini menunjukkan bagaimana pygame mengumpulkan input dan bagaimana
program kamu bereaksi terhadapnya.

## Event queue

Setiap kali sesuatu terjadi (tombol ditekan, mouse diklik, pemain
menutup jendela), pygame menyimpan sebuah **event** di sebuah antrean
yang disebut **event queue**. Di setiap frame, `pygame.event.get()`
mengambil semua event yang menunggu dari antrean dan mengembalikannya
sebagai list. Kamu menjalankan loop pada list itu dan memeriksa
attribute `.type` setiap event:

```python
for event in pygame.event.get():
    if event.type == pygame.QUIT:
        running = False
```

Panggil `pygame.event.get()` sekali di setiap frame. Program yang
berhenti membaca event juga berhenti menjawab sistem operasi: tombol X
tidak bereaksi, Windows menambahkan **(Not Responding)** ke title bar,
dan Ubuntu menampilkan dialog yang mengatakan program tidak merespons.
Loop `while` panjang di dalam game loop atau pemanggilan `input()` di
dalam game loop menyebabkan hal ini.

## Event keyboard: KEYDOWN dan KEYUP

`pygame.KEYDOWN` terjadi **sekali** saat sebuah tombol ditekan.
`pygame.KEYUP` terjadi **sekali** saat tombol itu dilepas. Untuk
keduanya, `event.key` menyatakan tombol mana. `event.key` adalah angka,
dan untuk beberapa tombol angkanya sangat besar (panah kiri adalah
`1073741904`), jadi cetak dengan `pygame.key.name(event.key)`, yang
memberikan nama yang mudah dibaca seperti `left` atau `space`.

Ini `exercises/33/02-key-events.py`:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Key events")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            print(f"pressed: {pygame.key.name(event.key)}")
            if event.key == pygame.K_SPACE:
                print("jump")
            if event.key == pygame.K_ESCAPE:
                running = False
        if event.type == pygame.KEYUP:
            print(f"released: {pygame.key.name(event.key)}")

    screen.fill((30, 30, 30))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/33/02-key-events.py
```

Klik jendelanya supaya jendela itu menerima keyboard, lalu tekan dan
lepas panah kiri, tombol spasi, dan tombol A, lalu tekan Escape.
Jendela itu harus jadi jendela yang aktif: tekanan tombol masuk ke
jendela mana pun yang sedang aktif, dan terminal adalah jendela yang
lain.

Output:

```text
pressed: left
released: left
pressed: space
jump
released: space
pressed: a
released: a
pressed: escape
```

Untuk memeriksa tombol tertentu, bandingkan `event.key` dengan
konstanta bernama:

| Konstanta         | Tombol       |
|-------------------|--------------|
| `pygame.K_LEFT`   | Panah kiri   |
| `pygame.K_RIGHT`  | Panah kanan  |
| `pygame.K_UP`     | Panah atas   |
| `pygame.K_DOWN`   | Panah bawah  |
| `pygame.K_SPACE`  | Spasi        |
| `pygame.K_RETURN` | Enter        |
| `pygame.K_ESCAPE` | Escape       |
| `pygame.K_a`      | Tombol A     |
| `pygame.K_z`      | Tombol Z     |
| `pygame.K_0`      | Tombol 0     |
| `pygame.K_9`      | Tombol 9     |

Konstanta huruf ditulis dengan huruf kecil: `pygame.K_a` sampai
`pygame.K_z`.

::: try-this
Buka `exercises/33/01-print-key.py`. Di event loop, tambahkan handler
`KEYDOWN` yang mencetak nama dan angkanya:
`f"pressed: {pygame.key.name(event.key)} {event.key}"`. Jalankan dan
tekan beberapa huruf dan tombol panah. Lalu tahan satu tombol selama
dua detik: berapa baris yang tercetak?
:::

`KEYDOWN` terjadi sekali per tekan. Event ini tidak berulang selama
tombol ditahan. Itu cocok untuk aksi sekali jalan seperti melompat,
menembak, atau membuka menu. Di contoh tadi, `print("jump")` mewakili
kode yang akan dijalankan game sungguhan.

## Tombol yang ditahan: `pygame.key.get_pressed()`

Untuk gerakan, satu event per tekan tidak cukup. Karakter harus terus
bergerak selama pemain menahan tombol. `pygame.key.get_pressed()`
memberi tahu kamu tombol mana yang sedang ditekan *saat ini*:

```python
keys = pygame.key.get_pressed()
if keys[pygame.K_LEFT]:
    x -= 5
if keys[pygame.K_RIGHT]:
    x += 5
```

`keys[pygame.K_LEFT]` bernilai `True` selama panah kiri ditahan dan
`False` kalau tidak. Panggil `get_pressed()` sekali per frame di langkah
update, setelah loop `for event`, bukan di dalamnya. Karena diperiksa
setiap frame, gerakannya mulus.

::: note
**KEYDOWN atau get_pressed?**

- `KEYDOWN`: aksi yang terjadi tepat sekali per tekan (melompat,
  menembak, jeda).
- `get_pressed`: aksi yang berulang di setiap frame selama tombol
  ditahan (berjalan, berbelok, mempercepat).
:::

## Event mouse

`pygame.MOUSEBUTTONDOWN` terjadi saat tombol mouse ditekan, dan
`pygame.MOUSEBUTTONUP` saat tombol itu dilepas. Keduanya punya dua
attribute:

- `event.pos`: tuple `(x, y)`, posisi mouse saat itu.
- `event.button`: tombol mana. `1` adalah kiri, `2` adalah tengah
  (menekan roda ke bawah), `3` adalah kanan. Memutar roda juga
  membuat event tombol: `4` untuk ke atas dan `5` untuk ke bawah.

Untuk membaca posisi mouse kapan saja, bukan hanya saat diklik:

```python
mx, my = pygame.mouse.get_pos()
```

Ini `exercises/33/03-mouse-events.py`. Program ini mencetak setiap
tekanan tombol mouse dan menggambar titik kuning yang mengikuti mouse:

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Mouse events")
clock = pygame.time.Clock()

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.MOUSEBUTTONDOWN:
            print(f"button {event.button} at {event.pos}")

    # Draw a small circle where the mouse is now
    mx, my = pygame.mouse.get_pos()
    screen.fill((30, 30, 30))
    pygame.draw.circle(screen, (255, 255, 0), (mx, my), 10)
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/33/03-mouse-events.py
```

Satu klik kiri, satu klik kanan, dan satu putaran roda ke atas, semuanya
di titik yang sama, mencetak ini.

Output:

```text
button 1 at (412, 230)
button 3 at (412, 230)
button 4 at (412, 230)
```

## Menggabungkan input

`exercises/33/04-input-demo.py` menggerakkan persegi dengan tombol
panah, mengubahnya menjadi biru selama Spasi ditahan, dan mencetak
posisi mouse saat klik kiri. Perhatikan empat langkah game loop dari
Bab 31.

```python
import pygame

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Input demo")
clock = pygame.time.Clock()

x = 370
y = 270
size = 60
color = (255, 50, 50)

running = True
while running:
    # 1. Events
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == pygame.KEYDOWN:
            if event.key == pygame.K_SPACE:
                color = (50, 50, 255)   # turn blue on spacebar
        if event.type == pygame.KEYUP:
            if event.key == pygame.K_SPACE:
                color = (255, 50, 50)   # back to red when released
        if event.type == pygame.MOUSEBUTTONDOWN:
            if event.button == 1:
                print(f"clicked at {event.pos}")

    # 2. Update
    keys = pygame.key.get_pressed()
    if keys[pygame.K_LEFT]:
        x -= 4
    if keys[pygame.K_RIGHT]:
        x += 4
    if keys[pygame.K_UP]:
        y -= 4
    if keys[pygame.K_DOWN]:
        y += 4

    # 3. Draw
    screen.fill((30, 30, 30))
    pygame.draw.rect(screen, color, (x, y, size, size))

    # 4. Show
    pygame.display.flip()
    clock.tick(60)

pygame.quit()
```

Jalankan:

```bash
python exercises/33/04-input-demo.py
```

Satu klik kiri mencetak ini.

Output:

```text
clicked at (412, 230)
```

Persegi itu bisa keluar dari jendela kalau kamu menahan tombol panah
cukup lama. Bab 34 menghentikannya di tepi.

## Pekerjaan Rumah

::: homework
### Soal 1: Pelapor tombol

Buka `exercises/33/homework/01-key-reporter.py`. Di setiap frame, cetak
tombol mana di antara tombol-tombol ini yang sedang ditahan: keempat
tombol panah dan Spasi. Pakai `pygame.key.get_pressed()`. Kalau tidak
ada yang ditahan, cetak `no key`. Hasil cetak muncul di terminal; teks
di jendela dibahas di Bab 35.

### Soal 2: Penghitung klik

Buka `exercises/33/homework/02-click-counter.py`. Hitung berapa kali
pemain mengklik kiri di jendela. Cetak hitungannya setiap kali
bertambah.

### Soal 3: Penggerak dengan panah

Buka `exercises/33/homework/03-arrow-mover.py`. Sebuah lingkaran mulai
di tengah. Tombol panah menggerakkannya selama ditahan (`get_pressed`).
Menekan Escape mengakhiri program. Cetak `moved` di setiap frame saat
lingkaran bergerak.

### Tantangan: Pengikut mouse

Buka `exercises/33/homework/04-mouse-follower.py`. Gambar lingkaran
kecil di posisi mouse di setiap frame, supaya lingkaran itu mengikuti
mouse. Selama tombol kiri ditahan, gambar dengan warna yang berbeda.
Pakai `MOUSEBUTTONDOWN` dan `MOUSEBUTTONUP` untuk mencatat apakah
tombolnya sedang ditahan.
:::

Buntu atau sudah selesai? Buka
[halaman solusi pekerjaan rumah](33-events-and-input-solutions.html).
