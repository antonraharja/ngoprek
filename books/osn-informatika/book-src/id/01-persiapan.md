# 01. Persiapan

Sebelum bisa menulis program C++, ada empat hal yang perlu disiapkan:

1. Compiler C++ (program yang mengubah kode menjadi file yang bisa dijalankan).
2. Editor kode.
3. Terminal untuk mengetik perintah.
4. Akun di satu situs penilai daring (*online judge*) untuk berlatih.

Bab ini menyiapkan keempatnya di Windows 10 atau 11.

## 1. Pasang compiler C++

C++ tidak dijalankan langsung seperti bahasa skrip. Kode harus di-*compile*
dulu menjadi file `.exe`, baru file itu yang dijalankan. Program yang
melakukannya bernama **compiler**; yang dipakai di buku ini adalah **g++**
dari paket **MinGW-w64**.

Pilih **salah satu** cara di bawah. Kalau cara pertama gagal, coba cara kedua.

### Cara A: winget

Windows 10 dan 11 sudah membawa `winget`, alat pemasang software lewat baris
perintah.

1. Tekan **tombol Windows**, ketik **`PowerShell`**, lalu buka.
2. Ketik:

        winget search mingw

    Sebuah tabel muncul berisi paket yang namanya mengandung "mingw". Cari
    paket MinGW-w64 (biasanya terbit dari **MSYS2** atau **BrechtSanders**,
    nama penerbitnya ada di kolom **Source**/**Id**). Salin nilai di kolom
    **Id**.
3. Pasang dengan:

        winget install --id <tempel-id-nya-di-sini>

4. Tutup PowerShell, lalu buka jendela **baru**. Langkah ini penting: hanya
   jendela baru yang membaca perubahan `PATH` dari installer.
5. Periksa hasilnya:

        g++ --version

    Kamu seharusnya melihat baris yang diawali `g++ (...)` diikuti nomor versi.
    Kalau muncul, compiler sudah siap. Lanjut ke bagian 2.

::: warn
Kalau `g++ --version` menjawab `'g++' is not recognized as the name of a
cmdlet, function, script file, or operable program`, artinya folder compiler
belum masuk `PATH`. Pakai Cara B.
:::

### Cara B: w64devkit (portabel)

1. Cari di web **w64devkit release** dan buka halaman rilisnya di GitHub.
2. Unduh berkas `w64devkit-x.y.z.zip` (bukan versi `-fortran` atau
   `-git`, kecuali kamu memang memerlukannya).
3. Ekstrak ke `C:\w64devkit`. Di dalamnya ada folder `bin` yang berisi
   `g++.exe`.
4. Tambahkan `C:\w64devkit\bin` ke `PATH`:
    - Tekan **tombol Windows**, ketik **`environment variables`**, buka
      **Edit the system environment variables**.
    - Klik **Environment Variables...**.
    - Di bagian **User variables**, pilih **Path**, klik **Edit...**.
    - Klik **New**, ketik `C:\w64devkit\bin`, klik **OK** di setiap jendela.
5. Buka jendela PowerShell baru, jalankan `g++ --version`. Nomor versi
   seharusnya muncul.

## 2. Pasang editor kode

Gunakan **Visual Studio Code** (disingkat *VS Code*). Gratis, jalan di
Windows, dan dipakai banyak programmer profesional.

1. Buka <https://code.visualstudio.com> dan unduh installer-nya.
2. Jalankan. Di layar **Select Additional Tasks**, centang **Add to PATH**
   dan **Register Code as an editor for supported file types**.
3. Buka VS Code setelah pemasangan selesai.
4. Pasang ekstensi C++:
    - Klik ikon **Extensions** di bilah kiri (atau **Ctrl + Shift + X**).
    - Ketik **`C++`** di kotak pencarian.
    - Pilih ekstensi **C/C++** terbitan **Microsoft**.
    - Klik **Install**.

Ekstensi ini menambahkan pewarnaan sintaks, autocomplete, dan tanda error
langsung di file `.cpp`.

## 3. Terminal

VS Code punya terminal bawaan. Buka dengan **Ctrl + `** (tombol *backtick*,
biasanya di bawah **Esc**).

Di terminal inilah kamu mengetik dua perintah yang akan dipakai sepanjang
buku ini: satu untuk compile, satu untuk menjalankan hasilnya.

## 4. Uji semuanya

1. Di VS Code pilih **File → Open Folder...**, klik **New Folder**, beri nama
   `osn`, klik **Select Folder**.
2. Tekan **Ctrl + N** untuk file baru.
3. Ketik:

        #include <iostream>
        using namespace std;

        int main() {
            cout << "Halo, OSN!" << endl;
            return 0;
        }

4. Simpan sebagai `halo.cpp` di folder itu (**Ctrl + S**).
5. Buka terminal (**Ctrl + `**) dan ketik dua perintah ini:

        g++ -std=c++17 -O2 -o halo halo.cpp
        ./halo

Keluarannya:

    Halo, OSN!

Kalau baris itu muncul, seluruh persiapan sudah beres.

::: note
Perintah pertama membaca `halo.cpp` dan menghasilkan `halo.exe`. Perintah
kedua menjalankan `halo.exe`. Di PowerShell, `./halo` dan `.\halo.exe`
sama-sama bekerja. Setiap kali kode diubah, **compile ulang** dulu —
menjalankan `./halo` saja akan memakai hasil compile yang lama.
:::

Arti dua tanda tambahan pada perintah compile:

| Bagian        | Arti                                                        |
|---------------|-------------------------------------------------------------|
| `-std=c++17`  | pakai aturan bahasa C++ versi 2017                           |
| `-O2`         | optimalkan kecepatan program hasil compile                   |
| `-o halo`     | beri nama `halo` untuk file hasilnya                         |

Standar `c++17` dipilih karena dipakai di banyak lomba pemrograman, termasuk
penilai daring yang akan kita pakai.

## 5. Daftar di satu penilai daring

Di OSN, jawaban dikirim ke sebuah program penilai: ia menjalankan kodemu
dengan banyak berkas masukan, membandingkan keluaranmu dengan jawaban benar,
lalu memberi nilai. Berlatih di sistem yang mirip sejak awal membuat format
soal OSN terasa biasa.

Dua pilihan yang umum dipakai pelajar Indonesia:

- **TLX** (<https://tlx.toki.id>) — dikelola TOKI, berisi arsip soal OSN dan
  latihan berbahasa Indonesia.
- **Codeforces** (<https://codeforces.com>) — berbahasa Inggris, soalnya
  sangat banyak dan ada kontes rutin.

Buat akun di salah satunya sekarang. Mulai Bagian 2, beberapa PR meminta kamu
mengirim jawaban ke sana, bukan sekadar menjalankannya di komputer sendiri.

::: note
Program untuk penilai daring **membaca dari masukan standar dan menulis ke
keluaran standar** — tidak boleh ada pertanyaan seperti `Masukkan angka: `
kecuali soal memintanya. Bab 03 membahas aturan ini secara rinci.
:::

## Kalau ada yang gagal

| Gejala                                        | Penyebab yang paling sering                       |
|-----------------------------------------------|---------------------------------------------------|
| `'g++' is not recognized`                     | `PATH` belum berisi folder compiler, atau jendela terminal belum dibuka ulang |
| `undefined reference to 'main'`               | fungsi `main` salah tulis, atau file yang di-compile bukan file yang dimaksud |
| `No such file or directory` saat compile      | nama file salah, atau terminal berada di folder lain |
| `./halo` tidak dikenali                       | compile gagal sehingga `halo.exe` belum ada       |

Untuk memeriksa terminal sedang berada di folder mana, ketik `pwd`. Untuk
melihat isi foldernya, ketik `ls`.

Bab berikutnya menulis program C++ pertama dan membedah setiap barisnya.
