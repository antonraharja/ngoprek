// Contoh Bab 05: bentuk-bentuk perulangan for.
//
// Compile:  g++ -std=c++17 -O2 -o forloop exercises/05/01-for.cpp
// Jalankan: ./forloop

#include <iostream>
using namespace std;

int main() {
    for (int i = 1; i <= 5; i++) cout << i << " ";
    cout << "\n";

    for (int i = 5; i >= 1; i--) cout << i << " ";
    cout << "\n";

    for (int i = 0; i < 10; i += 2) cout << i << " ";
    cout << "\n";

    // break dan continue
    for (int i = 1; i <= 100; i++) {
        if (i % 3 != 0) continue;
        if (i > 20) break;
        cout << i << " ";
    }
    cout << "\n";
    return 0;
}
