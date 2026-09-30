// PR Bab 09, soal 3 -- pembahasan.
//
// Flowchart-nya menghitung faktorial: hasil = 1 * 2 * ... * n.

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long hasil = 1;
    int i = 1;
    while (i <= n) {
        hasil = hasil * i;
        i = i + 1;
    }

    cout << hasil << "\n";
    return 0;
}
