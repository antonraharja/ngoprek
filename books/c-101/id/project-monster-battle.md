# Mini-proyek Bagian 7: Pertarungan Monster

Proyek Bagian 7 yang kedua adalah pertarungan bergiliran kecil: kamu
melawan monster, satu ronde demi satu ronde, sampai salah satu tidak
punya hit point lagi. Kedua pihak adalah nilai dari tipe struct yang
sama, tiga aksinya adalah enum, dan monsternya diambil dari array
struct. Proyek ini memakai struct dengan designated initializer, fungsi
yang menerima `struct fighter *` atau `const struct fighter *`, enum
dengan tabel nama, `switch` dengan case untuk setiap enumerator, angka
acak, dan pola input dari bagian-bagian sebelumnya.

## Apa yang harus dibuat

Sebuah program yang, saat dijalankan:

1. Menanyakan nama pemain, dan bertanya lagi selama namanya kosong.
2. Memilih satu monster secara acak dari tabel berisi tiga: Goblin,
   Skeleton, dan Troll, masing-masing dengan angkanya sendiri.
3. Mengulang ronde selama kedua petarung masih hidup. Setiap ronde:
    - mencetak nomor ronde dan kedua petarung (nama, HP, potion),
    - mencetak menu tiga aksi, `attack`, `defend`, dan `heal`, lalu
      membaca angka dari 1 sampai 3,
    - menolak heal kalau pemain tidak punya potion lagi, lalu bertanya
      lagi,
    - membiarkan monster memilih aksinya sendiri,
    - menjalankan aksi pemain, lalu aksi monster kalau monsternya masih
      hidup, dan mencetak satu baris log pertarungan untuk masing-masing.
4. Sesudah ronde terakhir, mencetak siapa yang menang, dalam berapa
   ronde, dan kedua petarung.
5. Di akhir input, di prompt mana pun, berhenti dengan `return 1;`.

Aturannya:

- **Attack**: damage-nya angka acak dari 1 sampai `attack` milik
  penyerang, dikurangi `defence` milik yang bertahan. Kalau yang
  bertahan memilih defend di ronde yang sama, damage-nya dibagi dua.
  Setiap serangan mengenai paling sedikit 1.
- **Defend**: melindungi selama satu ronde penuh, jadi juga membagi dua
  serangan yang datang sebelum atau sesudahnya di ronde itu.
- **Heal**: memakai satu potion dan menambah 5 sampai 10 hit point
  secara acak, tapi tidak pernah melewati batas maksimum.
- HP tidak pernah di bawah 0. Pemain bertindak duluan, dan monster
  dengan HP 0 tidak bertindak.

Satu permainan lengkap:

```bash
./monster-battle
```

Output:

    Monster Battle
    Your name: Keiko
    A Goblin appears!

    -- Round 1 --
      Keiko      HP 30/30  potions 2
      Goblin     HP 20/20  potions 1
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 9.
    Goblin hits Keiko for 5.

    -- Round 2 --
      Keiko      HP 25/30  potions 2
      Goblin     HP 11/20  potions 1
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 9.
    Goblin hits Keiko for 1.

    -- Round 3 --
      Keiko      HP 24/30  potions 2
      Goblin     HP  2/20  potions 1
    1) attack  2) defend  3) heal
    Your action: attack
    Enter a number from 1 to 3: 2
    Keiko defends.
    Goblin drinks a potion and heals 8.

    -- Round 4 --
      Keiko      HP 24/30  potions 2
      Goblin     HP 10/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 8.
    Goblin hits Keiko for 4.

    -- Round 5 --
      Keiko      HP 20/30  potions 2
      Goblin     HP  2/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 3
    Keiko drinks a potion and heals 8.
    Goblin hits Keiko for 5.

    -- Round 6 --
      Keiko      HP 23/30  potions 1
      Goblin     HP  2/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 10.

    Keiko defeats the Goblin in 6 rounds.
      Keiko      HP 23/30  potions 1
      Goblin     HP  0/20  potions 0

Satu ronde saat monsternya bertahan, dari permainan lain:

    -- Round 7 --
      Keiko      HP 27/30  potions 1
      Goblin     HP 10/20  potions 0
    1) attack  2) defend  3) heal
    Your action: 1
    Keiko hits Goblin for 3 (blocked half).
    Goblin defends.

Akhir permainan yang dimenangkan monster:

    -- Round 7 --
      Budi       HP  6/30  potions 2
      Troll      HP 14/30  potions 1
    1) attack  2) defend  3) heal
    Your action: 1
    Budi hits Troll for 5.
    Troll hits Budi for 6.

    The Troll defeats Budi in 7 rounds.
      Budi       HP  0/30  potions 2
      Troll      HP  9/30  potions 1

Monster, damage, dan heal-nya acak, dan program mengisi seed generator
dengan `srand(time(NULL))`, jadi angkanya berbeda di setiap kali jalan.
Transkrip di atas diambil dari salinan program dengan seed tetap, supaya
satu kali jalan bisa diulang; program di folder proyek memakai waktu.

## File

Starter dan versi jadi ada di `projects/monster-battle/`:

- `starter.c`: struct, enum, kedua tabel, `read_in_range`,
  `fighter_print`, dan `fighter_take_hit` sudah jadi. File ini bisa
  langsung di-compile dan dijalankan: ia membaca nama, memilih monster,
  mencetak menu sekali, lalu berhenti. Komentar TODO memberi signature
  dan tugas setiap fungsi yang masih harus ditulis, dan loop
  pertarungan di `main`.
- `finished.c`: versi yang sudah berfungsi. Lihat setelah kamu mencoba
  punyamu.

Di folder `~/c-work`-mu, compile dan jalankan versimu dengan:

    gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o monster-battle projects/monster-battle/starter.c
    ./monster-battle

Program ini tidak memakai memori heap, tapi `-g -fsanitize=address`
(Bab 30) tetap menangkap pembacaan tabel dengan indeks yang salah.
Versi jadinya berjalan di bawahnya tanpa laporan.

## Datanya

Satu tipe struct menggambarkan kedua pihak:

```c
struct fighter {
    char name[50];
    int hp;
    int max_hp;
    int attack;         // the highest roll of an attack
    int defence;        // taken off every hit
    int potions;        // heals left
    bool defending;     // true for the round in which it chose defend
};
```

Aksinya adalah enum dengan hitungan di akhir, dan tabel nama yang
diindeks dengannya (Bab 33):

```c
enum action { ACTION_ATTACK, ACTION_DEFEND, ACTION_HEAL, ACTION_COUNT };

static const char *const ACTION_NAMES[ACTION_COUNT] = {
    [ACTION_ATTACK] = "attack",
    [ACTION_DEFEND] = "defend",
    [ACTION_HEAL] = "heal",
};
```

Monster-monsternya adalah array struct dengan designated initializer
(Bab 31). Member yang tidak disebut, seperti `defending`, dimulai dari
`0`, yang untuk `bool` berarti `false`:

```c
static const struct fighter MONSTERS[] = {
    {.name = "Goblin", .hp = 20, .max_hp = 20, .attack = 6, .defence = 0, .potions = 1},
    {.name = "Skeleton", .hp = 24, .max_hp = 24, .attack = 7, .defence = 1, .potions = 0},
    {.name = "Troll", .hp = 30, .max_hp = 30, .attack = 8, .defence = 1, .potions = 1},
};
```

`main` menyalin salah satunya ke variabelnya sendiri dengan `=`. Struct
ini tidak punya pointer, jadi salinannya lengkap (Bab 32), dan
pertarungan mengubah salinannya, bukan tabelnya. Karena itulah tabelnya
bisa `const`.

## Petunjuk

- **Pointer atau pointer `const`.** Fungsi yang mengubah petarung
  menerima `struct fighter *`: `fighter_take_hit`, `fighter_heal`.
  Fungsi yang hanya membaca menerima `const struct fighter *`:
  `fighter_is_alive`, `fighter_print`, `fighter_damage`,
  `monster_choose`. `fighter_attack(attacker, defender)` menerima
  keduanya, karena ia membaca penyerang dan mengubah yang bertahan.
  Petarung selalu menjadi parameter pertama, dan nama fungsinya diawali
  nama tipenya (Bab 32).
- **Angka acaknya.** `srand(time(NULL));` sekali, di awal `main`.
  `rand() % attacker->attack + 1` adalah angka dari 1 sampai `attack`,
  seperti dadu di Bab 12. `attack` harus paling sedikit 1: `rand() % 0`
  adalah pembagian dengan nol. `(size_t) rand() % monster_count` memilih
  indeks ke `MONSTERS`, dengan `monster_count` berisi
  `sizeof(MONSTERS) / sizeof(MONSTERS[0])`.
- **Urutan langkah damage.** Kurangi defence dulu, lalu bagi dua, lalu
  naikkan apa pun yang di bawah 1 menjadi 1. Lemparan 7 melawan defence
  1 yang sedang bertahan memberi (7 - 1) / 2 = 3. Pembagian bilangan
  bulat membuang setengahnya, jadi lemparan 2 memberi 0, dan langkah
  terakhir menjadikannya 1.
- **Switch-nya.** `fighter_act` punya satu case untuk masing-masing
  `ACTION_ATTACK`, `ACTION_DEFEND`, dan `ACTION_HEAL`, ditambah `case
  ACTION_COUNT: break;`, dan tanpa `default` (Bab 33). Setiap case
  memanggil satu fungsi, jadi tidak ada case yang butuh variabel
  sendiri. Hilangkan satu case untuk melihat kenapa tidak ada `default`:

```
projects/monster-battle/finished.c: In function 'fighter_act':
projects/monster-battle/finished.c:110:5: warning: enumeration value 'ACTION_HEAL' not handled in switch [-Wswitch]
  110 |     switch (action) {
      |     ^~~~~~
```

- **Dari nomor menu ke enum.** Loop menunya adalah `for (enum action a
  = ACTION_ATTACK; a < ACTION_COUNT; a++)`, yang mencetak `(int) a + 1`
  dan `ACTION_NAMES[a]`. Angka yang dibaca kembali berjalan ke arah
  sebaliknya: `(enum action) (choice - 1)`. `read_in_range(prompt, 1,
  ACTION_COUNT, &choice)` sudah memastikan itu indeks yang sah.
- **Potion habis.** `read_action` yang memeriksa ini, bukan
  `fighter_heal`, supaya pemain bisa memilih lagi di ronde yang sama:

```
-- Round 3 --
  Keiko      HP 29/30  potions 0
  Goblin     HP 20/20  potions 1
1) attack  2) defend  3) heal
Your action: 3
You have no potions left.
1) attack  2) defend  3) heal
Your action: 1
```

- **Defend sebelum siapa pun bertindak.** Kedua pilihan dibuat dulu.
  Lalu atur `player.defending = player_action == ACTION_DEFEND;` dan
  yang sama untuk monster, baru sesudah itu biarkan keduanya bertindak.
  Kalau flag monster baru diatur saat gilirannya tiba, serangan pemain
  yang lebih awal di ronde itu tidak akan dibagi dua. Pilihan baru di
  ronde berikutnya menimpa flag itu, jadi ia tidak perlu dikosongkan.
- **Pilihan monster** adalah beberapa `if` dengan `return`. Heal
  diperiksa pertama, jadi monster yang lemah dan masih punya potion
  selalu heal.
- **Akhir input.** Loop nama menanganinya di `main` dengan
  `return 1;`. Dalam pertarungan, `read_action` mengembalikan `false`,
  dan `main` mencetak `Battle abandoned.` lalu mengembalikan 1. Tekan
  Ctrl+D di prompt aksi untuk mengetesnya.
- **Loop-nya pasti berakhir.** Setiap serangan mengurangi paling sedikit
  1, dan potion bisa habis, jadi setiap pertarungan berakhir, bagaimanapun
  aksinya dipilih.

## Apa yang belum boleh kamu gunakan

- Modul sendiri, `fighter.h` dan `fighter.c`, dengan struct yang
  disembunyikan di balik header: itu Bab 35. Di sini semuanya tetap di
  satu file.
- Monster yang dibaca dari file (Bab 36), atau nama pemain yang
  diberikan lewat command line (Bab 37). Tabel dan prompt menggantikan
  keduanya.

## Tantangan yang lebih besar (opsional)

- **Beberapa monster berturut-turut.** Lawan setiap monster di
  `MONSTERS` secara bergiliran, atau tiga monster acak. Pemain membawa
  sisa HP dan potion dari pertarungan sebelumnya. Cetak berapa monster
  yang dikalahkan di akhir.
- **Riwayat pertarungan.** Simpan damage setiap serangan di `struct
  int_list` (Bab 32), atau di linked list (Bab 34), lalu cetak serangan
  terbesar dan rata-ratanya di akhir. Bebaskan list-nya di setiap jalan
  keluar dari `main`, termasuk akhir input, dan periksa dengan
  AddressSanitizer bahwa tidak ada yang bocor.
- **Aksi keempat.** Tambahkan `ACTION_FLEE` sebelum `ACTION_COUNT`,
  dengan nama di tabel: satu dari tiga kali, aksi ini mengakhiri
  pertarungan. Compile sebelum menulis case-nya dan baca warning
  `-Wswitch` yang menunjuk ke switch yang membutuhkannya.
- **Serangan kritis.** Satu dari sepuluh kali (`rand() % 10 == 0`),
  gandakan damage-nya dan cetak `Critical!` di baris log.

Tidak satu pun dari ini wajib untuk menganggap proyeknya selesai.

## Selesai?

Kalau pertarungannya berjalan sampai selesai dengan pemenang yang benar,
defend membagi dua serangan di rondenya, heal berhenti di batas
maksimum dan saat potion habis, dan akhir input menghentikan program di
prompt mana pun, Bagian 7 selesai. Lanjut ke [Bab 36 — File](36-files.html),
awal Bagian 8.
