# Mini-proyek Bagian 1: Menjelajahi sebuah repository

Sebagian besar pekerjaan dimulai dari kode yang ditulis orang lain. Di
proyek ini kamu memakai Claude Code pada program Go kecil yang belum
pernah kamu lihat: kamu memintanya menjelaskan strukturnya, mencocokkan
penjelasannya dengan kode, menemukan bug dari laporan pengguna, menulis
test yang memperlihatkan bug-nya, lalu memperbaikinya. Itu urutan yang
sama dengan yang akan kamu pakai pada Snipbox di Bagian 6, dalam ukuran
yang cukup untuk sekali duduk.

## Programnya

`projects/00-explore-a-repo/starter/` adalah **wordcount**, tool
command-line yang menghitung kata di file atau standard input lalu
mencetaknya, yang paling sering muncul lebih dulu. Isinya empat file Go,
sebuah `readme.md`, dan test yang lolos:

```bash
go test ./...
```

    ok  	example.com/wordcount	0.001s

Salin folder itu keluar dari file buku ini dan jalankan Claude Code di
dalamnya:

```bash
cp -r projects/00-explore-a-repo/starter ~/code/wordcount
cd ~/code/wordcount
claude
```

Prompt di bawah ini juga ada di `projects/00-explore-a-repo/prompts.txt`.
Tetap di permission mode default sepanjang proyek.

## Langkah 1 — Strukturnya

Minta penjelasan, dan katakan bahwa tidak boleh ada yang berubah:

```text
Explain how this project is organised. For each file, say what it does in one
or two sentences, and trace what happens from the moment I run
`go run . notes.txt` until a line is printed. Do not change any files.
```

Perhatikan file mana yang dibaca Claude. Lalu baca jawabannya, dengan
kodenya terbuka di sebelahnya.

## Langkah 2 — Periksa penjelasannya

Penjelasan bisa lancar tapi salah. Ajukan dua pertanyaan yang jawabannya
bisa kamu periksa sendiri di kode:

```text
Which function decides what counts as a word? Point me to the line.
What does -top 0 do, and where is that handled?
```

Buka file-nya dan pastikan kedua jawaban itu. Jawaban pertanyaan kedua
ada di dua tempat: teks bantuan flag di `main.go`, dan pemeriksaan
`n > 0` di `Top` dalam `report.go`. Kalau Claude hanya menyebut satu,
tidak apa-apa, tapi kamu harus tahu keduanya.

## Langkah 3 — Laporan bug

Seorang pengguna melaporkan ini:

> When I run `printf 'the cat saw the dog' | wordcount`, the output has
> "the", "cat" and "saw", but "dog" is missing. With a newline at the end
> of the input, "dog" is there.

Reproduksi sendiri dulu. Di terminal kedua:

```bash
printf 'the cat saw the dog' | go run .
```

         2 the
         1 cat
         1 saw

```bash
printf 'the cat saw the dog\n' | go run .
```

         2 the
         1 cat
         1 dog
         1 saw

Lalu berikan laporan itu ke Claude, dan minta penyebabnya sebelum ada
perbaikan:

```text
When I run:
  printf 'the cat saw the dog' | go run .
the output has "the", "cat" and "saw", but "dog" is missing. With a newline at
the end of the input, "dog" is there. Find the cause. Explain it before you
change anything.
```

Baca penjelasannya. Bisakah kamu menunjuk baris tempat sebuah kata
ditambahkan ke hitungan, dan menjelaskan kenapa kata terakhir tidak
pernah sampai ke sana?

## Langkah 4 — Test yang gagal lebih dulu

Test-nya lolos, jadi kasus ini tidak dicakup. Sebelum memperbaiki bug,
dapatkan test yang gagal karenanya:

```text
Add a test case to TestCount that reproduces this bug. Do not fix the bug yet.
Run go test and show me that the new case fails.
```

Kamu seharusnya melihat kegagalan seperti ini:

    --- FAIL: TestCount (0.00s)
        --- FAIL: TestCount/no_newline_at_end (0.00s)
            wordcount_test.go:31: Count("the cat saw the dog") = map[cat:1 saw:1 the:2], want map[cat:1 dog:1 saw:1 the:2]
    FAIL
    FAIL	example.com/wordcount	0.001s
    FAIL

Test yang gagal sebelum perbaikan dan lolos sesudahnya membuktikan dua
hal: bahwa test-nya memeriksa bug itu, dan bahwa perbaikannya
memperbaiki bug itu. Test yang ditulis setelah perbaikan hanya
membuktikan hal kedua, dan itu pun hanya kalau kamu memercayainya.

## Langkah 5 — Perbaikannya

```text
Now fix the bug with the smallest change that makes the new test pass. Run
go vet ./... and go test ./... and show me the output.
```

Baca diff-nya sebelum kamu menyetujuinya. Perbaikannya beberapa baris di
`count.go`. Kalau perubahan yang diusulkan menyentuh file lain, atau
menulis ulang seluruh fungsi, tolak dan minta perubahan terkecil.

Lalu periksa sendiri:

```bash
printf 'the cat saw the dog' | go run .
go test ./...
```

## File

- `projects/00-explore-a-repo/starter/`: program dengan bug-nya.
- `projects/00-explore-a-repo/prompts.txt`: prompt-prompt proyek ini.
- `projects/00-explore-a-repo/solution/`: program setelah diperbaiki,
  dengan kasus test baru. Bandingkan dengan milikmu setelah selesai.

## Yang belum bisa kamu pakai

Proyek ini belum memakai Git; Git dimulai di Bagian 2. Pakai `/rewind`
kalau sebuah langkah salah, dan simpan folder `starter/` aslinya sebagai
salinan "sebelum".

## Selesai?

Kamu selesai kalau:

- kamu bisa menjelaskan, tanpa Claude, bagaimana input menjadi output di
  wordcount,
- `printf 'the cat saw the dog' | go run .` mencetak empat kata,
- `go test ./...` lolos, dengan sebuah kasus test yang gagal sebelum
  perbaikanmu,
- perbaikanmu hanya beberapa baris di satu file.

Lalu lanjutkan ke [Bab 5](05-why-version-control.html).
