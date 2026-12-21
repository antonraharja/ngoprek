# 21. Pointer dan masa hidup

Setiap variabel menempati suatu tempat di memori. Tempat itu punya
**alamat**, yaitu sebuah angka. **Pointer** adalah variabel yang
menyimpan alamat. Dengan pointer, object bisa saling merujuk, misalnya
ruangan-ruangan dalam sebuah game.

## Alamat dan nilai

```cpp
int score = 50;
int* pointer = &score;

std::cout << std::boolalpha;
std::cout << "value: " << *pointer << "\n";
*pointer = 80;
std::cout << "score: " << score << "\n";

int other = 7;
pointer = &other;
std::cout << "value: " << *pointer << "\n";

pointer = nullptr;
std::cout << "points at something: " << (pointer != nullptr) << "\n";
```

    value: 50
    score: 80
    value: 7
    points at something: false

| Kode | Dibaca sebagai |
|---|---|
| `int* pointer` | pointer ke sebuah `int` |
| `&score` | alamat dari `score` |
| `*pointer` | nilai yang ditunjuk pointer itu |
| `nullptr` | tidak menunjuk ke mana-mana |

Simbol `*` dan `&` masing-masing punya dua tugas. Setelah sebuah tipe,
keduanya membentuk pointer atau reference. Di depan sebuah variabel, `&`
mengambil alamatnya dan `*` menuju ke nilainya.

::: warn
Memakai `*pointer` saat isinya `nullptr` adalah undefined behaviour.
Dalam praktiknya, program biasanya berhenti dengan `Segmentation fault`.
Selalu beri pointer sebuah nilai saat kamu membuatnya, walaupun hanya
`nullptr`.
:::

## Pointer atau reference?

Keduanya merujuk ke object lain. Perbedaannya:

| Reference | Pointer |
|---|---|
| selalu merujuk ke sesuatu | boleh `nullptr` |
| selalu merujuk ke object yang sama | bisa diarahkan ke tempat lain |
| dipakai seperti object-nya sendiri | perlu `*` atau `->` |

Pakai reference kalau bisa. Pakai pointer kalau mungkin tidak ada yang
ditunjuk, atau kalau yang ditunjuk harus bisa berganti.

Pencarian yang bisa gagal adalah contoh yang umum:

```cpp
Player* find_player(std::vector<Player>& players, const std::string& name) {
    for (Player& player : players) {
        if (player.name == name) {
            return &player;
        }
    }
    return nullptr;
}
```

```cpp
if (Player* player = find_player(players, name)) {
    player->score += 5;
    std::cout << player->name << " now has " << player->score << "\n";
} else {
    std::cout << name << " is not playing\n";
}
```

    Arif now has 100
    Sari is not playing

`player->score` adalah singkatan dari `(*player).score`. Di dalam
kondisi, pointer dianggap `true` kalau isinya bukan `nullptr`.

## Masa hidup

Setiap object dibuat pada satu saat dan dihancurkan pada saat lain.
Waktu di antaranya adalah **masa hidup** (*lifetime*) object itu. Untuk
variabel biasa, masa hidupnya berakhir di kurung kurawal penutup
bloknya.

Class bisa bereaksi terhadap hal itu. **Destructor**, ditulis `~Name()`,
berjalan saat object dihancurkan:

```cpp
class Noisy {
public:
    explicit Noisy(std::string name) : name_(std::move(name)) {
        std::cout << "create " << name_ << "\n";
    }
    ~Noisy() { std::cout << "destroy " << name_ << "\n"; }

private:
    std::string name_;
};
```

```cpp
Noisy a("a");
{
    Noisy b("b");
    Noisy c("c");
    std::cout << "end of the inner block\n";
}
std::cout << "end of main\n";
```

    create a
    create b
    create c
    end of the inner block
    destroy c
    destroy b
    end of main
    destroy a

`b` dan `c` berakhir di kurung kurawal bagian dalam, dan `a` di akhir
`main`. Object dihancurkan dengan urutan terbalik dari urutan
pembuatannya. Kamu tidak pernah memanggil destructor sendiri, dan kamu
tidak mungkin lupa memanggilnya. Bab 23 melanjutkan dari sini.

## Dangling pointer

Pointer tidak membuat sebuah object tetap hidup. Kalau object-nya sudah
tidak ada, pointer-nya masih menyimpan alamat yang lama:

```cpp
int* pointer = nullptr;
{
    int number = 5;
    pointer = &number;
}
std::cout << *pointer;   // undefined behaviour: number is gone
```

Itu disebut **dangling pointer** (pointer yang menggantung). Dua
penyebab yang umum:

- mengembalikan alamat sebuah variabel lokal
- menyimpan pointer ke elemen sebuah vector, lalu menambah isi vector
  itu. Saat tempatnya habis, vector memindahkan semua elemennya ke
  tempat baru.

Aturannya: siapa pun yang memakai pointer harus yakin bahwa object-nya
hidup cukup lama. Bab 24 menunjukkan alat yang menemukan kesalahan
seperti ini.

::: try-this
Di `exercises/21/01-pointer.cpp`, cetak `pointer` itu sendiri, tanpa
`*`, sebelum isinya menjadi `nullptr`. Itulah alamatnya. Jalankan
programnya dua kali dan bandingkan.
:::

## PR

::: homework
### Soal 1 — Telusuri

Baca `exercises/21/homework/01-trace.cpp` dan tulis apa yang dicetaknya.
Buat gambar dengan kotak untuk variabel dan panah untuk pointer. Setelah
itu, jalankan.

### Soal 2 — Kata terpanjang

Buka `exercises/21/homework/02-longest.cpp`. Kembalikan pointer ke kata
terpanjang, atau `nullptr` kalau tidak ada kata sama sekali.

### Soal 3 — Dangling

Buka `exercises/21/homework/03-dangling.cpp`. Program itu mencetak bahwa
elemen pertama sudah berpindah. Jelaskan sebabnya, lalu ubah programnya
supaya `first` valid saat dipakai.

### Tantangan — Timer

Buka `exercises/21/homework/04-timer.cpp`. Program itu mengukur berapa
lama sebuah loop berjalan. Tulis class `Timer` yang menyimpan waktu di
constructor-nya dan mencetak waktu yang sudah lewat di destructor-nya.
Setelah itu, `main` hanya perlu `Timer timer("sum");` di awal.
:::

Macet atau sudah selesai? Buka
[halaman solusi PR](21-pointers-solutions.html).
