// PR Bab 04, soal 1 -- pembahasan.

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    // n % 2 bernilai 0, 1, atau -1. Memeriksa "== 0" aman untuk negatif;
    // memeriksa "== 1" tidak.
    if (n % 2 == 0) cout << "genap\n";
    else cout << "ganjil\n";

    return 0;
}
