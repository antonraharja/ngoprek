# 08. Komentar dan catatan untuk dirimu sendiri — Solusi PR

Coba setiap soal sendiri dulu. PR ini tentang usahanya, bukan jawabannya.
Kalau sebuah soal tidak berhasil, baca bagian **Cara berpikir** lalu coba
lagi *sebelum* melihat solusinya.

File solusi `.py` ada di `exercises/08/homework/solutions/`. Kode di bawah
tidak menyertakan komentar header di awal file, kecuali kalau header itu
bagian dari jawabannya.

## Soal 1 — Beri anotasi pada program

**Soal.** Tulis header dan setidaknya dua komentar *mengapa* tanpa mengubah
output.

**Cara berpikir.** Komentar tidak pernah mengubah output, jadi soal ini
hanya tentang pembaca. Header mengatakan apa yang dilakukan file itu dan untuk
apa. Komentar akhir baris menjawab pertanyaan yang mungkin muncul di benak
pembaca: "mengapa baris ini ada?"

**Solusi.**

```python
# Homework 8, problem 1: Annotate a program -- solution.
#
# Prints the top three scores of the week, for the screen players see
# after a round.
#
# Run with: python exercises/08/homework/solutions/01-annotate.py

print("=== HIGH SCORES ===")
print()                          # a gap so the title stands apart
print("1. Keiko  9500")
print("2. Arif   8200")
print("3. Dewi   7100")
print()
print("Scores reset every Monday.")  # players kept asking why theirs vanished
```

Output:

```text
=== HIGH SCORES ===

1. Keiko  9500
2. Arif   8200
3. Dewi   7100

Scores reset every Monday.
```

**Kesalahan umum.**

- `# print the title` setelah baris pertama hanya mengulang kode. Jelaskan
  mengapa sebuah baris ada, bukan apa baris itu.
- Lupa `#`. Tanpa `#`, Python mencoba menjalankan catatan itu sebagai kode dan
  berhenti dengan `SyntaxError`.

## Soal 2 — Temukan bug dengan mengomentari

**Soal.** Matikan satu baris supaya output-nya `start` lalu `end`.

**Cara berpikir.** Jalankan file-nya dan bandingkan output-nya dengan
output yang kamu mau. Baris lebih di output memberi tahu panggilan `print` mana
yang harus dimatikan.

**Solusi.**

```python
print("start")
# print("this line should not be here")
print("end")
```

Output:

```text
start
end
```

**Kesalahan umum.**

- Menghapus barisnya, bukan mengomentarinya. Baris yang dikomentari tetap ada
  di file, jadi bisa kamu nyalakan lagi.
- Menaruh `#` setelah kode, seperti
  `print("this line should not be here")  # off`. Semua yang ada sebelum `#`
  tetap berjalan.

## Soal 3 — Matikan satu blok

**Soal.** Matikan tiga baris di tengah sekaligus.

**Cara berpikir.** Pilih ketiga baris itu dengan mouse (atau klik baris
pertama, tahan **Shift**, lalu klik baris terakhir), lalu tekan **Ctrl + /**
sekali. VS Code menambahkan `# ` ke setiap baris yang dipilih.

**Solusi.**

```python
print("first")
# print("middle 1")
# print("middle 2")
# print("middle 3")
print("last")
```

Output:

```text
first
last
```

**Kesalahan umum.**

- Lupa menyimpan sebelum menjalankan. Terminal menjalankan file sebagaimana
  tersimpan di disk, jadi kelima baris masih tercetak.
- Hanya memilih sebagian blok. Periksa bahwa setiap baris yang mau kamu
  matikan sekarang dimulai dengan `#`.

## Tantangan — Mengapa, bukan apa

**Soal.** Ganti komentar yang mengulang kode dengan komentar yang berguna.

**Cara berpikir.** Untuk setiap komentar, tanyakan: "apakah pembaca
sudah tahu ini dari kodenya?" Kalau ya, komentar itu hanya gangguan. Hapus,
atau tulis alasannya.

**Solusi.** Sebelum:

```python
print("Level 3")            # print Level 3
print("Boss: Lava King")    # print Boss: Lava King
print()                     # print an empty line
print("Good luck!")         # print Good luck!
```

Sesudah:

```python
# Homework 8, challenge: Why, not what -- solution.
#
# Prints the screen shown before the boss fight on level 3.
#
# Run with: python exercises/08/homework/solutions/04-why-not-what.py

print("Level 3")
print("Boss: Lava King")
print()                     # a gap so the boss name stands out
print("Good luck!")         # testers said the screen felt unfriendly
```

Output-nya sama sebelum dan sesudah.

Output:

```text
Level 3
Boss: Lava King

Good luck!
```

Dua komentar hilang, karena tidak ada hal berguna yang bisa dikatakan tentang
baris-baris itu. Dua lainnya sekarang memberi alasan.

**Kesalahan umum.**

- Menulis ulang setiap komentar, bukan menghapus sebagian. Kadang komentar
  terbaik adalah tidak ada komentar: kalau kodenya sudah jelas, tidak perlu
  komentar.

## Selesai?

Sekarang kamu bisa meninggalkan catatan yang membantu, bukan yang
mengacaukan, dan mematikan lalu menyalakan kode tanpa menghapusnya. Berikutnya
adalah **Perintah cetak**: lebih banyak cara untuk menampilkan sesuatu di
layar.
