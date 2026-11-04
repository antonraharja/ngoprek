// PR Bab 03, tantangan -- pembahasan.
//
// Hasil sebelum perbaikan: 2112827392 (int meluap; angka pastinya bisa
// berbeda antar compiler)
// Hasil sesudah perbaikan: 3000000000000

#include <iostream>
using namespace std;

int main() {
    long long a = 2000000;
    long long b = 1500000;
    long long hasil = a * b;

    cout << hasil << "\n";
    return 0;
}
