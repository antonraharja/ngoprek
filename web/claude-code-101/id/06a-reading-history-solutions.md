# 06a. Membaca riwayat dan staging per bagian — Solusi PR

## Soal 1 — Temukan

**Solusi.**

1. `git log --oneline -S maxTags`

       fa2d638 Add a tag limit

2. `git log --oneline --name-only --author=budi`

       4034daa Rename title.go to validate.go
       validate.go
       fa2d638 Add a tag limit
       limits.go
       ba614e7 Check the title length
       title.go

3. `git show HEAD -- readme.md`, atau `git diff HEAD~1 HEAD -- readme.md`:
   commit itu menambahkan satu baris kosong dan `License: none yet.`
4. Budi, di `ba614e7`: `git log --follow -- validate.go`. Tanpa `--follow`
   kamu hanya melihat penggantian namanya.

**Kesalahan yang sering terjadi.**

- `--grep=maxTags` untuk pertanyaan 1. Opsi itu mencari di pesan, dan tidak
  ada pesan yang berisi kata itu.

## Soal 2 — Perbaiki temuan bisect

**Cara memikirkannya.** Lihat semua yang dilakukan commit buruk itu. Ia
menambahkan batas tag dan sebuah komentar, dan mengubah batas body. Hanya
bagian terakhir yang salah.

**Solusi.** `git revert --no-commit fa2d638` menghasilkan:

```diff
 package main
 
-// Limits for one snippet, in bytes.
 const (
 	maxTitle = 100
-	maxBody  = 2000
-	maxTags  = 5
+	maxBody  = 20000
 )
```

Revert itu juga akan menghapus `maxTags`. Jadi batalkan dan ubah satu baris
itu saja:

```bash
git revert --abort
# edit limits.go: maxBody  = 20000
bash check.sh; echo $?
git commit -am "Restore the body limit to 20000 bytes"
```

`check.sh` sekarang keluar dengan 0.

**Kesalahan yang sering terjadi.**

- Me-revert karena bisect menyebut commit itu. Bisect menunjukkan di mana
  masalahnya masuk, bukan bahwa seluruh commit-nya salah. Kalau commit itu
  hanya berisi satu perubahan, revert adalah jawaban yang tepat.

## Soal 3 — Dua commit dari satu file

**Solusi.** `git add -p` menampilkan satu hunk, dan pilihannya memuat `s`.
Judul ada di baris 1 dan lisensi di baris 7, dengan baris yang tidak berubah
di antaranya, jadi `s` memecahnya menjadi dua hunk. Jawab `y` untuk judul dan
`n` untuk lisensi, lalu:

```bash
git diff --staged
git commit -m "Change the title"
git commit -am "Decide on a license line"
```

Kalau kedua perubahanmu ada di baris yang bersebelahan, `s` tidak ditawarkan:
tidak ada baris yang tidak berubah untuk tempat memecah. Pakai `e` dan hapus
baris `+` yang tidak kamu inginkan (dan jadikan baris `-`-nya konteks dengan
mengganti `-` menjadi spasi), atau batalkan satu perubahan di editor, commit,
lalu buat lagi.

## Tantangan — Tanya dan periksa

Yang diperiksa: `git show fa2d638` untuk hash, penulis (budi), dan nilai lama
(20000). Pesannya berbunyi "Add a tag limit", jadi tidak menyebut perubahan
itu. Kalau Claude memberi *alasan* untuk nilai barunya, tanyakan di mana ia
membacanya. Repository tidak memuat alasan apa pun.
