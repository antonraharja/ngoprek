// Contoh Bab 03: operator aritmetika, pembagian bulat, dan luapan int.
//
// Compile:  g++ -std=c++17 -O2 -o aritmetika exercises/03/02-aritmetika.cpp
// Jalankan: ./aritmetika

#include <iostream>
using namespace std;

int main() {
    cout << 7 / 2 << "\n";          // 3, pembagian bulat
    cout << 7 / 2.0 << "\n";        // 3.5
    cout << 17 % 5 << "\n";         // 2
    cout << 123 % 10 << "\n";       // 3, digit terakhir
    cout << 123 / 10 << "\n";       // 12, buang digit terakhir

    int a = 2000000000;
    int meluap = a + a;             // melebihi rentang int
    long long benar = 2000000000LL + 2000000000LL;
    cout << "int:       " << meluap << "\n";
    cout << "long long: " << benar << "\n";
    return 0;
}
