// Contoh Bab 04: pola percabangan yang sering muncul di soal.
//
// Compile:  g++ -std=c++17 -O2 -o pola exercises/04/04-pola-soal.cpp
// Jalankan: ./pola
// Lalu ketik dua bilangan, misalnya: -12 8

#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;

    cout << (a % 2 == 0 ? "a genap" : "a ganjil") << "\n";
    cout << (a % 5 == 0 ? "a kelipatan 5" : "a bukan kelipatan 5") << "\n";

    int besar = (a > b) ? a : b;
    cout << "terbesar: " << besar << "\n";

    if (a > 0) cout << "a positif\n";
    else if (a < 0) cout << "a negatif\n";
    else cout << "a nol\n";

    return 0;
}
