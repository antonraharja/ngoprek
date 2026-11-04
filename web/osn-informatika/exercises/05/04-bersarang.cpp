// Contoh Bab 05: perulangan bersarang.
//
// Compile:  g++ -std=c++17 -O2 -o bersarang exercises/05/04-bersarang.cpp
// Jalankan: ./bersarang

#include <iostream>
using namespace std;

int main() {
    for (int baris = 1; baris <= 4; baris++) {
        for (int kolom = 1; kolom <= baris; kolom++) {
            cout << "*";
        }
        cout << "\n";
    }

    // Coba ini: ubah supaya segitiganya terbalik (4 bintang di baris pertama).
    return 0;
}
