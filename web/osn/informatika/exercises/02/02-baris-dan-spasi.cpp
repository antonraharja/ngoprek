// Contoh Bab 02: endl, "\n", dan keluaran yang menempel.
//
// Compile:  g++ -std=c++17 -O2 -o baris exercises/02/02-baris-dan-spasi.cpp
// Jalankan: ./baris

#include <iostream>
using namespace std;

int main() {
    cout << "baris satu" << endl;
    cout << "baris dua\n";

    // Dua pernyataan di bawah tidak pindah baris, jadi hasilnya menempel.
    cout << "Halo";
    cout << "OSN";
    cout << endl;

    // Beberapa nilai dalam satu pernyataan.
    int nilai = 90;
    cout << "Nilai: " << nilai << endl;

    // Coba ini: hapus endl pada baris pertama, compile ulang, lihat hasilnya.
    return 0;
}
