# 24. Performa

"Buat lebih cepat" adalah salah satu prompt terburuk yang bisa kamu berikan
ke agent. Prompt itu tidak punya target dan tidak punya cara memeriksa
hasilnya, jadi Claude akan mengubah sesuatu yang terlihat lambat: menambah
index, menambah cache, menulis ulang loop. Sebagian perubahan itu membantu,
sebagian tidak berpengaruh, dan sebagian memperburuk keadaan. Tanpa
pengukuran, tidak ada yang bisa tahu yang mana.

Bab ini mengukur Snipbox v2 sebelum mengubahnya. Pengukuran itu menemukan
masalah nyata: salah satu index yang ditambahkan di
[Bab 22](22-adding-accounts.html) membuat halaman depan sekitar seratus kali
lebih lambat pada data yang realistis. Alatnya adalah
`EXPLAIN QUERY PLAN` dari SQLite, benchmark Go pada database yang sudah
diisi, dan Claude untuk menjelaskan arti angka-angkanya.

## Ukur dulu

Urutannya selalu sama:

1. Putuskan apa yang diukur: satu query, satu handler, satu halaman.
2. Buat data yang mirip production, dalam ukuran dan bentuk.
3. Ukur kode yang sekarang.
4. Ubah satu hal.
5. Ukur lagi, dengan cara yang sama.

Claude membantu di setiap langkah, tetapi prompt-nya meminta pengukuran,
bukan perbaikan:

```text
Do not change store.go yet. I want to know how ListSnippets performs
with 1000 users and 200000 snippets. Write a benchmark in a new file
store_bench_test.go that seeds a database file in a temp directory
and measures ListSnippets for a visitor on page 1 and page 10, for a
logged-in user on page 1, and for a search. Use SQL to seed, not a Go
loop of inserts.
```

Hasilnya adalah `exercises/24/store_bench_test.go`. File itu diperluas di
bagian-bagian berikutnya; file di `exercises/24/` adalah bentuk akhirnya.

## Data yang punya bentuk

Ukuran bukan satu-satunya sifat data yang penting. Berapa banyak snippet
yang public mengubah baris mana yang harus dibaca setiap query. Benchmark
itu mengisi dua database dengan 200000 snippet dan 1000 pengguna yang sama:

- `public1in10`: satu dari sepuluh snippet public.
- `public1in5000`: satu dari lima ribu public: empat puluh secara total.

Tidak ada yang "benar". Instalasi Snipbox baru punya sedikit snippet; tim
yang memakainya untuk catatan private punya bentuk yang kedua. Intinya,
sebuah query plan bisa baik untuk satu bentuk dan buruk untuk bentuk
lainnya.

Untuk command line, `exercises/24/seed.sql.txt` membangun bentuk pertama
di file baru:

```bash
sqlite3 perf.db < seed.sql.txt
```

Pakai file terpisah. Jangan pernah mengisi atau menjalankan benchmark
terhadap database yang berisi data sungguhan, dan katakan itu di prompt
kalau Claude yang menjalankan perintah-perintah ini.

## Membaca plan

`EXPLAIN QUERY PLAN` di depan `SELECT` menunjukkan bagaimana SQLite berniat
menjalankannya, tanpa benar-benar menjalankannya.
`exercises/24/queries.sql.txt` menjalankan query halaman depan dan beberapa
query lain dengan plan dan waktunya:

```bash
sqlite3 perf.db < queries.sql.txt
```

Output (query pertama, pada database yang sudah diisi tanpa index v2):

    --- page 1, visitor
    QUERY PLAN
    |--SCAN s
    `--SEARCH u USING INTEGER PRIMARY KEY (rowid=?)
    Run Time: real 0.001 user 0.000000 sys 0.000118
    21
    Run Time: real 0.000 user 0.000000 sys 0.000046

Kata-kata yang perlu dikenal:

- `SCAN s`: membaca tabel `s` (snippets) baris per baris. Di sini tabel
  dibaca dalam urutan `id`, yang terbaru dulu, dan berhenti begitu sudah
  ada 21 baris yang cocok.
- `SEARCH u USING INTEGER PRIMARY KEY`: mencari satu pengguna berdasarkan
  id, untuk setiap snippet. Murah.
- `SEARCH ... USING INDEX name (column=?)`: melompat ke dalam index
  alih-alih membaca seluruh tabel.
- `COVERING INDEX`: index-nya sendiri sudah berisi setiap kolom yang
  dibutuhkan query.
- `USE TEMP B-TREE FOR ORDER BY`: mengumpulkan semua baris yang cocok, lalu
  mengurutkannya. Mahal kalau baris yang cocok banyak.

Setelah dua index v2 ditambahkan, query yang menampilkan snippet milik satu
pengguna berubah dari `SCAN snippets` menjadi:

    `--SEARCH snippets USING COVERING INDEX snippets_owner (owner_id=?)

Itu plan yang kamu harapkan. Query halaman depan tetap `SCAN s`. Sejauh ini
index-index itu terlihat tidak berbahaya.

## SQLite milik app bukan sqlite3 milikmu

Snipbox memakai `modernc.org/sqlite`, terjemahan SQLite ke Go yang
di-compile ke dalam binary. Perintah `sqlite3` di mesinmu adalah build yang
berbeda, sering kali versi yang lebih lama. Query planner berubah antar
versi. Minta plan-nya dari driver milik app sendiri:

```bash
cp store_bench_test.go ../../projects/04-snipbox-v2/finished/   # or your own v2
cd ../../projects/04-snipbox-v2/finished
go test -run '^$' -bench ListPlan -benchtime 1x
```

Output (baris-baris log-nya):

    store_bench_test.go:97: SQLite 3.54.1
    store_bench_test.go:113: MULTI-INDEX OR
    store_bench_test.go:113: INDEX 1
    store_bench_test.go:113: SEARCH s USING INDEX snippets_public (public=?)
    store_bench_test.go:113: INDEX 2
    store_bench_test.go:113: SEARCH s USING INDEX snippets_owner (owner_id=?)
    store_bench_test.go:113: SEARCH u USING INTEGER PRIMARY KEY (rowid=?)
    store_bench_test.go:113: USE TEMP B-TREE FOR ORDER BY

`sqlite3` yang dipakai untuk buku ini adalah versi 3.46.1 dan memilih
`SCAN s`. Driver-nya versi 3.54.1 dan, untuk query yang sama pada data yang
sama, memilih plan yang berbeda: ia membaca setiap snippet public lewat satu
index dan setiap snippet milik penonton lewat index yang lain,
menggabungkannya, lalu mengurutkan seluruh hasilnya untuk menemukan 21 yang
terbaru. Dengan satu dari sepuluh snippet public, itu berarti 20000 baris
dibaca dan diurutkan untuk menampilkan 21.

`BenchmarkListPlan` dibuat sebagai benchmark hanya supaya run `go test`
biasa melewatinya; mengisi 200000 baris butuh hampir satu detik.

## Angka-angkanya

```bash
go test -run '^$' -bench ListSnippets -benchtime 200x
```

Output:

    BenchmarkListSnippets/public1in10/indexes/visitor/page1-8         	     200	  36060972 ns/op
    BenchmarkListSnippets/public1in10/indexes/visitor/page10-8        	     200	  54254560 ns/op
    BenchmarkListSnippets/public1in10/indexes/user7/page1-8           	     200	  50180186 ns/op
    BenchmarkListSnippets/public1in10/indexes/visitor/search-8        	     200	  31762668 ns/op
    BenchmarkListSnippets/public1in10/noindexes/visitor/page1-8       	     200	    246848 ns/op
    BenchmarkListSnippets/public1in10/noindexes/visitor/page10-8      	     200	    485298 ns/op
    BenchmarkListSnippets/public1in10/noindexes/user7/page1-8         	     200	    307173 ns/op
    BenchmarkListSnippets/public1in10/noindexes/visitor/search-8      	     200	  37131281 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page1-8       	     200	    259650 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page10-8      	     200	    122519 ns/op
    BenchmarkListSnippets/public1in5000/indexes/user7/page1-8         	     200	    785981 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/search-8      	     200	    274014 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/visitor/page1-8     	     200	  12090498 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/visitor/page10-8    	     200	  20675649 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/user7/page1-8       	     200	   1272693 ns/op
    BenchmarkListSnippets/public1in5000/noindexes/visitor/search-8    	     200	  19989832 ns/op

`ns/op` adalah nanodetik per panggilan: 36060972 ns berarti 36 ms. Baris
`noindexes` menghapus kedua index setelah pengisian, yang setara dengan
schema Snipbox v1. Dibulatkan:

| Data | Kasus | Dengan index v2 | Tanpa |
|---|---|---|---|
| 1 dari 10 public | pengunjung, halaman 1 | 36 ms | 0.25 ms |
| 1 dari 10 public | user 7, halaman 1 | 50 ms | 0.31 ms |
| 1 dari 5000 public | pengunjung, halaman 1 | 0.26 ms | 12 ms |
| 1 dari 5000 public | user 7, halaman 1 | 0.79 ms | 1.3 ms |

Index-index itu sangat menguntungkan kalau snippet public jarang, dan
merugikan lebih dari seratus kali kalau snippet public umum. Baris
pencarian lambat di kedua kasus; itu masalah terpisah, dibahas di bawah.

Angkamu akan berbeda: angka itu bergantung pada mesin dan apa lagi yang
sedang dikerjakan mesin itu. Bandingkan baris dari run yang sama, jangan
pernah angka dari dua mesin. `-benchtime 200x` menjalankan setiap kasus 200
kali; jalankan seluruh benchmark dua kali dan periksa bahwa polanya tetap.

## Meminta Claude menjelaskan

Plan dan tabel angka adalah bahan yang bagus untuk prompt:

```text
Here is the plan SQLite 3.54.1 chooses for the home page query in
ListSnippets, and benchmark results with and without the two indexes
(pasted below). Explain why the indexes make page 1 slower when one
snippet in ten is public and faster when one in 5000 is. Then propose
a query that is fast for both shapes, and say how to check it.
Do not change any files.
```

Penjelasannya harus cocok dengan apa yang dikatakan bagian sebelumnya:
`OR` membuat planner bisa menggabungkan dua pencarian index, tetapi hasilnya
keluar tanpa urutan, jadi planner harus mengumpulkan setiap baris yang cocok
dan mengurutkannya sebelum bisa menerapkan `LIMIT`. `SCAN` tanpa index
membaca dalam urutan `id` dan berhenti lebih awal, yang cepat justru ketika
baris yang cocok banyak.

Periksa sebuah penjelasan terhadap plan-nya; jangan langsung percaya. Kalau
Claude mengatakan "index-nya tidak dipakai", plan di atas menunjukkan bahwa
index itu dipakai.

## Query untuk kedua bentuk

Perbaikannya mempertahankan kedua index dan mengubah query-nya. Setiap
index dibaca dari yang terbaru, dan setiap pembacaan berhenti setelah
`offset + limit` baris; hanya baris-baris itu yang digabung dan diurutkan:

```sql
SELECT s.id, s.owner_id, u.name, s.title, s.body, s.public, s.created
FROM (
	SELECT id FROM (SELECT id FROM snippets WHERE public = 1 ORDER BY id DESC LIMIT ?)
	UNION
	SELECT id FROM (SELECT id FROM snippets WHERE owner_id = ? ORDER BY id DESC LIMIT ?)
) AS ids
JOIN snippets s ON s.id = ids.id
JOIN users u ON u.id = s.owner_id
ORDER BY s.id DESC LIMIT ? OFFSET ?
```

`UNION` (bukan `UNION ALL`) menghapus duplikat: snippet public milik
penonton muncul di kedua bagian. Query tanpa pencarian memakai bentuk ini;
pencarian tetap memakai yang lama. Seluruh fungsinya ada di
`exercises/24/list_snippets_union.go`. Plan-nya di driver mencakup:

    SEARCH snippets USING COVERING INDEX snippets_public (public=?)
    SEARCH snippets USING COVERING INDEX snippets_owner (owner_id=?)

B-tree sementara yang tersisa mengurutkan paling banyak `offset + limit`
baris dari setiap sisi. Dengan `list_snippets_union.go` menggantikan
`ListSnippets` v2, test yang sudah ada lulus, dan kasus yang memakai index
terukur:

    BenchmarkListSnippets/public1in10/indexes/visitor/page1-8         	     200	    180630 ns/op
    BenchmarkListSnippets/public1in10/indexes/visitor/page10-8        	     200	    693600 ns/op
    BenchmarkListSnippets/public1in10/indexes/user7/page1-8           	     200	    236871 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page1-8       	     200	    204537 ns/op
    BenchmarkListSnippets/public1in5000/indexes/visitor/page10-8      	     200	    157172 ns/op
    BenchmarkListSnippets/public1in5000/indexes/user7/page1-8         	     200	    191699 ns/op

Semuanya antara 0.16 dan 0.7 ms, untuk kedua bentuk. Itulah target yang bisa
dinyatakan sebuah prompt, dan bisa diperiksa sebuah benchmark: "halaman 1 di
bawah 1 ms untuk kedua bentuk".

Perubahan ini bukan bagian dari Snipbox v2 atau versi-versi berikutnya di
buku ini: `ListSnippets` mereka tetap memakai query `OR`. PR dan proyeknya
memintamu memutuskan apakah perubahan ini diterapkan.

::: try-this
Tambahkan satu kasus ke daftar `cases` di benchmark: pengguna yang login di
halaman 10. Jalankan benchmark lagi dan bandingkan dengan `user7/page1` di
masing-masing dari empat kelompok. Di mana biaya dari bagian `OFFSET`
terlihat?
:::

## Pagination: OFFSET dan keyset

v2 menampilkan halaman dengan `LIMIT 21 OFFSET (page-1)*20`. Untuk menjawab
halaman 900, SQLite tetap menghasilkan dan melewati 17980 baris. Di shell
`sqlite3`, pada file yang sudah diisi:

```sql
.timer on
SELECT min(id) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) ORDER BY s.id DESC LIMIT 21 OFFSET 17980);
SELECT min(id) FROM (SELECT s.id FROM snippets s JOIN users u ON u.id = s.owner_id
  WHERE (s.public = 1 OR s.owner_id = 0) AND s.id < 20210 ORDER BY s.id DESC LIMIT 21);
```

Output:

    20000
    Run Time: real 0.011 user 0.008717 sys 0.001970
    20000
    Run Time: real 0.000 user 0.000054 sys 0.000018

Bentuk kedua adalah keyset pagination: alih-alih nomor halaman, link
"Older" membawa id snippet terakhir yang ditampilkan, dan halaman berikutnya
dimulai di bawahnya. Biayanya tidak bertambah seiring nomor halaman.
Kekurangannya: tidak ada "lompat ke halaman 37". Untuk daftar yang dibaca
orang dari atas, 11 ms di halaman 900 bukan masalah yang layak dibayar
dengan format URL baru. Catat dan lanjutkan.

## Pencarian

Dengan satu dari sepuluh snippet public, pencarian butuh 20 sampai 37 ms
pada 200000 baris, dengan query mana pun. `LIKE '%term%'` punya wildcard di
awal, jadi tidak ada index biasa yang bisa membantu: judul dan body setiap
baris dibaca. Pilihannya, berurutan dari usaha paling kecil:

- Terima saja. Di ukuran ini cukup cepat.
- Full-text search dengan SQLite FTS5, yang disertakan driver
  `modernc.org/sqlite`. FTS5 mencocokkan kata utuh, bukan potongan string,
  jadi ia mengubah apa yang ditemukan pencarian. Itu membuatnya perubahan
  spec, bukan optimasi.

## Apa yang jangan dioptimasi

Ukur seluruh request sebelum mempercepat satu bagiannya. bcrypt di login
dan register sengaja butuh puluhan milidetik
([Bab 22](22-adding-accounts.html)); query 0.2 ms di sampingnya tidak
berarti, dan prompt yang meminta Claude "membuat login lebih cepat" bisa
menghasilkan cost bcrypt yang lebih rendah, dan itu kemunduran keamanan.
Tambahkan satu baris di `CLAUDE.md`: "Do not change the bcrypt cost."

## PR (pekerjaan rumah)

File untuk PR ada di `exercises/24/`.

::: homework
### Soal 1 — Baca plan-nya

Jelaskan setiap baris output `BenchmarkListPlan` dengan kata-katamu
sendiri. Baris mana yang mahal ketika satu dari sepuluh snippet public, dan
kenapa murah ketika satu dari 5000?

### Soal 2 — Jalankan sendiri

Salin `exercises/24/store_bench_test.go` ke salinan Snipbox v2 dan jalankan
benchmark `ListSnippets` dua kali. Apakah angkamu menunjukkan pola yang sama
dengan tabel di bab ini? Lalu jelaskan kenapa
`public1in5000/noindexes/visitor/page1` lambat.

### Soal 3 — Keyset dengan tangan

Dengan `seed.sql.txt` dan shell `sqlite3`, tulis query keyset untuk halaman
setelah halaman yang berakhir di id 1000, untuk pengunjung. Ukur di samping
query `OFFSET` yang mengembalikan baris yang sama. Lalu tulis prompt yang
akan menambahkan keyset pagination ke Snipbox, termasuk seperti apa link
"Older"-nya.

### Tantangan — FTS5

Tulis prompt plan mode untuk full-text search dengan FTS5. Daftar apa saja
yang berubah selain query-nya: schema, menjaga index tetap sinkron dengan
tabel, dan apa yang akan disadari pengguna di hasilnya. Coba SQL-nya di
salinan database yang sudah diisi.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](24-performance-solutions.html).
