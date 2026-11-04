// Contoh Bab 05: pola banyak kasus uji.
//
// Compile:  g++ -std=c++17 -O2 -o kasus exercises/05/06-banyak-kasus.cpp
// Jalankan: ./kasus
// Contoh masukan:
//   3
//   1 2
//   10 20
//   7 7

#include <iostream>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int a, b;
        cin >> a >> b;
        cout << a + b << "\n";
    }
    return 0;
}
