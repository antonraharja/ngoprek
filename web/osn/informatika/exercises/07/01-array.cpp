// Contoh Bab 07: array, indeks, dan membaca n bilangan.
//
// Compile:  g++ -std=c++17 -O2 -o array exercises/07/01-array.cpp
// Jalankan: ./array
// Contoh masukan: 5
//                 3 1 4 1 5

#include <iostream>
using namespace std;

const int MAKS = 100005;
int a[MAKS];                 // array global: boleh besar

int main() {
    int b[5] = {3, 1, 4, 1, 5};
    cout << b[0] << " " << b[4] << "\n";
    b[2] = 99;
    cout << b[2] << "\n";

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << "\n";
    return 0;
}
