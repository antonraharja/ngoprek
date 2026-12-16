# 24. Performa — Solusi PR

File-nya ada di `exercises/24/` dan `exercises/24/homework/solutions/`.

## Soal 1 — Baca plan-nya

**Cara berpikir.** Baca plan dari atas ke bawah sebagai langkah-langkah,
dan untuk setiap langkah tanyakan berapa banyak baris yang disentuhnya
dengan setiap bentuk data.

**Solusi yang dikerjakan.**

    MULTI-INDEX OR
    INDEX 1
    SEARCH s USING INDEX snippets_public (public=?)
    INDEX 2
    SEARCH s USING INDEX snippets_owner (owner_id=?)
    SEARCH u USING INTEGER PRIMARY KEY (rowid=?)
    USE TEMP B-TREE FOR ORDER BY

- `MULTI-INDEX OR`: `WHERE` punya `OR`; SQLite menjawab setiap sisinya
  dengan index masing-masing dan menggabungkan id barisnya.
- `INDEX 1` / `SEARCH ... snippets_public (public=?)`: semua snippet dengan
  `public = 1`.
- `INDEX 2` / `SEARCH ... snippets_owner (owner_id=?)`: semua snippet milik
  penonton. Untuk pengunjung id-nya 0, jadi langkah ini tidak menemukan
  apa pun.
- `SEARCH u USING INTEGER PRIMARY KEY`: untuk setiap baris, nama
  pemiliknya.
- `USE TEMP B-TREE FOR ORDER BY`: baris-baris yang digabung tidak dalam
  urutan `id`, jadi semuanya masuk ke struktur terurut sementara sebelum
  `LIMIT 21` bisa mengambil yang terbaru.

Baris yang mahal adalah yang terakhir, bersama pencarian index pertama yang
mengisinya. Dengan satu dari sepuluh public, pencarian pertama
mengembalikan 20000 baris, dan ke-20000 baris itu dicari, di-join, dan
diurutkan. Dengan satu dari 5000 public, pencarian itu mengembalikan 40
baris, dan mengurutkan 40 baris tidak memakan biaya apa pun.

## Soal 2 — Jalankan sendiri

**Cara berpikir.** Angka absolut bergantung pada mesin dan bebannya.
Bandingkan di dalam satu run, dan lihat rasionya.

**Solusi yang dikerjakan.** Dua run di mesin buku ini memberi, untuk
`public1in10/indexes/visitor/page1`, 29 ms dan 36 ms; untuk kasus yang sama
tanpa index, 0.08 ms dan 0.25 ms. Rasionya berubah, polanya tidak: dengan
index, bentuk yang umum lebih lambat dua orde besaran.

`public1in5000/noindexes/visitor/page1` lambat (7 sampai 12 ms di dua run
itu) karena alasan yang berlawanan. Tanpa index, plan-nya adalah `SCAN s`
dalam urutan `id`, berhenti setelah 21 baris yang cocok. Snippet public
adalah id kelipatan 5000, jadi baris cocok ke-21 dari atas adalah id
100000: scan itu membaca sekitar 100000 baris untuk mengisi satu halaman.

## Soal 3 — Keyset dengan tangan

**Cara berpikir.** Halaman yang berakhir di id 1000 menampilkan id 1000
paling akhir. Halaman berikutnya dimulai di bawahnya: `id < 1000`. `OFFSET`
yang setara adalah jumlah baris yang terlihat dengan `id >= 1000`.

**Solusi yang dikerjakan.** Di shell `sqlite3` pada file yang sudah diisi:

```sql
.timer on
SELECT count(*) FROM snippets WHERE public = 1 AND id >= 1000;
SELECT min(id), max(id), count(*) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) ORDER BY s.id DESC LIMIT 21 OFFSET 19901);
SELECT min(id), max(id), count(*) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) AND s.id < 1000 ORDER BY s.id DESC LIMIT 21);
```

Output:

    19901
    Run Time: real 0.009 user 0.008121 sys 0.000934
    790|990|21
    Run Time: real 0.010 user 0.009394 sys 0.000887
    790|990|21
    Run Time: real 0.000 user 0.000054 sys 0.000009

Baris yang sama, 10 ms dibandingkan kurang dari 0.1 ms. Prompt untuk
Snipbox:

```text
Plan only, no code yet. Replace the page parameter on the home page
with keyset pagination: the "Older" link becomes /?q=...&before=<id of
the last snippet shown>, and ListSnippets takes a before id instead of
an offset (0 means from the newest). "Newer" goes back to the first
page; we drop the page number. Invalid or negative before values show
the first page. List the changes per file and the tests: first page,
second page, last page, before pointing at a deleted snippet, and a
search across pages.
```

Plan-nya harus mempertahankan parameter `q` di link "Older", supaya
menelusuri halaman hasil pencarian tetap berfungsi. Detail itu mudah
hilang.

## Tantangan — FTS5

**Cara berpikir.** FTS5 adalah tabel kedua yang harus selalu sesuai dengan
`snippets`. Semua yang menulis ke `snippets` juga harus memperbaruinya, dan
arti "pencarian" berubah.

**Solusi yang dikerjakan.** Sebuah prompt:

```text
/plan Add full-text search with SQLite FTS5 to Snipbox. Do not write
code yet. Cover: the schema change (an external-content FTS5 table on
title and body), how existing rows get indexed, how the index stays in
step on insert and delete, the new search query including the
visibility rule, how user input is quoted for MATCH so that a search
for "c++" or "a OR b" does not become FTS syntax, what users will see
differently compared with LIKE, and the tests.
```

Yang berubah selain query-nya:

- **Schema**: `CREATE VIRTUAL TABLE snippets_fts USING fts5(title, body,
  content='snippets', content_rowid='id')`, lalu `'rebuild'` untuk
  meng-index baris-baris yang sudah ada.
- **Menjaga tetap sinkron**: trigger setelah insert dan setelah delete.
  Snipbox tidak punya fitur edit, jadi trigger update belum dibutuhkan;
  plan-nya harus mengatakan bahwa trigger itu akan dibutuhkan kalau edit
  ditambahkan.
- **Input**: `MATCH` punya bahasa query sendiri. Input pengguna harus
  di-quote sebagai frasa, kalau tidak pencarian `a OR b` menjadi query
  `OR` dan `"` yang tersesat menjadi syntax error.
- **Hasil**: FTS5 mencocokkan token utuh.
  `exercises/24/homework/solutions/fts5-sketch.sql.txt` menunjukkan
  perbedaannya pada data yang sudah diisi:

```bash
sqlite3 fts.db < fts5-sketch.sql.txt
```

Output:

    1
    Run Time: real 0.000 user 0.000120 sys 0.000000
    2
    Run Time: real 0.009 user 0.007835 sys 0.001000

FTS5 menemukan satu snippet untuk `99990`, `LIKE` menemukan dua, karena
"Snippet 199990" mengandung `99990` sebagai potongan string tetapi tidak
sebagai kata. Sebagian pengguna mengandalkan pencarian potongan string
(bagian dari hostname, bagian dari kode error). Itulah sebabnya ini
keputusan untuk spec, dengan perbedaan yang terlihat pengguna dituliskan,
sebelum menjadi optimasi.
