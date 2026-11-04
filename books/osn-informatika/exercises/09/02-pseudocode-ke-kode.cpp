// Contoh Bab 09: pseudocode di komentar, terjemahannya di bawah.
//
// Pseudocode:
//   BACA n
//   jumlah <- 0
//   UNTUK i DARI 1 SAMPAI n
//       JIKA i habis dibagi 2
//           CETAK i
//           jumlah <- jumlah + i
//   CETAK jumlah
//
// Compile:  g++ -std=c++17 -O2 -o genap exercises/09/02-pseudocode-ke-kode.cpp
// Jalankan: ./genap
// Contoh masukan: 10

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    long long jumlah = 0;
    for (int i = 1; i <= n; i++) {
        if (i % 2 == 0) {
            cout << i << " ";
            jumlah += i;
        }
    }
    cout << "\n" << jumlah << "\n";

    // Coba ini: ubah pseudocode di atas menjadi "bilangan ganjil saja",
    // lalu sesuaikan kodenya.
    return 0;
}
