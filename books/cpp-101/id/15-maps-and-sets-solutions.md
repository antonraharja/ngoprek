# 15. Map dan set — Solusi PR

File solusinya ada di `exercises/15/homework/solutions/`. File yang
namanya mengandung `brackets`, `spaces`, atau `sort-word` adalah
kesalahan-kesalahan yang dibahas di halaman ini.

## Soal 1 — Kamus

**Cara memikirkannya.** Periksa, lalu baca.

Map-nya sudah berisi kata-katanya, jadi pekerjaannya ada di loop: untuk
setiap kata yang diketik, tanyakan apakah kata itu sebuah key. Kalau ya,
baca nilainya dengan `at`. Kalau tidak, cetak pesannya. `contains`
menjawab pertanyaan pertama tanpa mengubah map-nya, dan `at` membaca
tanpa mengubahnya.

```cpp
const std::map<std::string, std::string> dictionary = {
    {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};

std::string word;
while (std::cin >> word) {
    if (dictionary.contains(word)) {
        std::cout << word << " = " << dictionary.at(word) << "\n";
    } else {
        std::cout << word << " is not in the dictionary\n";
    }
}
```

Setiap terjemahan muncul begitu kamu menekan Enter. Tekan Ctrl + D di
baris kosong untuk mengakhiri input.

Input:

```text
cat
dog
water
```

Output:

    cat
    cat = kucing
    dog
    dog is not in the dictionary
    water
    water = air

Kamusnya di sini `const`. Akibatnya `dictionary[word]` bahkan tidak bisa
di-compile, karena bisa menambahkan entri. Compiler melindungimu dari
jebakan yang dibahas di bab ini. `exercises/15/06-const-map.cpp` di sana
menunjukkan pesan error-nya.

Membuat sebuah variabel `const` kalau variabel itu tidak boleh berubah
adalah kebiasaan yang layak dimiliki. Biayanya satu kata, dan compiler
lalu menemukan sekelompok kesalahan untukmu.

**Kesalahan umum.**

- Menguji dengan `[]`. Dengan map yang `const` ini tidak bisa
  di-compile, jadi versi ini tidak memakai `const`. Kelihatannya masuk
  akal, dan output-nya bahkan benar:

  ```cpp
  std::map<std::string, std::string> dictionary = {
      {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};

  std::string word;
  while (std::cin >> word) {
      if (dictionary[word] != "") {
          std::cout << word << " = " << dictionary[word] << "\n";
      } else {
          std::cout << word << " is not in the dictionary\n";
      }
  }
  std::cout << dictionary.size() << " entries now\n";
  ```

  Ketik kata-katanya dalam satu baris, lalu tekan Ctrl + D di baris
  kosong.

  Input:

  ```text
  cat dog fish water
  ```

  Output:

      cat dog fish water
      cat = kucing
      dog is not in the dictionary
      fish is not in the dictionary
      water = air
      5 entries now

  Map-nya mulai dengan tiga entri dan berakhir dengan lima. `dog` dan
  `fish` ditambahkan dengan terjemahan kosong oleh tes itu sendiri. Di
  program kecil, kamu tidak akan menyadarinya. Di program yang berjalan
  lama, map-nya bertambah besar dengan setiap kata yang tidak dikenal.
  Dan lain kali seseorang mencari `dog`, map-nya mengatakan kata itu ada,
  dengan nilai kosong.

- Memanggil `at` tanpa `contains`. Kata tidak dikenal yang pertama
  menghentikan programnya dengan `std::out_of_range`, seperti yang
  ditunjukkan `exercises/15/05-at-missing.cpp` di bab ini.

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

Input:

```text
banana bread
```

Output:

    banana bread
    a: ****
    b: **
    d: *
    e: *
    n: **
    r: *

Tipe key-nya `char`, satu karakter. Karakter dibandingkan menurut
kodenya, seperti string di bab ini, jadi huruf-hurufnya keluar dalam
urutan abjad. Tipe nilainya `int`, jadi huruf baru dimulai dari 0.

`std::string(count, '*')` memakai bentuk "jumlah dan nilai" yang sama
seperti `std::vector<int>(3, 7)` di Bab 14: `count` salinan dari `'*'`.

Programnya membaca dengan `std::getline`, jadi seluruh baris, termasuk
spasinya, ada di `text`. Dengan `std::cin >> text`, hanya kata pertama
yang akan dihitung.

**Kesalahan umum.**

- Lupa melewati spasi:

  Input:

  ```text
  cat dog fish water
  ```

  Output:

      cat dog fish water
       : ***
      a: **
      c: *
      d: *
      e: *
      f: *
      g: *
      h: *
      i: *
      o: *
      r: *
      s: *
      t: **
      w: *

  Baris pertama output-nya terlihat kosong, tetapi itu spasinya: tiga
  spasi di input, tiga bintang. Spasi punya kode yang lebih kecil dari
  setiap huruf, jadi spasi diurutkan paling depan.

- Mengira `A` dan `a` dihitung bersama. Keduanya karakter berbeda
  dengan kode berbeda, dan masing-masing mendapat entrinya sendiri,
  dengan semua huruf besar sebelum semua huruf kecil. Untuk
  menghitungnya bersama, ubah dulu setiap huruf menjadi huruf kecil.
  `std::tolower` dari `<cctype>` melakukan itu.

## Soal 3 — Teman yang sama

**Cara memikirkannya.** Telusuri satu set dan tanyakan ke set yang lain.

```cpp
for (const std::string& name : keiko) {
    if (dewi.contains(name)) {
        std::cout << name << "\n";
    }
}
```

    Budi
    Sari

Loop-nya menelusuri teman-teman Keiko dalam urutan terurut: Arif, Budi,
Sari. Untuk masing-masing, `dewi.contains(name)` bertanya ke set yang
lain. Arif tidak ada di sana, Budi dan Sari ada. Output-nya terurut,
karena loop-nya menelusuri set yang terurut.

Tidak penting set mana yang ditelusuri loop-nya. Nama yang ada di
kedua set hasilnya sama saja. Kalau satu set jauh lebih kecil, telusuri
yang kecil: dengan begitu pertanyaan yang diajukan lebih sedikit.

**Kesalahan umum.**

- Dua nested loop yang membandingkan setiap pasangan. Itu berhasil,
  tetapi set bisa menjawab pertanyaannya secara langsung dan jauh lebih
  cepat. Dengan seribu nama di setiap set, nested loop itu membuat
  sejuta perbandingan. Solusinya mengajukan seribu pertanyaan yang
  masing-masing butuh sekitar sepuluh langkah.
- Menghapus nama dari satu set selagi loop menelusurinya, supaya hanya
  yang sama yang tersisa. Itu merusak loop-nya. Cetak nama-namanya,
  atau kumpulkan di set ketiga.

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

for (const auto& [key, group] : groups) {
    for (const std::string& word : group) {
        std::cout << word << " ";
    }
    std::cout << "\n";
}
```

    apple
    listen silent
    stone notes onset

`groups[key].push_back(word)` mengandalkan perilaku yang sama seperti
saat menghitung: key yang belum ada dimulai dengan vector kosong.

Map-nya terisi seperti ini:

| Kata | Key | Kelompok sesudahnya |
|---|---|---|
| `listen` | `eilnst` | listen |
| `stone` | `enost` | stone |
| `silent` | `eilnst` | listen silent |
| `notes` | `enost` | stone notes |
| `apple` | `aelpp` | apple |
| `onset` | `enost` | stone notes onset |

Kelompok-kelompoknya dicetak sesuai urutan key-nya: `aelpp`, `eilnst`,
`enost`. Di dalam satu kelompok, kata-katanya tetap dalam urutan saat
ditambahkan, karena nilainya vector.

Key hanyalah alat bantu dan tidak dicetak. Loop-nya tetap menamainya di
`[key, group]`, karena structured binding butuh satu nama untuk setiap
bagian.

**Kesalahan umum.**

- Mengurutkan `word` itu sendiri. Itu reference `const`, jadi tidak bisa
  di-compile (pesannya dipendekkan):

      exercises/15/homework/solutions/04-anagrams-sort-word.cpp: In function ‘int main()’:
      exercises/15/homework/solutions/04-anagrams-sort-word.cpp:16:26: error: no match for call to ‘(const std::ranges::__sort_fn) (const std::string&)’
         16 |         std::ranges::sort(word);
            |         ~~~~~~~~~~~~~~~~~^~~~~~

  Pesannya tidak menyebut `const` secara terang-terangan, tetapi tipe di
  dalam kurungnya menyebutnya: `const std::string&`. `sort` butuh string
  yang boleh diubahnya. Urutkan salinannya, seperti yang dilakukan
  solusi dengan `std::string key = word;`. Bahkan tanpa `const`,
  mengurutkan `word` tetap salah, karena kata-kata aslinya lalu hilang
  dan programnya akan mencetak `eilnst`, bukan `listen`.

- Memakai `std::set` sebagai nilainya. Kata-katanya lalu terurut di
  dalam setiap kelompok, dan kata yang muncul dua kali di input hanya
  muncul sekali. Keduanya bisa jadi yang kamu inginkan, tetapi itu
  jawaban yang berbeda.
