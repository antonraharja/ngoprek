# 16. Algoritma dan lambda — Solusi PR

File solusinya ada di `exercises/16/homework/solutions/`.

## Soal 1 — Urutan menurun

**Cara memikirkannya.** Urutkan dengan perbandingan yang dibalik. Library
sudah punya yang siap pakai, yaitu `std::greater()` dari `<functional>`.

```cpp
std::ranges::sort(scores, std::greater());
for (int score : scores | std::views::take(3)) {
    std::cout << score << " ";
}
```

Lambda `[](int a, int b) { return a > b; }` melakukan hal yang sama.
`take(3)` juga aman kalau skornya kurang dari tiga.

## Soal 2 — Pemeriksaan

**Cara memikirkannya.** Tiga kondisi yang digabung dengan `&&`. Dua yang
menyangkut karakter adalah pertanyaan tentang *ada* dan *tidak ada*.
Lambda yang diberi nama membuat baris terakhirnya mudah dibaca.

```cpp
bool is_strong(const std::string& password) {
    auto is_digit = [](char c) { return c >= '0' && c <= '9'; };
    auto is_space = [](char c) { return c == ' '; };

    return password.size() >= 8 && std::ranges::any_of(password, is_digit) &&
           std::ranges::none_of(password, is_space);
}
```

    true
    false
    false
    false

## Soal 3 — Ganti loop-nya

```cpp
auto adults = std::ranges::count_if(ages, [](int age) { return age >= 18; });
int youngest = std::ranges::min(ages);
int sum = std::accumulate(ages.begin(), ages.end(), 0);
```

`adults` memakai `auto` karena `count_if` mengembalikan tipe angka yang
lebih besar daripada `int`.

**Kesalahan umum.**

- Memanggil `std::ranges::min` pada vector kosong. Itu undefined
  behaviour. Loop aslinya punya masalah yang sama, dengan `ages[0]`.

## Tantangan — Kata teratas

**Cara memikirkannya.** Tiga langkah yang sudah kamu kenal: hitung dengan
map, salin ke vector, urutkan dengan lambda. Perbandingannya punya dua
tingkat. Pertama menurut jumlah, yang tertinggi dulu. Hanya kalau
jumlahnya sama, menurut kata.

```cpp
std::vector<std::pair<std::string, int>> entries(counts.begin(), counts.end());
std::ranges::sort(entries, [](const auto& a, const auto& b) {
    if (a.second != b.second) {
        return a.second > b.second;
    }
    return a.first < b.first;
});

for (const auto& [text, count] : entries | std::views::take(3)) {
    std::cout << text << " " << count << "\n";
}
```

    the cat and the dog and the bird
    the 3
    and 2
    bird 1

`const auto&` sebagai tipe parameter membiarkan compiler menentukan
sendiri tipe pair-nya.

**Kesalahan umum.**

- `a.second >= b.second`. Dua entri yang sama akan saling mendahului,
  yang melanggar aturan `sort` dan merupakan undefined behaviour.
