// Contoh Bab 03: membaca dua bilangan dari masukan standar.
//
// Compile:  g++ -std=c++17 -O2 -o masukan exercises/03/03-masukan.cpp
// Jalankan: ./masukan
// Lalu ketik dua angka, misalnya: 10 3

#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;

    cout << a + b << "\n";
    cout << a - b << "\n";
    cout << a * b << "\n";
    cout << a / b << "\n";
    cout << a % b << "\n";
    return 0;
}
