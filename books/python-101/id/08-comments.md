# 08. Komentar dan catatan untuk dirimu sendiri

Bab 7 menunjukkan bahwa baris yang dimulai dengan `#` di bagian atas setiap
file adalah **komentar**: teks yang dilewati Python saat menjalankan file.
Komentar memungkinkanmu meninggalkan catatan untuk programmer paling pelupa
yang pernah bekerja denganmu: dirimu sendiri, minggu depan. Komentar yang baik
mengubah dinding kode menjadi sesuatu yang bisa kamu baca lagi.

## Menulis komentar

Komentar dimulai dengan `#`. Semua dari `#` sampai akhir baris dilewati:

```python
# This whole line is a note for a human.
print("Hi")          # A note can also sit after some code.
```

Output:

```text
Hi
```

Baris pertama adalah komentar tersendiri. Di baris kedua, Python menjalankan
`print("Hi")` dan melewati semua mulai dari `#`. Komentar di akhir baris
disebut **komentar akhir baris**.

`#` di dalam string bukan komentar. Itu hanya salah satu karakter teksnya:

```python
print("Press # to open the menu")
```

Output:

```text
Press # to open the menu
```

Untuk catatan yang lebih panjang, tulis beberapa baris `#` berturut-turut.
Python tidak punya jenis komentar lain:

```python
# This note is too long for one line,
# so it carries on here,
# and here.
print("Still runs.")
```

Output:

```text
Still runs.
```

::: try-this
Buka `exercises/08/01-comment-styles.py`. File ini punya tiga panggilan
`print`. Tambahkan komentar `#` di barisnya sendiri di atas yang pertama, dan
komentar akhir baris setelah yang kedua. Simpan lalu jalankan. Output-nya
tidak berubah.
:::

## Komentar *mengapa*, bukan *apa*

Kesalahan pemula yang paling umum adalah komentar yang mengulang kode:

```python
print("Loading...")   # print Loading...
```

Komentar itu tidak menambah apa-apa: kodenya sudah mengatakan *apa* yang
dilakukannya. Komentar yang berguna menjelaskan *mengapa* baris itu ada, atau
memperingatkan tentang sesuatu yang mengejutkan:

```python
print("Loading...")   # the save file is big, so tell the player to wait
```

Aturan yang bagus: kalau komentar dan kodenya mengatakan hal yang sama, hapus
komentarnya. Simpan komentar untuk *alasan*, *jebakan*, dan *hal yang tidak
jelas*.

## Mematikan kode

Komentar punya tugas kedua: mematikan kode tanpa menghapusnya. Ini salah satu
trik paling berguna untuk menemukan kesalahan.

Misalkan sebuah program berperilaku aneh dan kamu mencurigai satu baris. Taruh
`#` di depannya lalu jalankan lagi:

```python
print("Step 1")
# print("Step 2")
print("Step 3")
```

Output:

```text
Step 1
Step 3
```

`Step 2` tidak tercetak lagi. Kalau masalahnya hilang, kamu sudah menemukan
baris penyebabnya. Untuk menyalakan baris itu lagi, hapus `#`-nya. Itu lebih
cepat dan lebih aman daripada menghapus barisnya lalu mengetiknya lagi nanti.

Cara ini disebut **mengomentari** sebuah baris (*commenting out*).

## Ctrl + / di VS Code

VS Code bisa menambahkan atau menghapus `#` untukmu:

1. Taruh kursor di sebuah baris, atau pilih beberapa baris dengan mouse.
2. Tekan **Ctrl + /**. VS Code menaruh `# ` di depan setiap baris yang
   dipilih.
3. Tekan **Ctrl + /** lagi pada baris yang sama. `# `-nya hilang.

Perintah yang sama ada di menu sebagai **Edit → Toggle Line Comment**. Pakai
menu itu kalau **Ctrl + /** tidak berfungsi di keyboard-mu.

::: try-this
Buka `exercises/08/02-switch-off.py`. Jalankan dan lihat lima baris. Pilih tiga
baris `middle` lalu tekan **Ctrl + /**. Simpan, jalankan, dan lihat dua baris.
Tekan **Ctrl + /** lagi, simpan, dan jalankan: kelimanya kembali.
:::

## Header untuk setiap file

Kebiasaan yang patut dibangun: mulai setiap file dengan beberapa baris
komentar yang menjelaskan untuk apa file itu. Setiap file latihan di buku ini
melakukannya, dengan baris `Run with:` di akhir yang menunjukkan perintah untuk
menjalankannya:

```python
# Greeting program.
# Prints a short welcome banner.
#
# Run with: python welcome.py

print("Welcome!")
```

Output:

```text
Welcome!
```

::: note
Di file Python milik orang lain, kamu mungkin melihat header yang ditulis di
antara tiga tanda kutip ganda, seperti ini:

```python
"""
Greeting program.
Prints a short welcome banner.
"""
```

Itu adalah **docstring**: string di paling atas file (atau, nanti, di awal
sebuah fungsi) yang menjelaskannya. Docstring bukan komentar: Python
menyimpannya sebagai keterangan, tapi docstring tidak mengubah apa yang
dilakukan program. Buku ini memakai
baris `#`. Jangan pakai `"""` untuk mematikan kode: pakai `#` dan
**Ctrl + /**.
:::

## Pekerjaan Rumah

File PR ada di `exercises/08/homework/`. Dua di antaranya memakai `print()`
tanpa apa pun di antara tanda kurungnya. Itu mencetak baris kosong; Bab 9
menjelaskannya.

::: homework
### Soal 1 — Beri anotasi pada program

Buka `exercises/08/homework/01-annotate.py`. File ini mencetak tabel skor
tertinggi kecil. Ganti komentar header-nya dengan buatanmu sendiri: apa yang
dicetak file itu dan untuk apa. Biarkan baris `Run with:` tetap ada. Lalu tambahkan setidaknya dua komentar akhir
baris yang menjelaskan *mengapa* sebuah baris ada (bukan *apa* yang
dilakukannya). Output-nya tidak boleh berubah.

### Soal 2 — Temukan bug dengan mengomentari

Buka `exercises/08/homework/02-comment-out.py`. Salah satu baris `print`-nya
mencetak sesuatu yang seharusnya tidak ada. Komentari tepat satu baris supaya
program hanya mencetak:

```text
start
end
```

Lakukan dengan menambahkan `#`, bukan dengan menghapus barisnya.

### Soal 3 — Matikan satu blok

Buka `exercises/08/homework/03-block-off.py`. Matikan tiga baris `print` di
tengah **sekaligus** dengan **Ctrl + /**, supaya hanya baris pertama dan
terakhir yang tercetak. Jalankan untuk memeriksa.

### Tantangan — Mengapa, bukan apa

Buka `exercises/08/homework/04-why-not-what.py`. Komentar-komentarnya hanya
mengulang kode. Tulis ulang masing-masing supaya menjelaskan *mengapa* baris
itu ada, atau hapus kalau tidak ada hal berguna yang bisa dikatakan. Usahakan
lebih sedikit komentar tapi lebih baik. Output-nya tidak boleh berubah.
:::

Buntu atau sudah selesai? Buka
[halaman solusi PR](08-comments-solutions.html).
