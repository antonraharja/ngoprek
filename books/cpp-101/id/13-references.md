# 13. Reference dan const

Bab ini menjawab satu pertanyaan: saat kamu memberikan variabel ke
sebuah fungsi, apakah fungsi itu mendapat variabelnya atau salinannya?

## Secara default, salinan

```cpp
void heal_copy(int health) {
    health += 20;
}

void heal(int& health) {
    health += 20;
}

int main() {
    int health = 50;
    heal_copy(health);
    std::cout << "after heal_copy: " << health << "\n";
    heal(health);
    std::cout << "after heal: " << health << "\n";
```

    after heal_copy: 50
    after heal: 70

`heal_copy` menerima **salinan** (copy). Yang diubahnya adalah salinan
itu, yang hilang ketika fungsinya berakhir. Variabel di `main` tidak
tersentuh.

`heal` punya `&` setelah tipenya. Parameternya adalah **reference**:
nama lain untuk variabel milik pemanggil. Apa yang dilakukan fungsi
terhadapnya terjadi pada variabel aslinya.

## Apa itu reference

```cpp
int score = 10;
int& same = score;
int copy = score;

same += 5;
copy += 100;

std::cout << "score " << score << ", same " << same << ", copy " << copy << "\n";
```

    score 15, same 15, copy 110

`same` dan `score` adalah dua nama untuk satu tempat di memori. `copy`
punya tempatnya sendiri. Reference harus dihubungkan saat dibuat, dan
tetap terhubung ke variabel yang sama.

## Reference const

Menyalin sebuah `int` hampir tanpa biaya. Menyalin teks sejuta karakter
tidak. Reference menghindari penyalinan itu, tetapi juga mengizinkan
fungsi mengubah aslinya. `const` mencabut izin itu:

```cpp
int count_letter(const std::string& text, char wanted) {
    int count = 0;
    for (char letter : text) {
        if (letter == wanted) {
            ++count;
        }
    }
    return count;
}
```

`const std::string&` berarti: jangan salin, dan berjanji tidak mengubah.
Compiler memastikan kamu menepati janji itu. Tipe ini juga menerima teks
yang diketik langsung di dalam panggilan, seperti
`count_letter("tattoo", 't')`, sedangkan `&` biasa tidak.

## Mana yang dipakai

| Parameter | Dipakai untuk |
|---|---|
| `int x` | nilai kecil: `int`, `double`, `bool`, `char` |
| `const std::string& x` | membaca string, vector, dan tipe buatanmu sendiri |
| `std::string& x` | mengubah variabel milik pemanggil |

Lebih baik mengembalikan hasil daripada mengubah parameter.
`score = add_bonus(score, 50);` menunjukkan perubahannya di baris yang
memanggil. `add_bonus(score, 50);` menyembunyikannya.

## std::string_view

`std::string_view` dibuat untuk membaca teks. Ia adalah nilai kecil yang
mengatakan "teks ini, dari sini sampai sana", siapa pun pemiliknya:

```cpp
bool is_command(std::string_view text) {
    return text.starts_with('/');
}
```

Ia bekerja dengan `std::string` dan dengan teks dalam tanda kutip, tidak
pernah menyalin karakternya, dan diberikan tanpa `&`. Ia punya `size`,
`find`, `substr`, dan sebagian besar fungsi pembaca lain milik
`std::string`.

Ia tidak memiliki teksnya. Pakai untuk parameter. Jangan menyimpannya
setelah string yang dilihatnya sudah tidak ada.

## Reference yang hidup lebih lama dari variabelnya

Jangan pernah mengembalikan reference ke variabel milik fungsi itu
sendiri:

```cpp
const std::string& broken() {
    std::string text = "hello";
    return text;   // warning: reference to local variable 'text' returned
}
```

`text` dihancurkan ketika fungsinya berakhir, jadi reference-nya
menunjuk ke sesuatu yang sudah tidak ada. Ini disebut **dangling
reference**, dan memakainya adalah undefined behaviour. Kembalikan
nilainya: `std::string fine() { ... }`. Compiler pandai menghindari
penyalinan di situ.

::: try-this
Hapus `&` dari `heal` di `exercises/13/01-copy-or-reference.cpp` dan
jalankan. Lalu kembalikan dan panggil `heal(50)`. Baca error-nya: tidak
ada variabel yang bisa dihubungkan.
:::

## PR

::: homework
### Soal 1 — Menambah bonus

Buka `exercises/13/homework/01-add-bonus.cpp`. Program ini seharusnya
mencetak 150 tetapi mencetak 100. Perbaiki dengan satu karakter.

### Soal 2 — Parameter yang tepat

Buka `exercises/13/homework/02-right-parameter.cpp`. Program ini sudah
bekerja. Untuk setiap fungsi, putuskan apakah tipe parameternya pilihan
terbaik, dan ubah yang bukan. Output-nya harus tetap sama.

### Soal 3 — Mengurutkan

Buka `exercises/13/homework/03-order.cpp`. Tulis `order(a, b)`, yang
menukar dua variabel milik pemanggil kalau yang pertama lebih besar.

### Tantangan — Trim

Buka `exercises/13/homework/04-trim.cpp`. Kembalikan sebuah teks tanpa
spasi di kedua ujungnya. `std::string_view` punya `remove_prefix(n)` dan
`remove_suffix(n)`, yang memperkecil view-nya tanpa menyentuh teksnya.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](13-references-solutions.html).
