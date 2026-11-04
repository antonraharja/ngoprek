// Latihan bergaya OSN, Bab 04, soal 3 -- pembahasan.
//
// Setiap juri memberi satu suara ke nilai yang lebih tinggi; nilai sama
// berarti juri itu tidak memilih siapa pun.

#include <iostream>
using namespace std;

int main() {
    int a1, b1, a2, b2, a3, b3;
    cin >> a1 >> b1 >> a2 >> b2 >> a3 >> b3;

    int suaraA = 0, suaraB = 0;

    if (a1 > b1) suaraA++;
    else if (b1 > a1) suaraB++;

    if (a2 > b2) suaraA++;
    else if (b2 > a2) suaraB++;

    if (a3 > b3) suaraA++;
    else if (b3 > a3) suaraB++;

    if (suaraA > suaraB) cout << "A\n";
    else if (suaraB > suaraA) cout << "B\n";
    else cout << "SERI\n";

    return 0;
}
