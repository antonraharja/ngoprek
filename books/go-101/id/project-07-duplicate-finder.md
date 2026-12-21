# Mini-proyek Bagian 8: Pencari Duplikat

Foto yang tersalin dua kali, cadangan dari cadangan, unduhan yang sama tersimpan tiga kali: kebanyakan komputer menyimpan file yang merupakan salinan persis satu sama lain.
Proyek ini menemukannya. Programnya menjelajahi folder seperti di Bab 31a, membaca banyak file sekaligus dengan sekumpulan worker seperti di Bab 38, dan berhenti dengan rapi saat
Ctrl+C seperti di Bab 39a. Program ini hanya membaca. Dia tidak pernah menghapus apa pun.

## Apa yang harus dibuat

Program `dupfinder` yang menerima satu folder, lalu mencetak kelompok-kelompok file yang isinya sama. Program ini bekerja dalam tiga langkah:

1. **Jelajahi folder, dan kelompokkan file menurut ukurannya.** Dua file dengan ukuran berbeda tidak mungkin sama, jadi file yang ukurannya tidak dimiliki file lain tidak pernah
   dibaca. Di folder sungguhan, langkah ini melewati sebagian besar file, dan membaca adalah bagian yang lambat.
2. **Hitung hash file-file yang ukurannya sama**, beberapa sekaligus, dengan sekumpulan worker. Flag `-workers N` menentukan berapa banyak (4 kalau tidak diberikan).
3. **Kelompokkan file menurut ukuran dan hash-nya.** Setiap kelompok dengan lebih dari satu file adalah sekumpulan duplikat.

Aturannya:

- File kosong tidak diikutkan. Semuanya sama, dan tidak memakan tempat.
- Folder, dan apa pun yang bukan file biasa, dilewati.
- File atau folder yang tidak bisa dibaca tidak menghentikan pencarian. Dia dicantumkan di akhir, di standard error.
- Folder yang tidak ada, atau jumlah worker yang salah, menghentikannya dengan error.
- Kelompok yang paling banyak membuang tempat muncul lebih dulu. Di dalam satu kelompok, path-nya diurutkan.
- Ctrl+C menghentikan pencarian, dengan `Stopped by Ctrl+C. Nothing was changed.` File yang
  sedang dibaca diselesaikan dulu, dan untuk file yang besar itu bisa makan waktu sebentar.

Kedua versi dilengkapi folder kecil, `sample`, untuk mencobanya:

| File | Ukuran | Isi |
|------|--------|-----|
| `sample\report.txt` | 3927 byte | laporan klub, 62 baris |
| `sample\backup\report.txt` | 3927 byte | laporan yang sama |
| `sample\notes.txt` | 39 byte | tiga catatan |
| `sample\backup\notes.txt` | 39 byte | catatan yang sama |
| `sample\old\notes-copy.txt` | 39 byte | catatan yang sama lagi |
| `sample\todo.txt` | 14 byte | `Fix the bike.` |
| `sample\old\todo.txt` | 14 byte | `Wash the car.` |
| `sample\poem.txt` | 70 byte | puisi pendek |
| `sample\empty.txt` | 0 byte | kosong |
| `sample\old\empty.txt` | 0 byte | kosong |

Program yang sudah selesai, dijalankan di foldernya:

```bash
go run . sample
```

Output:

    Looking for duplicates in sample, with 4 workers.
    Looked at 8 files. 7 shared a size with another file, so their content was compared.

    2 files of 3.8 KB each (3.8 KB could be saved):
        sample\backup\report.txt
        sample\report.txt

    3 files of 39 bytes each (78 bytes could be saved):
        sample\backup\notes.txt
        sample\notes.txt
        sample\old\notes-copy.txt

    Groups of identical files: 2
    Space that could be saved: 3.9 KB
    Nothing was deleted. Check each group yourself before you remove a file.

Di Ubuntu, path di tabel dan di output memakai `/` sebagai ganti `\`. Cocokkan dengan tabelnya. Kedua file kosong tidak diikutkan, jadi ada 8 file yang diperiksa. `poem.txt` satu-satunya file berukuran 70 byte, jadi dia tidak pernah dibaca: tersisa 7.
Kedua file `todo.txt` berukuran sama, jadi keduanya dihitung hash-nya, tetapi isinya berbeda, jadi mereka bukan satu kelompok. Kelompok laporan muncul lebih dulu, karena satu salinan
tambahan sebesar 3927 byte membuang lebih banyak tempat daripada dua salinan tambahan sebesar 39 byte. Totalnya, 3927 + 78 = 4005 byte bisa dihemat, yaitu 3.9 KB.

Output-nya sama berapa pun jumlah worker-nya. Worker-worker selesai dalam urutan yang berbeda setiap kali jalan, tetapi kelompok-kelompoknya diurutkan di akhir.

Sekarang arahkan ke folder sungguhan milikmu. Program ini hanya membaca, jadi aman:

Windows:

```bash
go run . -workers 8 C:\Users\you\Pictures
```

Ubuntu:

```bash
go run . -workers 8 ~/Pictures
```

Di Windows, ganti `you` dengan nama penggunamu. Kalau folder Pictures-mu dicadangkan oleh OneDrive, sebagian file mungkin hanya ada di internet, dan membacanya berarti mengunduhnya, jadi folder seperti `Downloads` lebih baik untuk percobaan pertama. Di Ubuntu, `~/Downloads` juga cocok untuk percobaan pertama. Di folder yang besar, tekan Ctrl+C di tengah jalan.

Output:

    Stopped by Ctrl+C. Nothing was changed.

Beri folder yang tidak ada, dan program berhenti dengan `Error:` dan pesan yang menyebut folder itu. Jangan beri folder sama sekali, dan program mencetak bantuannya:

```bash
go run .
```

Output:

    Usage: dupfinder [-workers N] folder
    Finds files with the same content. It never deletes anything.
      -workers int
        	how many files to read at the same time (default 4)
    exit status 2

Jumlah worker di bawah 1 menghentikannya sebelum mulai:

```bash
go run . -workers 0 sample
```

Output:

    Error: -workers must be at least 1, not 0
    exit status 2

Keduanya adalah kesalahan cara menjalankan alat ini, jadi berakhir dengan exit code 2, seperti di Bab 32.

## Susunan file

Proyek ini berupa module dengan satu package buatanmu sendiri, seperti di Bagian 7. Kedua versi ada di `projects/07-duplicate-finder/`:

    starter/
        go.mod
        main.go
        dupes/
            dupes.go
            dupes_test.go
        sample/
            ...
    finished/
        go.mod
        main.go
        dupes/
            dupes.go
            dupes_test.go
        sample/
            ...

Untuk mengerjakan starter, masuk ke foldernya:

```bash
cd projects/07-duplicate-finder/starter
go run . sample
go test ./...
```

Untuk menjalankan versi yang sudah selesai:

```bash
cd projects/07-duplicate-finder/finished
go run . sample
```

Untuk kembali ke folder `Go`-mu sesudahnya:

```bash
cd ../../..
```

`sample` adalah path yang relatif terhadap folder tempat program berjalan, seperti yang dijelaskan Bab 31a, jadi jalankan dari folder proyek.

Starter bisa langsung dijalankan. `main.go` sudah selesai, begitu juga penjelajahan di langkah 1, jadi dua baris pertama output-nya sudah benar. Namun belum ada yang dihitung
hash-nya, jadi output-nya berakhir dengan `No duplicate files found.` TODO-nya ada di `dupes/dupes.go`: `HashFile`, `hashAll`, dan `makeGroups`. `dupes_test.go` sama di kedua
versi, dan di starter, test untuk ketiga fungsi itu gagal.

## Bahan untuk membuatnya

`main.go` membaca flag dan foldernya, membuat context yang dibatalkan oleh Ctrl+C, seperti di Bab 39a, lalu memanggil package-nya:

```go
	ctx, stop := signal.NotifyContext(context.Background(), os.Interrupt)
	defer stop()

	fmt.Printf("Looking for duplicates in %s, with %d workers.\n", root, *workers)

	report, err := dupes.Find(ctx, root, *workers)
	if errors.Is(err, context.Canceled) {
		fmt.Fprintln(os.Stderr, "Stopped by Ctrl+C. Nothing was changed.")
		stop() // os.Exit skips deferred calls
		os.Exit(1)
	}
```

Sisa `main.go` mencetak `Report`. Seperti di Alat Daftar Tugas, package-nya tidak tahu apa-apa tentang mencetak, dan `main.go` tidak tahu apa-apa tentang hash.

Package `dupes` punya, sudah tertulis di starter:

- `Group`, dengan field `Size` dan `Paths`, dan method `Wasted`, yaitu tempat yang dipakai oleh semua salinan kecuali satu.
- `Report`, dengan hitungan-hitungannya, kelompok-kelompoknya, dan error untuk file yang dilewati.
- `Find(ctx, root, workers)`, yang menjalankan ketiga langkah dan mengisi `Report`.
- `groupBySize(ctx, root)`, langkah 1. Fungsi ini menjelajah dengan `filepath.WalkDir` seperti di Bab 31a, tetapi file yang tidak bisa dibacanya ditambahkan ke sebuah daftar,
  bukan menghentikan penjelajahan. `d.Type().IsRegular()` bernilai true hanya untuk file biasa, bukan folder atau tautan ke file lain.
- `mostWastedFirst(a, b)`, untuk `slices.SortFunc`, dan `FormatSize(n)`, yang mengubah `3927` menjadi `3.8 KB`.

TODO-nya:

- `HashFile(path)` mengembalikan hash dari satu file.
- `hashAll(ctx, paths, workers)`, langkah 2, mengembalikan map dari path ke hash, dan error untuk file yang tidak bisa dibacanya.
- `makeGroups(bySize, hashes)`, langkah 3, mengembalikan kelompok-kelompok yang sudah diurutkan.

## Hash

Membandingkan setiap file dengan setiap file lainnya, byte demi byte, berarti membaca setiap file berkali-kali. **Hash** membaca sebuah file sekali dan meringkas isinya menjadi
sidik jari yang pendek. Dua file dengan isi yang sama selalu memberikan hash yang sama, dan dua file yang berbeda praktis tidak pernah. Jadi sebagai ganti membandingkan file, kamu
membandingkan hash-nya, yang hanya berupa string.

Go punya beberapa fungsi hash. Proyek ini memakai SHA-256, dari package `crypto/sha256`. Hash-nya sepanjang 32 byte, biasanya ditulis sebagai 64 digit heksadesimal. Test
untuk `HashFile` memeriksa hash dari teks `abc`:

    ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad

Hash bekerja seperti writer: kamu menulis byte ke dalamnya, lalu meminta hasilnya. `sha256.New()` membuat satu. `io.Copy(h, f)`, dari package `io`, membaca file `f` yang
sudah dibuka sedikit demi sedikit dan menulis setiap potongannya ke `h`, jadi file sebesar beberapa gigabyte pun tidak pernah ditampung di memori sekaligus. `h.Sum(nil)`
memberikan 32 byte itu, dan `fmt.Sprintf("%x", ...)` menuliskannya sebagai digit heksadesimal.

Langkah 3 tetap mengelompokkan menurut ukuran *dan* hash, bukan hash saja. Dengan ukuran di dalam key-nya, dua file harus cocok di keduanya supaya dihitung sebagai duplikat.

## Petunjuk

- `HashFile` membuka file dan menutupnya dengan `defer`, seperti di Bab 31. Bungkus error dari `io.Copy` dengan path-nya, supaya file yang dilewati menyebutkan file yang mana.
- `hashAll` adalah kumpulan worker dari Bab 38 dengan context dari Bab 39a. Susun ketiga bagiannya berurutan: jalankan worker-worker dengan `wg.Go`, jalankan goroutine yang
  mengirim path-path dan menutup `jobs`, dan jalankan goroutine yang menunggu worker-worker lalu menutup `results`. Kemudian baca `results` dengan loop `for range` sampai
  channel itu ditutup.
- Pengirimnya memakai `select` dengan `case <-ctx.Done()` dan `case jobs <- path`, supaya Ctrl+C tidak membuatnya macet menunggu worker. Tutup `jobs` dengan `defer`, supaya
  channel itu tertutup bagaimanapun loop-nya berakhir.
- Worker memeriksa `ctx.Err()` sebelum mulai mengerjakan setiap file, dan kembali kalau hasilnya bukan `nil`. File yang sedang dibaca diselesaikan dulu.
- Map berisi hash tidak butuh mutex. Hanya loop yang membaca `results` yang menulis ke map itu, dan loop itu berjalan di satu goroutine, yaitu yang memanggil
  `hashAll`. Worker-worker tidak pernah menyentuh map-nya. Mereka mengirim apa yang mereka temukan, seperti di Bab 37.
- Di `makeGroups`, path yang tidak ada di `hashes` tidak bisa dibaca, jadi jangan ikutkan: `hash, ok := hashes[path]` dari Bab 23 memberi tahumu. Path-path dalam satu kelompok
  berasal dari map, tanpa urutan yang tetap, jadi urutkan dengan `slices.Sort`.
- Coba `go run . -workers 1 sample`. Output-nya sama, hanya lebih lambat di folder yang besar. `-workers 0` ditolak di `main`, dan `Find` juga menolaknya, jadi package-nya tetap aman ketika dipanggil program lain.

## Tantangan lebih besar (opsional)

- **Kemajuan.** Di folder yang besar, program ini lama tidak mencetak apa-apa. Cetak `Hashed 200 of 1500 files...` setiap detik, dengan ticker seperti di Bab 39, selama
  hasil-hasilnya berdatangan.
- **Langkah awal yang lebih kecil.** Sebelum menghitung hash seluruh file, hitung hash dari 4 KB pertamanya saja. File yang 4 KB pertamanya berbeda tidak mungkin sama, jadi
  sebagian besar file besar tidak perlu dibaca sampai habis.
- **Lewati folder.** Tambahkan flag `-skip .git`, dan kembalikan `filepath.SkipDir` dari fungsi penjelajah untuk folder dengan nama itu. `WalkDir` lalu tidak masuk ke dalamnya.
- **Hanya sebagian file.** Tambahkan flag `-ext .jpg` yang hanya memeriksa file dengan ekstensi itu, memakai `filepath.Ext` dari Bab 31a.
- **File laporan.** Tambahkan flag `-out dupes.txt` yang menulis kelompok-kelompoknya ke file, bukan ke layar.

Jangan tambahkan flag yang menghapus file. Alat seperti ini tidak boleh memutuskan sendiri salinan mana yang ingin kamu simpan.

Tidak ada yang wajib supaya proyek ini selesai.

## Selesai?

Ketika `go test ./...` mengatakan `ok` dan `go run . sample` mencetak kedua kelompok di atas, Bagian 8 selesai. Lanjut ke [Bab 40 — Dari Go ke web](40-from-go-to-the-web.html),
awal dari Bagian 9.
