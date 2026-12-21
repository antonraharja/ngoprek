# Mini-proyek Bagian 4: Permainan Tebak Angka

Proyek ini menggabungkan ide-ide dari Bagian 3 dan 4: variabel, input,
perbandingan, percabangan, dan loop. Komputer memilih sebuah angka rahasia dan
kamu mencoba menebaknya.

## Yang perlu dibangun

Sebuah program yang, ketika dijalankan:

1. Memilih sebuah bilangan bulat acak dari 1 sampai 100 (*target*), tersembunyi
   dari pemain.
2. Berulang kali:
    - Meminta pemain menebak.
    - Kalau jawabannya bukan bilangan bulat dari 1 sampai 100, memberi tahu
      dan bertanya lagi, tanpa menghitungnya sebagai percobaan.
    - Mencetak `Too low.`, `Too high.`, atau `Correct!` berdasarkan
      perbandingan tebakan dengan target.
    - Menghitung percobaan.
3. Ketika tebakannya cocok, mencetak berapa percobaan yang dibutuhkan, lalu
   berhenti. Satu percobaan ditulis `1 attempt`, lebih dari itu `N attempts`.

Contoh satu permainan, dengan target 42:

Input:

```text
50
25
forty
-5
37
43
40
42
```

Output:

```text
I am thinking of a number between 1 and 100.
Guess: 50
Too high.
Guess: 25
Too low.
Guess: forty
Please type a number from 1 to 100.
Guess: -5
Please type a number from 1 to 100.
Guess: 37
Too low.
Guess: 43
Too high.
Guess: 40
Too low.
Guess: 42
Correct! You got it in 6 attempts.
```

## File

Versi starter dan versi jadi ada di `projects/03-number-guess/`:

- `starter.py`: baris-baris pertama dan komentar TODO untuk sisanya.
- `finished.py`: versi yang sudah berjalan. Bandingkan dengan punyamu
  setelahnya.

Dari folder kerjamu (`C:\Workspace\Python\` di Windows, `~/Workspace/Python/`
di Ubuntu), jalankan:

```bash
python projects/03-number-guess/starter.py
```

Buka `starter.py` di VS Code, ganti setiap TODO dengan kode, dan jalankan
setelah setiap langkah.

## Petunjuk

- `import random` di bagian atas file, lalu `random.randint(1, 100)` memilih
  targetnya (Bab 13). Panggil **sekali**, sebelum loop, supaya targetnya tetap
  sama.
- Loop `while True:` dengan `break` cocok di sini: bloknya bertanya sekali,
  lalu pemeriksaan `if guess == target:` keluar dari loop ketika pemain menang.
- Baca tebakannya dengan ide bertanya-sampai-valid dari Bab 18:
  `text = input("Guess: ").strip()`, lalu `if not text.isdecimal():` cetak
  sebuah pesan dan `continue`. Baru setelah pemeriksaan itu,
  `guess = int(text)`. Pemeriksaan kedua, `if guess < 1 or guess > 100:`,
  mencetak pesan yang sama lalu `continue`, jadi `0` dan `150` juga ditolak.
  (`"-5"` sudah gagal di `.isdecimal()`, karena `-` bukan digit.)
- Penghitung percobaan adalah variabel yang disetel `0` sebelum loop dan
  ditambah `1` di dalamnya, setelah pemeriksaan input, supaya salah ketik tidak
  ikut terhitung.
- Untuk `1 attempt` dibanding `6 attempts`, conditional expression dari Bab 17
  memilih katanya: `word = "attempt" if attempts == 1 else "attempts"`.

## Yang belum bisa kamu gunakan

- List. Tidak perlu menyimpan riwayat tebakan.
- Fungsi buatanmu sendiri. Permainannya muat dalam satu script lurus.

## Tantangan yang lebih besar (opsional)

Kalau versi dasarnya sudah berjalan, coba salah satu ini:

- Setelah tiga tebakan salah, cetak petunjuk apakah targetnya genap atau
  ganjil.
- Simpan tebakan "too low" tertinggi dan tebakan "too high" terendah sejauh
  ini, dan cetak rentangnya setiap putaran, seperti
  `(the number is between 38 and 42)`.
- Beri pemain 7 kesempatan menebak. Kalau tebakan terakhir salah, cetak
  `Out of guesses. The number was 42.` lalu berhenti.

Tidak ada yang wajib untuk menganggap proyek ini selesai.

## Selesai?

Ketika permainannya berjalan mulus dari awal sampai akhir (memilih target,
menerima tebakan, mengabaikan salah ketik, memberi umpan balik, dan diakhiri
dengan jumlah percobaan), proyek ini selesai. Lanjut ke proyek kedua Bagian 4,
[Batu-Gunting-Kertas](project-03a-rock-paper-scissors.html).
