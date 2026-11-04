// Contoh Bab 03: membaca angka sampai masukan habis.
//
// Compile:  g++ -std=c++17 -O2 -o habis exercises/03/05-baca-sampai-habis.cpp
// Jalankan: ./habis
// Ketik beberapa angka, lalu tekan Ctrl+Z (Windows) atau Ctrl+D (Linux).

#include <iostream>
using namespace std;

int main() {
    int x;
    int banyak = 0;
    long long total = 0;

    while (cin >> x) {
        banyak++;
        total += x;
    }

    cout << banyak << " " << total << "\n";
    return 0;
}
