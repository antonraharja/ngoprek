# Mini-proyek Bagian 4: Buku Nilai

Buat program kecil dengan perintah-perintah yang menyimpan nilai siswa
dan menampilkan statistiknya. Program ini memakai fungsi, reference, map,
vector, dan algoritma.

## Apa yang harus dibuat

Input:

```text
add Keiko 88
add Keiko 94
add Arif 79.5
add Budi 91
add Budi 120
add Arif ninety
list
top
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > add Keiko 88
    > add Keiko 94
    > add Arif 79.5
    > add Budi 91
    > add Budi 120
    A score goes from 0 to 100.
    > add Arif ninety
    Usage: add NAME SCORE
    > list
    Name         Scores  Average   Best
    Arif              1     79.5   79.5
    Budi              1     91.0   91.0
    Keiko             2     91.0   94.0
    > top
    1. Budi (91.0)
    2. Keiko (91.0)
    3. Arif (79.5)
    > quit

Persyaratan:

- `add NAME SCORE` menyimpan satu nilai. Seorang siswa bisa punya banyak
  nilai.
- `list` menampilkan setiap siswa dengan jumlah nilai, rata-rata, dan
  nilai terbaiknya, dalam kolom yang rapi.
- `top` menampilkan tiga rata-rata terbaik.
- Nilai yang tidak valid dan perintah yang tidak dikenal menghasilkan
  pesan. Programnya tetap berjalan.
- `main` hanya membaca perintah dan memanggil fungsi untuk perintah itu.

## File

`projects/03-grade-book/` berisi `starter.cpp`, dengan loop perintahnya,
dan `finished.cpp`.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o grade-book projects/03-grade-book/starter.cpp
./grade-book
```

Starter-nya bisa di-compile dan dijalankan. Program itu membaca
perintah, tetapi `add` hanya mengatakan apa yang akan dilakukannya, dan
`list` serta `top` belum ada:

Input:

```text
add Keiko 88
list
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > add Keiko 88
    TODO: add 88 for Keiko (0 students)
    > list
    Unknown command: list
    > quit

Di starter, `main` masih membaca sendiri nama dan nilai untuk `add`.
Kamu boleh membiarkannya di sana, atau memindahkannya ke fungsi untuk
`add` supaya `main` hanya membaca perintahnya. Bagian Petunjuk
membandingkan keduanya.

Loop di starter adalah
`while (std::cout << "> " && std::cin >> command)`. Kondisinya
mencetak prompt lalu membaca perintah, dengan urutan itu:

- `std::cout << "> "` mencetak prompt. Seperti `std::cin >> number` di
  Bab 10, ia mengembalikan stream-nya, dan stream di dalam kondisi
  bernilai benar selama stream itu bekerja. Mencetak ke layar hampir
  tidak pernah gagal, jadi bagian ini bernilai benar.
- `std::cin >> command` membaca kata berikutnya, dan bernilai benar
  kalau pembacaannya berhasil.
- `&&` dievaluasi dari kiri ke kanan, jadi prompt muncul sebelum setiap
  pembacaan. Kalau input-nya habis (Ctrl + D) atau pembacaannya gagal,
  kondisinya bernilai salah dan loop-nya berhenti.

Tanpa prompt di dalam kondisi, `main` memerlukan `std::cout << "> ";`
satu kali sebelum loop dan sekali lagi di akhir isinya, dan `continue`
yang ditambahkan nanti akan melewati yang kedua. Proyek Bagian 5 dan
6 memakai loop yang sama.

Coba `finished.cpp` hanya setelah versimu sendiri bekerja, atau kalau
kamu macet di satu langkah. Bandingkan keduanya sesudahnya: ada lebih
dari satu solusi yang baik.

## Rancangan

Keputusan utamanya adalah cara menyimpan data. Seorang siswa punya nama
dan daftar nilai, dan kamu mencari siswa berdasarkan nama:

```cpp
using GradeBook = std::map<std::string, std::vector<double>>;
```

Baris `using` ini adalah **type alias**: ia memberi nama pendek untuk
tipe yang panjang, dan sejak itu `GradeBook` berarti
`std::map<std::string, std::vector<double>>`. Ini tidak ada hubungannya
dengan `using namespace std;` dari Bab 3, yang tidak dipakai di buku
ini.

Mengapa container ini, dan bukan yang lain?

- **Map dari nama.** Setiap perintah kecuali `quit` berawal dari sebuah
  nama, atau dari semua nama secara berurutan. Map menemukan nama
  dengan cepat dan menjaga nama-namanya terurut, jadi `list` mencetaknya
  sesuai abjad tanpa kerja tambahan.
- **Vector sebagai nilai di map.** Seorang siswa bisa punya
  berapa pun nilai, dan urutan penambahannya mungkin penting nanti,
  untuk pengembangan seperti "tampilkan tiga nilai terakhir". Vector
  menyimpan semuanya, berurutan, termasuk yang sama. Set akan
  menghilangkan angka 88 yang kedua.
- **`double` untuk nilainya.** Contohnya punya 79.5, dan rata-rata
  bagaimanapun punya angka di belakang koma.

Apa yang *tidak* disimpan program sama pentingnya. Rata-rata dan nilai
terbaik tidak disimpan di mana pun. Keduanya dihitung dari nilai-nilai
itu setiap kali dibutuhkan. Kalau disimpan, setiap `add` harus
memperbaruinya, dan lupa sekali saja akan membuatnya salah. Nilai yang
bisa dihitung dari nilai lain biasanya sebaiknya dihitung.

Lalu tulis satu fungsi untuk setiap perintah:

| Fungsi | Parameter | Alasan |
|---|---|---|
| `add_score` | `GradeBook&` | mengubah buku nilai |
| `list_students` | `const GradeBook&` | hanya membaca |
| `print_top` | `const GradeBook&` | hanya membaca |

Tipe parameternya mengikuti aturan dari Bab 13. `const` pada kedua
fungsi pembaca adalah janji yang diperiksa compiler. Kalau
`list_students` tidak sengaja memakai `book[name]`, yang bisa
menambahkan entri, kodenya tidak akan bisa di-compile, seperti yang
ditunjukkan `exercises/15/06-const-map.cpp`.

`average` mendapat fungsinya sendiri, karena `list` dan `top`
sama-sama membutuhkannya. Fungsi itu menerima
`const std::vector<double>&` dan mengembalikan `double`. Ia tidak
mencetak. Dengan begitu ia bisa dipakai di kedua tempat, dan mudah diuji
sendiri.

## Membangunnya bertahap

Jangan menulis seluruh program lalu baru meng-compile-nya. Bangun satu
langkah setiap kali, compile setelah setiap langkah, dan uji langkah itu
sebelum kamu memulai yang berikutnya. Kalau ada yang rusak, kamu tahu
masalahnya ada di beberapa baris terakhir yang kamu tulis.

### Tahap 1: menyimpan nilai

Isi `add_score`. Satu baris sudah cukup, dengan perilaku `[]` dari
Bab 15. Untuk melihat bahwa ini bekerja sebelum `list` ada, cetak
`book.size()` dan `book[name].size()` di akhir fungsi itu untuk
sementara. Uji:

- siswa yang sama dua kali: jumlah siswa tetap, jumlah nilainya
  bertambah
- dua siswa yang berbeda: jumlah siswa bertambah

Hapus output uji itu ketika kamu lanjut.

### Tahap 2: list

Tulis `average` dulu, lalu `list_students`. Pakai range-based `for` atas
map dengan structured binding, seperti di Bab 15, dan `std::format`
dengan lebar kolom, seperti di Bab 8. Pilih lebarnya supaya header dan
baris-barisnya sejajar: header memakai lebar yang sama dengan
baris-barisnya. `std::ranges::max` dari Bab 16 memberikan nilai
terbaik.

`std::ranges::max` tidak boleh dipanggil pada vector kosong. Di sini
itu tidak mungkin terjadi: seorang siswa hanya masuk ke map lewat
`add_score`, yang menambahkan sebuah nilai pada saat yang sama. Tulis
alasan itu sebagai komentar di kodemu. Hal seperti itu bisa berhenti
benar setelah perubahan di kemudian hari, misalnya perintah
`remove-score`.

Uji `list` juga tanpa siswa. Hasilnya seharusnya header saja dan tidak
ada yang lain:

Input:

```text
list
top
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > list
    Name         Scores  Average   Best
    > top
    > quit

`top` tanpa siswa sama sekali tidak mencetak apa-apa. Itu bisa
diterima, tetapi pesan seperti "No students yet." akan lebih ramah.
Putuskan untuk versimu sendiri.

### Tahap 3: top

`print_top` membutuhkan siswa-siswa yang diurutkan menurut rata-rata,
dan map selalu terurut menurut nama. Jadi buat vector berisi pair, nama
dan rata-rata, urutkan dengan lambda, dan cetak tiga yang pertama
dengan `std::views::take`, seperti di tantangan Bab 16.

Berikan jumlah tempatnya ke fungsi itu sebagai parameter, `count`,
alih-alih menulis 3 di dalamnya. `main` lalu memutuskan berapa yang
ditampilkan, dan perintah `top 5` nanti menjadi perubahan kecil.

Uji dengan kurang dari tiga siswa, dan dengan dua siswa yang
rata-ratanya sama. Di contoh di bagian atas, Budi dan Keiko sama-sama
punya 91.0. `sort` biasa boleh menaruh keduanya dalam urutan mana pun.
Putuskan apa yang kamu inginkan: `stable_sort` menjaga urutan abjad
yang dimiliki entri-entrinya saat keluar dari map, dan perbandingan
kedua, menurut nama, membuat aturannya terlihat di kode.
`finished.cpp` memakai `stable_sort`.

### Tahap 4: input yang salah

Di tahap inilah sebagian besar pekerjaannya. Uji setiap jenis input
yang salah secara terpisah:

| Input | Apa yang salah | Apa yang seharusnya terjadi |
|---|---|---|
| `add Budi 120` | angkanya di luar 0 sampai 100 | sebuah pesan, tidak ada yang disimpan |
| `add Arif ninety` | nilainya bukan angka | sebuah pesan, `std::cin` dipulihkan |
| `add Keiko`, lalu Enter | nilainya tidak ada | lihat di bawah |
| `remove Keiko` | perintah tidak dikenal dengan satu kata sesudahnya | satu pesan |

Setelah pembacaan yang gagal, `std::cin` menolak membaca apa pun sampai
dipulihkan, dan teks yang salah itu masih menunggu. Pulihkan dan lewati
sisa barisnya, seperti di Bab 10. `finished.cpp` menaruh kedua baris
itu di sebuah fungsi kecil, `skip_line`, karena dua tempat
membutuhkannya.

Nilai yang tidak ada adalah kasus yang mengejutkan. `std::cin >> score`
tidak berhenti di akhir baris. Ia menunggu kata berikutnya, di baris
mana pun kata itu berada:

Input:

```text
add Keiko
list
list
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > add Keiko
    list
    Usage: add NAME SCORE
    > list
    Name         Scores  Average   Best
    > quit

`list` yang pertama terbaca sebagai nilai, gagal, lalu dilewati bersama
sisa barisnya. Hanya `list` yang kedua yang dijalankan sebagai perintah.
Membaca kata demi kata tidak bisa tahu di mana sebuah baris berakhir.
Membaca seluruh baris dengan `std::getline` lalu memecahnya akan
memperbaiki ini, dan itu pengembangan yang bagus setelah bagian lainnya
bekerja.

Untuk perintah yang tidak dikenal, sisa barisnya juga harus dilewati.
Tanpa itu, `remove Keiko` akan memberi dua pesan: satu untuk `remove`,
dan satu untuk `Keiko`, yang akan dibaca loop sebagai perintah
berikutnya. Dengan `skip_line`, hanya ada satu:

Input:

```text
remove Keiko
quit
```

Output:

    Commands: add NAME SCORE, list, top, quit
    > remove Keiko
    Unknown command: remove
    > quit

### Tahap 5: merapikan

Lihat lagi `main`. Setiap perintah seharusnya berupa satu `else if`
dengan satu panggilan fungsi. Kalau ada cabang yang berisi lebih dari
satu atau dua baris, pindahkan kode itu ke dalam fungsinya. Lalu
periksa sekali lagi tipe parameternya terhadap tabel di atas, dan
compile dengan semua warning. Seharusnya tidak ada satu pun.

Terakhir, jalankan sesi lengkap dari bagian atas halaman ini dan
bandingkan output-mu dengannya baris demi baris.

## Petunjuk

- `book[name].push_back(score)` membuat data siswanya kalau belum ada.
- Tulis `average` dulu. `list` dan `top` sama-sama memakainya.
- Untuk `top`, buat vector berisi nama dan rata-rata, lalu urutkan
  seperti di tantangan Bab 16.
- Setelah pembacaan yang gagal, pulihkan `std::cin` dan lewati barisnya,
  seperti di Bab 10. `finished.cpp` punya fungsi kecil untuk itu,
  `skip_line`.
- Di starter, `main` membaca nama dan nilainya lalu memberikannya ke
  `add_score`. Di `finished.cpp`, `add_score` membacanya sendiri,
  supaya pemeriksaan input yang salah berada di sebelah pembacaannya.
  Keduanya masuk akal. Cara kedua membuat `main` tetap satu panggilan
  per perintah.
- `std::accumulate` membutuhkan `0.0` sebagai nilai awal untuk
  `double`, kalau tidak jumlahnya kehilangan angka di belakang koma.
  Bab 16 menunjukkan alasannya.

## Ide pengembangan

- Perintah `remove NAME`.
- Perintah `show NAME` yang menampilkan semua nilai satu siswa.
- Batang dari karakter `#` di samping setiap rata-rata.
- Perintah `top N` yang membaca jumlah tempatnya.
- Perintah `stats` yang mencetak rata-rata semua nilai dari semua
  siswa. Pikirkan apakah itu sama dengan rata-rata dari rata-ratanya.
  Tidak sama, kalau siswa-siswanya punya jumlah nilai yang berbeda.

Nama di sini hanya satu kata, dan semuanya hilang saat program berakhir.
Menyimpan ke file dibahas di Bagian 7.

Berikutnya [Bab 17, Struct dan enum](17-structs-and-enums.html).
