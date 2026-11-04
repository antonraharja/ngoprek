// Contoh Bab 04: rantai if / else if / else.
//
// Compile:  g++ -std=c++17 -O2 -o nilai exercises/04/01-nilai-huruf.cpp
// Jalankan: ./nilai

#include <iostream>
using namespace std;

int main() {
    int nilai = 73;

    if (nilai >= 90) {
        cout << "A\n";
    } else if (nilai >= 80) {
        cout << "B\n";
    } else if (nilai >= 70) {
        cout << "C\n";
    } else if (nilai >= 60) {
        cout << "D\n";
    } else {
        cout << "E\n";
    }

    // Coba ini: ubah nilai menjadi 90, 89, 70, lalu 59.
    return 0;
}
