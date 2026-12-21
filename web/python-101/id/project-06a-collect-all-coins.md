# Proyek akhir: Kumpulkan Semua Koin

Proyek terakhir buku ini memakai seluruh Bagian 7: sprite dan group,
gambar dan suara, game state, dan delta time. Lima koin tersebar di
layar. Kumpulkan semuanya sebelum timer 30 detik habis.

## Yang harus dibuat

Saat program berjalan:

1. **Layar judul** menampilkan nama game, tujuannya, dan
   `Press Space to start`.
2. Space memulai ronde (state **play**). Gambar pemain muncul di tengah
   dan lima gambar koin muncul di tempat acak. Tidak ada koin yang
   bersentuhan dengan pemain atau dengan koin lain.
3. Tombol panah menggerakkan pemain dengan kecepatan 300 pixel per detik
   di dalam jendela.
4. Koin yang disentuh pemain hilang disertai suara. Sudut kiri atas
   menampilkan `Coins: N / 5`.
5. Sudut kanan atas menampilkan `Time: N`, menghitung mundur dari 30
   dalam detik bulat.
6. Saat kelima koin terkumpul, state **game over** menampilkan
   `You win!` berwarna hijau. Kalau waktu habis lebih dulu, yang tampil
   `Time's up!` berwarna merah.
7. Layar game over menunggu satu detik, sambil tetap membaca event, lalu
   menampilkan `Press Space for the title, Escape to quit.` Space kembali
   ke layar judul, dan di sana Space memulai ronde baru.
8. Escape atau tombol X mengakhiri program kapan saja, di setiap state.

## Ketentuan

- `Player` dan `Coin` adalah kelas anak dari `pygame.sprite.Sprite`.
  `__init__`-nya memanggil `super().__init__()` dan mengatur
  `self.image` serta `self.rect`.
- Koin-koinnya ada di sebuah `pygame.sprite.Group`, digambar dengan
  `draw` dan dikumpulkan dengan `pygame.sprite.spritecollide`.
- Gambar dan suara dimuat dari file, sekali, sebelum game loop.
- Satu variabel `state` menyimpan `"title"`, `"play"` atau
  `"game_over"`.
- Semua pengaturan waktu memakai `dt` dari `clock.tick(60) / 1000`:
  hitung mundur dan jeda satu detik. Tidak menghitung frame, tidak
  memakai `pygame.time.wait`.

## File

```text
projects/06a-collect-all-coins/
    collect_all_coins.py
    player.png
    coin.png
    coin.wav
```

`collect_all_coins.py` adalah versi selesai untuk pembanding. Tidak ada
starter. Tulis versimu sendiri di folder kerjamu sebagai
`my_collect_all_coins.py`. Programmu bisa memuat gambar dan suara dari
folder proyek:

```python
player_image = pygame.image.load("projects/06a-collect-all-coins/player.png").convert_alpha()
```

Jalankan versimu dengan:

```bash
python my_collect_all_coins.py
```

Untuk menjalankan versi selesai:

```bash
python projects/06a-collect-all-coins/collect_all_coins.py
```

## Cara mengerjakannya

Jalankan program setelah setiap langkah:

1. Jendela, game loop dengan `dt`, dan `state = "title"` beserta layar
   judulnya. Escape mengakhiri program.
2. Space berpindah ke `"play"`. Muat gambar pemain dan tulis sprite
   `Player` (Bab 36 dan 36a); pemain bergerak di state play.
3. Muat gambar koin, tulis sprite `Coin`, dan taruh lima koin di sebuah
   group di tempat acak. Gambar group-nya.
4. Kumpulkan koin dengan `spritecollide(player, coins, True)`. Muat
   suaranya dan putar untuk setiap koin yang terkumpul.
5. Jauhkan koin dari pemain dan dari satu sama lain saat menaruhnya.
6. Tambahkan `time_left` dan dua cara ronde berakhir: koin habis
   (menang) atau waktu habis (kalah). Keduanya berpindah ke
   `"game_over"`.
7. Gambar layar game over, tambahkan jeda satu detik, dan buat Space
   kembali ke layar judul.

## Petunjuk

- Menaruh koin memakai pola bertanya-sampai-valid: di dalam loop `while`
  yang berjalan sampai group berisi lima koin, buat koin di tempat acak;
  kalau koin itu bersentuhan dengan area pemain atau koin lain,
  `continue` ke percobaan berikutnya; kalau tidak, tambahkan ke group.
- `pygame.sprite.spritecollideany(coin, coins)` mengembalikan sebuah
  sprite dari `coins` yang bersentuhan dengan `coin`, atau `None` kalau
  tidak ada. Fungsi ini memeriksa koin baru terhadap koin yang sudah
  ditaruh.
- `player.rect.inflate(120, 120)` adalah rect yang 60 pixel lebih besar
  dari pemain di setiap sisi. Koin yang menyentuhnya terlalu dekat.
- `coins.empty()` menghapus setiap sprite dari group. Panggil sebelum
  menaruh koin-koin ronde baru.
- Jumlah koin yang terkumpul adalah `5 - len(coins)`.
- Simpan panjang ronde di sebuah konstanta, `TIME_LIMIT = 30`, di
  bagian atas file, seperti `WIDTH` dan `HEIGHT`. Layar judul dan
  timer sama-sama memakainya.
- Mulai ronde di satu tempat, yaitu penanganan Space di state title:
  `Player` baru, koin-koin baru, `time_left = TIME_LIMIT`, lalu
  `state = "play"`.
- Jeda satu detik adalah sebuah angka yang dihitung mundur oleh `dt` di
  state `"game_over"`, seperti timer. Space hanya berfungsi saat angkanya
  0 atau kurang. Karena game loop terus berjalan, Escape dan tombol X
  tetap berfungsi selama jeda. `pygame.time.wait(1000)` justru akan
  membekukan jendela.
- Kalau `pygame.mixer.Sound` berhenti dengan `pygame.error: mixer not
  initialized`, komputer tidak punya perangkat suara yang berfungsi
  (Bab 36).

::: note
Gambar pemain dengan group juga: `players = pygame.sprite.Group(player)`
dan `players.draw(screen)`. Dengan begitu setiap gambar di layar
digambar dengan cara yang sama.
:::

## Tantangan tambahan (opsional)

- **Ronde.** Setelah menang, ronde berikutnya punya satu koin lebih
  banyak dengan waktu yang sama. Tampilkan nomor rondenya.
- **Bar timer.** Bar di bagian bawah jendela memendek seiring waktu
  berjalan dan berubah merah di 10 detik terakhir.
- **Koin bergerak.** Beri setiap koin kecepatan dan method `update(dt)`
  yang memantulkannya dari dinding; panggil `coins.update(dt)`.
- **Animasi.** Beri pemain sebuah list berisi dua atau tiga gambar dan
  sebuah timer yang dihitung mundur oleh `dt`. Saat timer mencapai 0,
  ganti `self.image` dengan gambar berikutnya di list dan mulai lagi
  timer-nya.
- **Gambar dan suara buatanmu sendiri.** Gambar file PNG baru, atau
  rekam file WAV pendek, lalu muat file-file itu sebagai gantinya.

Semua ini tidak wajib.

## Selesai?

Saat kamu bisa menang, kalah, dan bermain lagi dari layar judul, proyek
ini dan buku ini selesai.

Kamu mulai dengan `print("Hello")` dan berakhir dengan game yang punya
gambar, suara, dan beberapa layar. Kamu sudah punya alat yang dipakai
setiap game pygame: game loop, event, `Rect`, delta time, kelas, teks,
gambar, suara, state, sprite, dan group. Game yang lebih besar memakai
lebih banyak dari hal yang sama.

### Selanjutnya ke mana

Dokumentasinya menjelaskan setiap fungsi dan kelas:

- pygame-ce (yang di-install pembaca Windows): <https://pyga.me/docs/>
- pygame (`python3-pygame` dari Ubuntu): <https://www.pygame.org/docs/>

Keduanya hampir sama. Kalau sebuah fungsi dari dokumentasi pygame-ce
tidak ada di Ubuntu, fungsi itu baru di pygame-ce; lihat dokumentasi
pygame untuk tahu apa yang dipakai di sana. Kode di buku ini hanya
memakai yang ada di keduanya. Misalnya, pygame-ce punya `pygame.FRect`,
rect yang menyimpan desimal, tetapi pygame 2.6 tidak punya, jadi buku ini
menyalin posisi pasti ke sebuah `Rect` sebagai gantinya.

Hal berikutnya untuk dipelajari, masing-masing kecil:

- **Membalik dan mengubah ukuran gambar.** `pygame.transform.flip(image,
  True, False)` mengembalikan gambar yang dicerminkan kiri-kanan, untuk
  pemain yang menghadap ke arah ia berjalan.
  `pygame.transform.scale(image, (80, 80))` mengembalikannya dengan
  ukuran baru.
- **Animasi sederhana.** Sebuah list berisi gambar dan sebuah timer yang
  dihitung mundur dengan `dt`; saat timer habis, tampilkan gambar
  berikutnya (tantangan tambahan Animasi di atas).
- **Musik latar.** `pygame.mixer.music.load("music.ogg")` sekali sebelum
  game loop, lalu `pygame.mixer.music.play(-1)`; `-1` mengulang musiknya
  terus. Musik diputar dari file selama game berjalan, tidak seperti
  `Sound` yang dimuat utuh.
- **Menyimpan skor terbaik.** Skor terbaik hilang saat program berakhir.
  `open()` milik Python membaca dan menulis file, jadi game bisa
  menyimpan skor terbaik dan membacanya lagi saat dijalankan berikutnya.
  File adalah topik Python berikutnya untuk dipelajari.

Ide untuk game buatanmu sendiri, kira-kira dari yang mudah ke yang sulit:

- **Tangkap dan hindari.** Koin dan batu berjatuhan; batu mengurangi satu
  nyawa.
- **Snake.** Ular adalah list berisi rect di sebuah grid. Ular bertambah
  panjang satu kotak untuk setiap makanan.
- **Breakout.** Bola memantul dari papan pemukul dan menghancurkan dinding
  bata; bata-batanya adalah sebuah group, dan `spritecollide` dengan
  `True` menghapusnya.
- **Shooter.** Pemain menembakkan peluru (sebuah group) ke musuh (group
  lain). `pygame.sprite.groupcollide` memeriksa satu group terhadap group
  lain.
- **Platformer.** Gravitasi menambah kecepatan pemain di setiap frame;
  pemain berdiri di atas platform dan melompat dengan `KEYDOWN`.

Pilih game kecil, buat satu langkah demi satu langkah, dan jalankan
setelah setiap langkah, seperti yang dilakukan proyek-proyek di buku
ini.
