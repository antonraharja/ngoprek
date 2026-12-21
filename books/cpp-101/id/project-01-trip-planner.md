# Mini-proyek Bagian 2: Perencana Perjalanan

Buat program yang bertanya tentang perjalanan dengan mobil, lalu mencetak
waktu tempuh dan biaya bahan bakar per orang. Program ini memakai
variabel, aritmetika, input, dan `std::format`.

## Apa yang harus dibuat

    Destination: Yogyakarta
    Distance (km): 430
    Average speed (km/h): 70
    Fuel use (km per litre): 12
    Fuel price per litre: 10000
    People: 4

    Trip to Yogyakarta
    ------------------------------
    Driving time        6 h 09 min
    Fuel (litres)             35.8
    Fuel cost               358333
    Per person               89583

Persyaratan:

- Tujuan boleh mengandung spasi.
- Jarak, kecepatan, pemakaian bahan bakar, dan harga bahan bakar boleh
  berupa angka desimal.
- Waktu ditampilkan dalam jam dan menit, dengan dua digit untuk menit.
- Hasilnya rapi dalam dua kolom.

## File

`projects/01-trip-planner/` berisi `starter.cpp`, yang membaca tujuan dan
menyerahkan sisanya kepadamu, dan `finished.cpp`.

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/starter.cpp
    $ ./trip-planner

## Rencanakan dulu

Tulis rumusnya sebelum kodenya:

- waktu dalam jam = jarak / kecepatan
- liter = jarak / kilometer per liter
- biaya = liter * harga
- bagian per orang = biaya / jumlah orang

Lalu hitung contohnya dengan tangan, supaya kamu punya angka pembanding.

## Petunjuk

- Baca satu nilai dan cetak kembali sebelum kamu menambahkan yang
  berikutnya.
- Untuk waktu, hitung total **menit**, bulatkan dengan `std::round`,
  konversikan ke `int` dengan `static_cast`, lalu pakai `/` dan `%`.
- `{:02}` menampilkan angka dengan dua digit: 9 menjadi `09`.
- Supaya waktu sejajar seperti angka lainnya, format dulu menjadi string,
  lalu taruh string itu di kolom yang lebar.

## Coba rusak programnya

Masukkan 0 sebagai jumlah orang. Membagi `double` dengan nol tidak
menghentikan program. Hasilnya `inf`, singkatan dari infinity (tak
hingga). Sebaliknya, membagi `int` dengan nol biasanya membuat program
crash. Bagian 3 mengajarkan cara memeriksa input seperti itu.

Berikutnya [Bab 9, Keputusan](09-decisions.html).
