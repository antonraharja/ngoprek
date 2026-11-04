// Contoh Bab 02: komentar satu baris dan komentar beberapa baris.
//
// Compile:  g++ -std=c++17 -O2 -o komentar exercises/02/03-komentar.cpp
// Jalankan: ./komentar

#include <iostream>
using namespace std;

int main() {
    cout << "baris ini dicetak\n";

    // cout << "baris ini tidak dicetak karena diawali //\n";

    /* Komentar beberapa baris dipakai untuk mencatat ide penyelesaian,
       misalnya: cetak tiga baris, lalu berhenti. */
    cout << "baris kedua\n";
    cout << "baris ketiga\n";

    // Coba ini: tambahkan // di depan baris "baris kedua", compile ulang.
    return 0;
}
