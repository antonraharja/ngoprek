# 04. Membaca error compiler — Solusi PR

File solusinya ada di `exercises/04/homework/solutions/`.

## Soal 1 — Perbaiki satu

Pesan-pesan pertamanya:

    exercises/04/homework/01-fix-one.cpp:10:18: warning: missing terminating " character
       10 |     std::cout << "Level 1\n;
          |                  ^

String-nya dimulai dengan `"` dan barisnya berakhir sebelum ada `"` lagi.
Tambahkan tanda itu sebelum titik koma:

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    return 0;
}
```

Pesan-pesan lainnya adalah efek samping dan hilang bersama yang pertama.

## Soal 2 — Perbaiki tiga

**Cara memikirkannya.** Perbaiki error pertama saja, lalu compile lagi.

1. Baris yang mencetak `Level 1` tidak punya `;` di akhirnya.
2. `std:cout` punya satu titik dua. Seharusnya dua.
3. `}` penutup `main` tidak ada di akhir file.

```cpp
#include <iostream>

int main() {
    std::cout << "Level 1\n";
    std::cout << "Level 2\n";
    std::cout << "Level 3\n";
    return 0;
}
```

**Kesalahan umum.**

- Mencari `}` yang kurang di baris yang disebut g++. Yang disebut g++
  adalah akhir file, tempat ia berhenti mencari.

## Soal 3 — Output yang salah

Yang dicetak:

    Apples: 4
    Pears: 5
    Total: 45

`<< 4 << 5` mencetak 4, lalu 5 tepat di sebelahnya. Tidak ada yang
dijumlahkan. Pakai `+`:

```cpp
std::cout << "Total: " << 4 + 5 << "\n";
```

Compiler tidak memberi warning karena mencetak dua angka sepenuhnya sah.
Hanya manusia yang bisa melihat bahwa bukan itu yang diinginkan.

## Tantangan — Rusakkan

- **Tanpa `int`:** C++ mewajibkan sebuah tipe di depan setiap nama fungsi.
  Untuk `main`, g++ hanya memberi warning:
  `ISO C++ forbids declaration of 'main' with no type`.
- **Tanpa `{` pertama:** g++ mengharapkan isi `main` dan melaporkan error
  di baris berikutnya, bukan di baris tempat kamu menghapusnya.
- **`Main`:** file-nya bisa di-compile, tetapi langkah terakhir,
  **linking**, gagal dengan `undefined reference to 'main'`. C++
  membedakan huruf besar dan huruf kecil, jadi sekarang tidak ada `main`.
  Pesan linker tidak punya nomor baris, dan itulah cara mengenalinya.
- **Tanpa `std::`:** `'cout' was not declared in this scope`, dengan saran
  untuk menulis `std::cout`.

Sekarang kamu bisa mengenali keempatnya saat terjadi tanpa sengaja.
