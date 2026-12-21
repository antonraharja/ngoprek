# Mini-proyek kedua Bagian 4: Batu-Gunting-Kertas

Proyek kedua Bagian 4 adalah permainan klasik, dimainkan sebagai pertandingan:
yang pertama memenangkan 3 ronde memenangkan permainan. Kamu mengetik rock,
paper, atau scissors; komputer memilih secara acak; program menentukan hasil
setiap ronde dan mencatat skornya. Proyek ini butuh lebih banyak bagian
daripada Permainan Tebak Angka: loop yang berakhir berdasarkan skor, input yang
dibersihkan dengan `.strip()` dan `.lower()`, pemeriksaan sebelum komputer
bergerak, dan `and`/`or` untuk menentukan pemenangnya.

## Yang perlu dibangun

Sebuah program yang, ketika dijalankan:

1. Memainkan ronde demi ronde sampai kamu atau komputer memenangkan 3 ronde.
2. Di setiap ronde:
    - Meminta langkahmu. ` Rock ` dan `ROCK` dihitung sebagai `rock`.
    - Kalau langkahnya bukan `rock`, `paper`, atau `scissors`, memberi tahu
      dan bertanya lagi. Komputer belum memilih sampai langkahnya valid.
    - Memilih langkah komputer secara acak dan mencetaknya.
    - Mencetak hasil ronde: seri, menang, atau kalah. Seri tidak memberi skor.
    - Mencetak skornya.
3. Setelah ronde terakhir, mencetak siapa yang memenangkan permainan.

Aturan menangnya seperti biasa:

- rock (batu) mengalahkan scissors (gunting),
- paper (kertas) mengalahkan rock,
- scissors mengalahkan paper.

Contoh satu permainan:

Input:

```text
 Rock 
lizard
rock
paper
rock
PAPER
```

Output:

```text
Rock-Paper-Scissors. First to 3 wins.
Your move (rock, paper, scissors):  Rock 
The computer chose rock.
Tie. Nobody scores.
Score: you 0, computer 0
Your move (rock, paper, scissors): lizard
Please type rock, paper or scissors.
Your move (rock, paper, scissors): rock
The computer chose scissors.
You win this round.
Score: you 1, computer 0
Your move (rock, paper, scissors): paper
The computer chose rock.
You win this round.
Score: you 2, computer 0
Your move (rock, paper, scissors): rock
The computer chose paper.
The computer wins this round.
Score: you 2, computer 1
Your move (rock, paper, scissors): PAPER
The computer chose rock.
You win this round.
Score: you 3, computer 1
You win the game!
```

## File

Versi starter dan versi jadi ada di `projects/03a-rock-paper-scissors/`:

- `starter.py`: skor, pesan pertama, dan komentar TODO untuk keenam langkah.
- `finished.py`: versi yang sudah berjalan. Baca setelah kamu mencoba versimu.

Dari folder kerjamu (`C:\Workspace\Python\` di Windows, `~/Workspace/Python/`
di Ubuntu), jalankan:

```bash
python projects/03a-rock-paper-scissors/starter.py
```

Buka `starter.py` di VS Code, ganti setiap TODO dengan kode, dan jalankan
setelah setiap langkah.

## Petunjuk

- Loop berjalan selama belum ada pemain yang punya 3 poin:
  `while player_score < 3 and computer_score < 3:`. Ketika salah satu skor
  mencapai 3, kondisinya False dan loop berakhir sendiri; tidak perlu `break`.
- `input(...).strip().lower()` menghapus spasi di kedua ujung, lalu mengubah
  setiap huruf menjadi huruf kecil (Bab 12 dan 14).
- Periksa langkahnya dulu: `player != "rock" and player != "paper" and
  player != "scissors"` bernilai true hanya ketika tidak cocok dengan ketiganya.
  Lalu `continue` (Bab 18) kembali ke awal loop dan bertanya lagi. Karena
  pemeriksaan ini ada sebelum komputer memilih, komputer tidak pernah
  menunjukkan langkah untuk ronde yang tidak valid.
- `import random` di bagian atas file. `random.randint(1, 3)` memberikan `1`,
  `2`, atau `3`. Ubah menjadi kata dengan `if`/`elif`/`else`.
- Tes menangnya adalah tiga kasus yang digabung dengan `or`, masing-masing
  berupa `and` dari dua langkah, seperti
  `player == "rock" and computer == "scissors"`.
- Perbandingan menghasilkan `True` atau `False`, dan nilai itu bisa disimpan
  di variabel seperti nilai lainnya: setelah
  `rock_wins = player == "rock" and computer == "scissors"`, `rock_wins`
  berisi `True` atau `False`. Tiga variabel seperti itu membuat baris `elif`
  tetap pendek: `elif rock_wins or paper_wins or scissors_wins:`.
- `player_score = player_score + 1` menambah satu ke skor, langkah
  penghitung yang sama seperti di Bab 20.

## Yang belum bisa kamu gunakan

- List (Bagian 5). Tiga cabang `if` menggantikan list pilihan.
- Fungsi buatanmu sendiri (Bagian 5). Seluruh permainan muat dalam satu
  script.

## Tantangan yang lebih besar (opsional)

- **Main lagi.** Setelah permainan berakhir, tanyakan `Play again? (y/n)`.
  Masukkan seluruh permainan ke dalam loop `while True:` kedua, setel kedua
  skor kembali ke `0` di awal setiap permainan, dan `break` ketika jawabannya
  bukan `y`.
- **Pilih panjang permainan.** Tanyakan berapa kemenangan yang dibutuhkan
  (1 sampai 5), dengan loop bertanya-sampai-valid dari Bab 18, dan pakai angka
  itu sebagai pengganti 3.
- **Singkatan.** Terima `r`, `p`, dan `s` selain kata lengkapnya.

Tidak ada yang wajib untuk menyelesaikan proyek ini.

## Selesai?

Ketika permainannya menerima langkahmu, mengabaikan yang tidak valid, mencatat
skor dengan benar, dan berakhir ketika seseorang mencapai 3, kamu selesai.
Itulah akhir Bagian 4. Lanjut ke [Bab 21 — Fungsi](21-functions.html), awal
Bagian 5.
