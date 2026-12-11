# Mini-proyek Bagian 3: Lembar Karakter

Proyek ini memakai seluruh Bagian 3: variabel, angka, string, menyusun
teks, dan input dari keyboard.

Program menanyakan beberapa hal tentang karakter game, lalu mencetak
lembar karakter berisi setiap jawaban dan dua nilai yang dihitungnya
sendiri.

## Apa yang harus dibuat

Sebuah program yang, saat dijalankan:

1. Menanyakan lima informasi tentang karakter, masing-masing di barisnya
   sendiri:
    - **Name** (teks, boleh berisi spasi)
    - **Class** (teks, seperti `Warrior`, `Mage`, `Rogue`)
    - **Level** (bilangan bulat)
    - **HP** (bilangan bulat, hit points)
    - **MP** (bilangan bulat, magic points)
2. Menghitung dua nilai:
    - **Power**, bilangan bulat: `hp + mp * 2 + level * 10`
    - **HP per level**, bilangan desimal: `hp` dibagi `level`, dicetak
      dengan satu digit di belakang titik
3. Menyusun judul berbentuk `<name> the <class>` dengan `snprintf`.
4. Mencetak lembarnya. Dengan jawaban `Keiko Tanaka`, `Mage`, `7`, `95`,
   dan `60`, satu kali jalan lengkap terlihat seperti ini:

        Name:  Keiko Tanaka
        Class: Mage
        Level: 7
        HP:    95
        MP:    60

        +------------------------------------+
        | CHARACTER SHEET                    |
        +------------------------------------+
        | Keiko Tanaka the Mage              |
        +------------------------------------+
        | Name    : Keiko Tanaka             |
        | Class   : Mage                     |
        | Level   : 7                        |
        | HP      : 95                       |
        | MP      : 60                       |
        +------------------------------------+
        | Power   : 285                      |
        | HP/level: 13.6                     |
        +------------------------------------+

Kotaknya tidak harus sama persis dengan yang ini. Yang penting, setiap
jawaban muncul dengan label, Power dan HP per level dihitung oleh program,
dan border kanan tetap di tempatnya untuk jawaban dengan panjang biasa.

## File

Starter dan versi jadi ada di `projects/02-character-sheet/`:

- `starter.c`: pertanyaan nama sudah dikerjakan untukmu, dan sisanya
  disusun dengan komentar TODO. File ini bisa langsung di-compile dan
  dijalankan: ia menanyakan nama dan mencetak satu baris pengganti, yang
  harus kamu ganti.
- `finished.c`: versi yang sudah berfungsi. Lihat setelah kamu mencoba
  punyamu.

Di terminal VS Code, di folder `c-work`-mu, compile dan jalankan versimu
dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -o sheet projects/02-character-sheet/starter.c
    .\sheet.exe

## Petunjuk

- Baca setiap jawaban dengan `fgets`, seperti di Bab 15. Jawaban teks
  mendapat baris `strcspn` untuk menghapus baris baru. Jawaban angka
  melewati `atoi`. Satu `char line[50]` cukup untuk ketiga angka.
- Beri nama dan class array-nya masing-masing. Keduanya dicetak di akhir,
  jadi tidak bisa berbagi satu array.
- `hp / level` membagi dua nilai `int` dan membuang desimalnya (Bab 12).
  Cast salah satu sisi dulu: `(double) hp / level`.
- Untuk judul, `snprintf` (Bab 14) dengan format `"%s the %s"` mengisi
  sebuah array `char`. Buat array-nya cukup besar untuk nama terpanjang,
  lima karakter `" the "`, class terpanjang, dan `'\0'`: dengan dua array
  berukuran 50, totalnya 49 + 5 + 49 + 1 = 104. Array yang lebih kecil
  membuat `snprintf` memotong judulnya, dan GCC memberi warning bahwa
  output-nya mungkin terpotong.
- Lebar field dari Bab 09 menjaga border kanan tetap di tempatnya. Di
  `printf("| Name    : %-25s|\n", name)`, nama diisi spasi sampai 25
  karakter. `%-25d` melakukan hal yang sama untuk angka, dan `%-25.1f`
  untuk desimal dengan satu digit. 2 + 10 + 25 + 1 = 38, lebar border
  `+` ditambah 36 tanda hubung ditambah `+`.
- Lebar field adalah batas minimum. Nama yang lebih dari 25 karakter
  dicetak utuh dan mendorong border kanan keluar dari barisnya. Itu tidak
  apa-apa.
- `puts("")` mencetak baris kosong di antara pertanyaan dan lembarnya.

## Apa yang belum boleh kamu gunakan

- `if` untuk memeriksa input. Kalau pengguna mengetik `abc` untuk HP,
  `atoi` memberikan `0` dan program berjalan terus. Kalau level-nya `0`,
  HP per level adalah pembagian dengan nol, dan tercetak sebagai `inf`.
  Keduanya tidak apa-apa untuk sekarang.
- Loop. Tulis setiap pertanyaan dan setiap baris lembar secara lengkap.
- Fungsi buatanmu sendiri. Hanya `main` dan fungsi library dari Bab 09
  sampai 15 yang dibutuhkan.

## Selesai?

Kalau lembarnya menampilkan setiap jawaban dengan label, Power dan HP per
level benar, dan program di-compile tanpa warning, kamu selesai. Lanjut ke
[Bab 16 — if, else dan switch](16-if-else-switch.html), tempat programmu
mulai membuat keputusan.
