// PR Bab 07, soal 4 -- pembahasan.

#include <iostream>
using namespace std;

int grid[105][105];

int main() {
    int b, k;
    cin >> b >> k;

    for (int i = 0; i < b; i++)
        for (int j = 0; j < k; j++)
            cin >> grid[i][j];

    for (int i = 0; i < b; i++) {
        long long jumlah = 0;
        for (int j = 0; j < k; j++) jumlah += grid[i][j];
        cout << jumlah << "\n";
    }
    return 0;
}
