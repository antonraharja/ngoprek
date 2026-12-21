# 15. Map dan set — Solusi PR

File solusinya ada di `exercises/15/homework/solutions/`.

## Soal 1 — Kamus

**Cara memikirkannya.** Periksa, lalu baca.

```cpp
std::string word;
while (std::cin >> word) {
    if (dictionary.contains(word)) {
        std::cout << word << " = " << dictionary.at(word) << "\n";
    } else {
        std::cout << word << " is not in the dictionary\n";
    }
}
```

    cat
    cat = kucing
    dog
    dog is not in the dictionary
    water
    water = air

Kamusnya di sini `const`. Akibatnya `dictionary[word]` bahkan tidak bisa
di-compile, karena bisa menambahkan entri. Compiler melindungimu dari
jebakan yang dibahas di bab ini.

## Soal 2 — Jumlah huruf

**Cara memikirkannya.** Sama dengan menghitung kata, dengan `char`
sebagai key. `std::string(count, '*')` membuat bintangnya.

```cpp
std::map<char, int> counts;
for (char letter : text) {
    if (letter != ' ') {
        ++counts[letter];
    }
}
for (const auto& [letter, count] : counts) {
    std::cout << letter << ": " << std::string(count, '*') << "\n";
}
```

## Soal 3 — Teman yang sama

**Cara memikirkannya.** Telusuri satu set dan tanyakan ke set yang lain.

```cpp
for (const std::string& name : keiko) {
    if (dewi.contains(name)) {
        std::cout << name << "\n";
    }
}
```

**Kesalahan umum.**

- Dua nested loop yang membandingkan setiap pasangan. Itu berhasil,
  tetapi set bisa menjawab pertanyaannya secara langsung dan jauh lebih
  cepat.

## Tantangan — Anagram

**Cara memikirkannya.** Cari key yang sama untuk semua kata dalam satu
kelompok. Huruf-huruf yang sudah diurutkan adalah key seperti itu:
`listen` dan `silent` sama-sama menjadi `eilnst`. Nilainya kemudian
adalah vector berisi semua kata dalam kelompok itu.

```cpp
std::map<std::string, std::vector<std::string>> groups;
for (const std::string& word : words) {
    std::string key = word;
    std::ranges::sort(key);
    groups[key].push_back(word);
}
```

    apple
    listen silent
    stone notes onset

`groups[key].push_back(word)` mengandalkan perilaku yang sama seperti
saat menghitung: key yang belum ada dimulai dengan vector kosong.

**Kesalahan umum.**

- Mengurutkan `word` itu sendiri. Itu reference `const`, jadi tidak bisa
  di-compile. Urutkan salinannya.
