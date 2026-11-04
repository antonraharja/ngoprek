// Contoh Bab 07: array dua dimensi.
//
// Compile:  g++ -std=c++17 -O2 -o grid exercises/07/04-dua-dimensi.cpp
// Jalankan: ./grid
// Contoh masukan: 2 3
//                 1 2 3
//                 4 5 6

#include <iostream>
using namespace std;

int grid[105][105];

int main() {
    int baris, kolom;
    cin >> baris >> kolom;

    for (int i = 0; i < baris; i++)
        for (int j = 0; j < kolom; j++)
            cin >> grid[i][j];

    for (int i = 0; i < baris; i++) {
        long long jumlah = 0;
        for (int j = 0; j < kolom; j++) jumlah += grid[i][j];
        cout << "baris " << i << " jumlah " << jumlah << "\n";
    }
    return 0;
}
