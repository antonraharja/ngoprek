# 33. Memperluas Claude Code — Solusi PR

File solusinya ada di `exercises/33/homework/solutions/`.

## Soal 1 — Hook go vet

**Cara berpikirnya.** Tiga keputusan:

1. File mana: hanya file `.go`, dan hanya kalau file-nya masih ada.
2. Apa yang di-vet: `go vet` bekerja pada package, bukan file tunggal.
   Jalankan di directory file yang diedit, pada `.`.
3. Bagaimana Claude tahu ada masalah: exit code 2 dengan laporan di
   standard error. Untuk `PostToolUse` edit-nya sudah terjadi, jadi exit 2
   tidak membatalkannya; exit 2 menaruh laporan itu di depan Claude.

**Contoh solusi.** `exercises/33/homework/solutions/01-govet-hook.sh`:

```bash
file="$(jq -r '.tool_input.file_path // empty')"
case "$file" in
*.go) ;;
*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

dir="$(dirname -- "$file")"
if ! out="$(cd "$dir" && go vet . 2>&1)"; then
	# Exit code 2: the report on stderr goes back to Claude.
	echo "go vet found problems after editing $file:" >&2
	echo "$out" >&2
	exit 2
fi
exit 0
```

Diuji di module coba-coba dengan `ugly.go` yang memberikan string ke
`%d`:

```go
func main() {
	fmt.Printf("%d\n", "five")
}
```

```bash
./01-govet-hook.sh < edit-sample.json; echo "exit=$?"
```

Output:

    go vet found problems after editing ugly.go:
    ugly.go:6:14: fmt.Printf format %d has arg "five" of wrong type string
    exit=2

Setelah `%d` diganti `%s`, perintah yang sama hanya mencetak:

    exit=0

Starter yang belum selesai juga mencetak `exit=0` untuk file yang rusak.
Hook yang diam-diam tidak melakukan apa-apa terlihat sama dengan hook yang
lolos. Selalu test kasus yang gagal.

**Kesalahan umum.**

- `go vet "$file"`. Mem-vet satu file dari package yang punya beberapa
  file akan melaporkan nama dari file lain sebagai undefined.
- Exit 1 ketika ada masalah vet. Itu error yang tidak memblokir;
  laporannya tidak sampai ke Claude sebagai alasan untuk bertindak.
- Menjalankan `go vet ./...` dari root proyek di setiap edit. Benar, tetapi
  lambat di proyek besar; hook ini berjalan setelah setiap edit.

## Soal 2 — Perbaiki subagent

**Contoh solusi.** Masalah di `02-test-writer.md`:

| Baris | Masalah |
|---|---|
| `name: test-writer` | Namanya bilang "writer", teksnya bilang "read-only reviewer" |
| `description: Helps with tests.` | Claude memakai deskripsi untuk memutuskan kapan mendelegasikan. "Helps with tests" cocok dengan hampir semua hal dan tidak mengatakan apa pun soal apa yang dikembalikan |
| `tools: ..., Edit, Write, Bash` | Agent "read-only" dengan tool edit dan shell bukanlah read-only. Instruksi adalah permintaan; daftar tool adalah batasnya |
| "make them better" | Tidak ada definisi selesai, tidak ada format hasil |
| "Fix any test that fails so that it passes" | Instruksi terburuk yang bisa diterima agent test: test yang gagal biasanya berarti kodenya yang salah. `CLAUDE.md` Snipbox melarangnya |
| "Run whatever you need" | Bertentangan dengan read-only dan mengundang perintah apa pun |

Versi yang sudah diperbaiki,
`exercises/33/homework/solutions/02-test-writer.md`, diganti namanya
menjadi `test-reviewer`, punya `tools: Read, Grep, Glob`, deskripsi yang
menyebut kapan dipakai dan apa yang dikembalikannya, tiga jenis masalah
yang dilaporkan, format hasil (satu baris tabel per kasus test yang
hilang: input, hasil yang diharapkan), dan "Never suggest changing a test
so that it passes".

## Soal 3 — Konfigurasi MCP proyek

**Contoh solusi.** File-nya memuat sebuah token:

```json
        "Authorization": "Bearer sk-fake-1234567890abcdef"
```

`.mcp.json` di-commit, jadi token itu akan ada di repository dan di
riwayatnya untuk siapa pun yang bisa meng-clone-nya. Perbaikannya adalah
ekspansi environment variable di `.mcp.json`:

```json
        "Authorization": "Bearer ${TRACKER_TOKEN}"
```

Setiap developer men-set `TRACKER_TOKEN` di environment-nya sendiri.
Kalau file dengan token asli sudah terlanjur di-commit, menghapus barisnya
tidak cukup: token-nya ada di riwayat. Cabut token itu dan buat yang baru,
seperti di [Bab 27](27-secrets-and-dependencies.html).

Pertanyaan kedua sebelum meng-commit: apakah setiap developer proyek ini
memang perlu mendapat server ini? Kalau ini tool pribadimu, tambahkan
dengan `--scope local` atau `--scope user` dan jauhkan dari `.mcp.json`.

## Tantangan — Skill changelog

Salah satu `.claude/skills/changelog-entry/SKILL.md` yang mungkin:

```text
---
name: changelog-entry
description: Draft the changelog entry for the commits since the last release tag. Reports a draft; changes no file.
disable-model-invocation: true
---

Draft the changelog entry for the next release of this repository.
Do not edit, commit or tag anything.

1. Find the last release tag with `git describe --tags --abbrev=0`.
2. List the commits since then with `git log --oneline <tag>..HEAD`.
   Read `git show --stat` for each, and the full diff where the subject
   does not say what changed for someone who runs the app.
3. Propose the next version under Semantic Versioning, naming the commit
   that decides it.
4. Write the entry in Keep a Changelog format (Added, Changed,
   Deprecated, Removed, Fixed, Security; leave out empty sections), for
   someone who runs the app.
5. List the commits you left out, each with the reason.
6. List anything you could not decide from the commits, such as whether
   a dependency update fixes a vulnerability. Do not guess.
```

Setting-nya:

- `name`: perintahnya, `/changelog-entry`.
- `description`: singkat, dan menyebut bahwa skill ini tidak mengubah
  file, jadi dari daftar skill sudah jelas apa akibat memakainya.
- `disable-model-invocation: true`: kamu yang memulainya. Draf changelog
  adalah bagian dari release, yang merupakan keputusanmu.
- Tanpa `argument-hint`: skill ini tidak menerima argumen; versinya
  diusulkan, bukan diberikan.

Langkah 6 adalah yang paling sering dilewatkan draf. Tanpa itu, celahnya
diisi tebakan yang masuk akal, dan tebakan di changelog terbaca seperti
fakta.
