# 33. Memperluas Claude Code

Sampai di sini ada hal-hal yang kamu ulangi di setiap session. Kamu
mengetik checklist release yang sama, meminta jenis security review yang
sama, menjalankan `gofmt` setelah Claude lupa melakukannya. Claude Code
punya empat cara untuk menjadikan hal itu bagian dari proyek:

| Ekstensi | Apa itu | Di mana | Siapa yang memulainya |
|---|---|---|---|
| Skill | Instruksi, dimuat ketika dibutuhkan | `.claude/skills/<name>/SKILL.md` | Kamu (`/name`) atau Claude |
| Subagent | Claude terpisah dengan context, tool, dan instruksinya sendiri | `.claude/agents/<name>.md` | Claude, atau kamu dengan memintanya |
| Hook | Perintah yang berjalan pada sebuah event, setiap kali | `.claude/settings.json` | Claude Code sendiri |
| MCP server | Program yang memberi Claude tool baru | `.mcp.json` atau `claude mcp add` | Claude, ketika ia butuh tool itu |

Plugin mengemas salah satu dari semua itu supaya bisa dipasang orang
lain.

Perbedaan yang paling penting: skill, subagent, dan tool MCP dipakai
ketika Claude memutuskan memakainya. Hook berjalan entah Claude
memutuskan atau tidak. [Bab 12](12-claude-md-and-memory.html) mengatakan
bahwa `CLAUDE.md` adalah context, bukan penegakan aturan; hook adalah
penegakan aturan.

Contohnya ada di `projects/06-snipbox-release/finished/dot-claude/`.
Ganti nama `dot-claude` menjadi `.claude` di repository-mu.

::: note
Script hook di bab ini dijalankan dengan contoh input yang ditampilkan.
Skill, subagent, settings, dan konfigurasi MCP mengikuti dokumentasi
resmi, tetapi tidak ada session Claude Code yang dijalankan dengan semua
itu untuk buku ini. Periksa `/help`, `/hooks`, dan `/mcp` di versimu.
:::

## Skill

Skill adalah folder dengan file `SKILL.md`: front matter YAML, lalu
instruksi dalam Markdown. Hanya nama dan deskripsinya yang ada di context
saat session dimulai. Sisanya dimuat ketika skill dipakai, jadi checklist
yang panjang tidak memakan apa pun sampai dibutuhkan. Itu membuat skill
tempat yang lebih baik daripada `CLAUDE.md` untuk prosedur yang kamu
perlukan seminggu sekali.

Skill disimpan di:

- `.claude/skills/<name>/SKILL.md`: proyek ini, dibagikan lewat Git;
- `~/.claude/skills/<name>/SKILL.md`: semua proyekmu;
- di dalam plugin.

Versi Claude Code yang lebih lama punya custom command di
`.claude/commands/`. Itu masih bekerja dan sekarang ditangani sebagai
skill.

### Pemeriksaan release

Urutan release dari [Bab 31](31-versions-and-releases.html) punya sebelas
pemeriksaan sebelum tag. `dot-claude/skills/release-check/SKILL.md`:

```text
---
name: release-check
description: Check that Snipbox is ready to be released as a given version. Use before tagging a release.
argument-hint: "[version, for example 1.1.0]"
disable-model-invocation: true
---

Check whether this repository is ready to release version $ARGUMENTS.
If no version was given, stop and ask for one. Do not change any file,
do not commit, tag or push. Report only.

Check, in this order, and report each as PASS or FAIL with the evidence:

1. `git status --porcelain` prints nothing.
...
10. `go run golang.org/x/vuln/cmd/govulncheck@v1.11.0 ./...` reports no
    vulnerabilities.
11. `CGO_ENABLED=0 go build -trimpath -ldflags "-X main.version=$ARGUMENTS" -o /dev/null .`
    succeeds.

End with one line: READY or NOT READY, and the failed checks.
```

Front matter-nya:

- `name` adalah perintahnya: `/release-check 1.1.0`.
- `description` memberi tahu Claude untuk apa skill ini. Deskripsi selalu
  ada di context, jadi buat singkat dan spesifik.
- `argument-hint` ditampilkan ketika kamu mengetik perintahnya.
- `disable-model-invocation: true`: hanya kamu yang bisa memulainya.
  Pemeriksaan release sebaiknya berjalan ketika kamu memutuskan, bukan
  ketika Claude mengira sebuah release mungkin akan datang.
- `$ARGUMENTS` diganti dengan apa yang kamu ketik setelah perintahnya.

Setting kebalikannya, `user-invocable: false`, membuat skill yang hanya
dipakai Claude, untuk pengetahuan yang sebaiknya ia muat sendiri ketika
relevan, misalnya cara kerja migrasi database proyek.

Isinya adalah sebuah prompt, dan aturan dari
[Bab 10](10-writing-prompts.html) berlaku: batas yang eksplisit ("report
only"), pemeriksaan yang masing-masing punya bukti, dan format hasil yang
tetap. "Pastikan release-nya siap" akan menyerahkan semua itu pada
untung-untungan.

Prompt 2 di `exercises/33/prompts.txt` meminta Claude menulis skill ini.
Baca setiap pemeriksaan yang ia daftar dan bandingkan dengan urutan
release di [Bab 31](31-versions-and-releases.html) sebelum kamu
meng-commit-nya.

## Subagent

Subagent adalah instance Claude terpisah yang menerima tugas dari session
utama. Ia mulai dengan context kosong ditambah instruksinya sendiri,
mengerjakan tugasnya, dan hanya mengembalikan hasilnya. Dua kegunaannya:

- **Menjaga context utama tetap kecil.** Pencarian di lima puluh file
  terjadi di context subagent, dan session utama mendapat jawabannya,
  seperti di [Bab 13](13-the-context-window.html).
- **Peran yang lebih sempit.** Subagent bisa punya tool lebih sedikit dan
  instruksi yang tetap. Reviewer yang tidak bisa mengedit file tidak bisa
  "memperbaiki" apa yang ia temukan selagi me-review.

Claude Code punya subagent bawaan, seperti Explore untuk pencarian
read-only dan Plan untuk perencanaan. Subagent milikmu sendiri disimpan
di `.claude/agents/<name>.md` (proyek ini) atau `~/.claude/agents/<name>.md`
(semua proyek).

### Security reviewer read-only

`dot-claude/agents/security-reviewer.md`:

```text
---
name: security-reviewer
description: Read-only security review of Snipbox code. Use after changes to handlers, authentication, sessions, SQL or templates, or when asked for a security review.
tools: Read, Grep, Glob
model: inherit
---

You review the Snipbox Go web app for security problems. You can read
files; you cannot edit them or run commands. Do not suggest that you
will fix anything.

Check at least:

- SQL: every query uses `?` parameters; no SQL text built from input,
  including `ORDER BY` and `LIMIT`.
...
Report each finding as: file:line, category, severity (high, medium,
low), what an attacker can do, and the fix. ...
```

- `name` dan `description` wajib ada. Deskripsi mengatakan kapan subagent
  dipakai; Claude membacanya untuk memutuskan apakah akan mendelegasikan.
- `tools: Read, Grep, Glob`: subagent bisa membaca dan mencari, tidak
  lebih. Tidak ada `Edit`, tidak ada `Write`, tidak ada `Bash`. Tanpa baris
  `tools` ia akan mendapat tool dari session utama.
- `model: inherit` memakai model session utama. Model yang lebih murah
  untuk tugas sederhana bisa dipasang di sini.

Checklist-nya adalah daftar masalah dari
[proyek Bagian 6](project-05-snipbox-audit.html). Reviewer yang tahu
riwayat proyek akan menemukan kesalahan lamanya lagi ketika kesalahan itu
kembali, dan memang kesalahan seperti itu kembali.

Untuk memakainya, minta dengan menyebut namanya. Prompt 4 di
`exercises/33/prompts.txt`:

```text
Use the security-reviewer subagent to review the changes on this branch
compared with main. Then show me its findings unchanged, and below them
your own assessment of each one.
```

"Unchanged" penting: tanpa itu session utama bisa meringkas temuannya dan
membuang yang tidak ia setujui, dan kamu tidak pernah melihatnya.

## Hook

Hook adalah perintah shell yang dijalankan Claude Code pada sebuah event.
Event-nya antara lain `PreToolUse` (sebelum tool berjalan, dan bisa
memblokirnya), `PostToolUse` (setelah tool berhasil), `UserPromptSubmit`,
`SessionStart`, dan `Stop`; `/hooks` menampilkan apa yang sudah
dikonfigurasi.

Hook dikonfigurasi di file settings, dengan tingkatan yang sama seperti
permission di [Bab 14](14-permissions-and-settings.html). Bagian `hooks`
dari `dot-claude/settings.json`:

```json
  "hooks": {
    "PreToolUse": [
      {
        "matcher": "Read",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/block-env.sh"
          }
        ]
      }
    ],
    "PostToolUse": [
      {
        "matcher": "Edit|Write",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/gofmt.sh"
          }
        ]
      }
    ]
  }
```

`matcher` memilih tool berdasarkan nama; `Edit|Write` cocok dengan
keduanya. Perintahnya menerima deskripsi JSON dari event lewat standard
input: nama tool, input-nya (untuk tool file, `tool_input.file_path`), ID
session, dan lainnya. Arti exit code dari script:

- **0**: sukses. Claude Code melanjutkan.
- **2**: error yang memblokir. Untuk `PreToolUse` pemanggilan tool
  diblokir. Teks di standard error diberikan ke Claude sebagai alasannya.
- **lainnya**: error yang tidak memblokir. Claude Code melanjutkan.

### gofmt setelah setiap edit

`dot-claude/hooks/gofmt.sh`:

```bash
#!/usr/bin/env bash
# PostToolUse hook: run gofmt on a .go file that Claude has just written
# or edited. Reads the hook JSON on stdin. Needs jq.
set -euo pipefail

file="$(jq -r '.tool_input.file_path // empty')"
case "$file" in
*.go) ;;
*) exit 0 ;;
esac
[ -f "$file" ] || exit 0

if ! out="$(gofmt -l -w "$file" 2>&1)"; then
	# Exit code 2: the message on stderr goes back to Claude.
	echo "gofmt failed on $file: $out" >&2
	exit 2
fi
exit 0
```

Hook adalah program, jadi test seperti program, tanpa Claude: tulis JSON
yang diterimanya ke sebuah file lalu pipe ke dalamnya.
`exercises/33/edit-sample.json`:

```json
{"session_id":"abc123","hook_event_name":"PostToolUse","tool_name":"Edit","tool_input":{"file_path":"ugly.go"}}
```

Claude Code mengirim path absolut; path relatif bekerja sama saja untuk
sebuah test. Dengan `ugly.go` yang format-nya berantakan:

```bash
cat ugly.go
.claude/hooks/gofmt.sh < edit-sample.json; echo "exit=$?"
cat ugly.go
```

Output:

    package main
    func  main( ) {
    println( "hi" )
    }
    exit=0
    package main

    func main() {
    	println("hi")
    }

Dengan syntax error di file-nya:

    gofmt failed on ugly.go: ugly.go:3:15: expected '}', found 'EOF'
    exit=2

Claude menerima pesan itu tepat setelah edit-nya dan bisa memperbaiki
file-nya. Pemeriksaan format CI di [Bab 32](32-claude-on-github.html)
tidak lagi gagal karena edit dari Claude.

### Memblokir pembacaan .env

[Bab 14](14-permissions-and-settings.html) menolak pembacaan `.env` dengan
aturan permission. Hook bisa melakukan hal yang sama sekaligus
meninggalkan catatan. Snipbox menulis security event ke log
([Bab 29](29-logging-security-events.html)); percobaan membaca file secret
adalah security event di setup development, dan juga layak dicatat di
log. `dot-claude/hooks/block-env.sh` (bagian setelah `set -euo pipefail`):

```bash
input="$(cat)"
file="$(jq -r '.tool_input.file_path // empty' <<<"$input")"
name="$(basename -- "$file")"

case "$name" in
.env | .env.* | dot-env) ;;
*) exit 0 ;;
esac

log="${CLAUDE_PROJECT_DIR:-.}/.claude/security-events.log"
jq -cn --arg time "$(date -u +%Y-%m-%dT%H:%M:%SZ)" \
	--arg event "env_read_blocked" \
	--arg file "$file" \
	--arg session "$(jq -r '.session_id // empty' <<<"$input")" \
	'{time: $time, event: $event, file: $file, session: $session}' >>"$log"

# Exit code 2 blocks the tool call; stderr tells Claude why.
echo "Reading $name is not allowed in this project. Ask the user for the value you need." >&2
exit 2
```

Diuji dengan `exercises/33/read-env-sample.json` dan
`read-main-sample.json`:

```bash
.claude/hooks/block-env.sh < read-env-sample.json; echo "exit=$?"
.claude/hooks/block-env.sh < read-main-sample.json; echo "exit=$?"
cat .claude/security-events.log
```

Output:

    Reading .env is not allowed in this project. Ask the user for the value you need.
    exit=2
    exit=0
    {"time":"2026-12-16T05:14:29Z","event":"env_read_blocked","file":".env","session":"abc123"}

Tambahkan `.claude/security-events.log` ke `.gitignore`.

Hook ini hanya mencakup tool Read. `cat .env` lewat tool Bash adalah
pemanggilan tool yang lain. Pertahankan aturan deny dari
[Bab 14](14-permissions-and-settings.html), dan pakai sandbox untuk
perintah shell: hook hanya satu lapisan, bukan seluruh pertahanan.

::: warn
Hook berjalan dengan hak user-mu, setiap kali event-nya terjadi, tanpa
bertanya. Hook di repository yang kamu clone menjalankan kode yang ditulis
orang lain di mesinmu. Baca `.claude/settings.json` dan setiap script yang
disebutnya sebelum kamu menjalankan Claude Code di repository yang bukan
tulisanmu.
:::

::: try-this
Salin `gofmt.sh` dan `edit-sample.json` ke folder coba-coba, buat
`ugly.go` yang format-nya berantakan, lalu jalankan test di atas. Kemudian
rusak baris `jq`-nya (salah ketik nama field) dan jalankan lagi. Apa yang
terjadi, dan apakah Claude akan menyadarinya?
:::

## MCP server

Model Context Protocol (MCP) adalah cara standar untuk memberi agent tool
baru. MCP server adalah program, lokal atau remote, yang menawarkan tool:
"cari di issue tracker", "query database ini", "baca file desain ini".
Claude Code terhubung ke server itu dan Claude bisa memanggil tool-nya
seperti tool miliknya sendiri.

Tambahkan dengan `claude mcp add`:

```bash
claude mcp add --transport http tracker https://mcp.tracker.example.com/mcp
claude mcp add --transport stdio localdb -- <command that starts the server>
claude mcp list
```

`--transport http` untuk server remote, `stdio` untuk program lokal yang
dijalankan Claude Code. Scope menentukan siapa yang mendapatkannya:

| Scope | Flag | Disimpan di | Untuk |
|---|---|---|---|
| local (default) | `--scope local` | `~/.claude.json`, untuk proyek ini | Kamu, di proyek ini |
| project | `--scope project` | `.mcp.json` di repository | Semua yang meng-clone-nya |
| user | `--scope user` | `~/.claude.json` | Kamu, di semua proyek |

Sebuah `.mcp.json` proyek:

```json
{
  "mcpServers": {
    "tracker": {
      "type": "http",
      "url": "https://mcp.tracker.example.com/mcp",
      "headers": {
        "Authorization": "Bearer ${TRACKER_TOKEN}"
      }
    }
  }
}
```

`${TRACKER_TOKEN}` diambil dari environment ketika Claude Code start, jadi
token-nya sendiri tidak pernah ada di repository. Ketika session dimulai
di proyek yang punya `.mcp.json`, Claude Code bertanya dulu sebelum
memakai server-server itu. `/mcp` menampilkan server, status-nya, dan
menangani login untuk server yang memakai OAuth.

Snipbox tidak butuh MCP server; datanya adalah file SQLite lokal yang bisa
dibaca perintah `sqlite3`. Tambahkan server ketika Claude butuh sistem
yang tidak bisa ia jangkau dengan perintah yang sudah ia punya, dan
berhati-hatilah dengannya seperti dengan dependency mana pun:

- MCP server berjalan dengan hak-mu (lokal) atau dengan hak token yang
  kamu berikan (remote).
- Hasil tool-nya adalah input bagi Claude, seperti halaman web. Server yang
  mengembalikan teks dari issue atau email mengembalikan teks yang bisa
  ditulis siapa saja, dan teks itu bisa memuat instruksi.
- Deskripsi tool dari setiap server memakan context di setiap session.
  Hapus yang tidak kamu pakai.

## Plugin

Plugin membundel skill, subagent, hook, dan MCP server supaya bisa dipasang
bersama-sama, dari marketplace atau repository Git. `/plugin` membuka
plugin manager; `claude plugin` melakukan hal yang sama dari shell.
Anthropic menjalankan marketplace resmi, dan siapa pun bisa menerbitkan
marketplace sendiri.

Semua yang dikatakan di atas berlaku untuk plugin, sekaligus: hook-nya
berjalan di mesinmu, MCP server-nya mendapat datamu, skill-nya memasukkan
instruksi ke session-mu. Baca plugin sebelum memasangnya, seperti kamu
membaca script sebelum mem-pipe-nya ke `bash`. `claude plugin disable`
mematikan sebuah plugin.

## Setiap ekstensi berjalan dengan permission-mu

Diringkas, aturan untuk keempatnya: ekstensi adalah kode atau instruksi
yang bertindak sebagai dirimu. Skill bisa menyuruh Claude menjalankan
perintah; subagent dengan `Bash` bisa menjalankannya; hook menjalankannya
sendiri; MCP server adalah program yang kamu jalankan. Tidak satu pun
mendapat hak yang tidak kamu punya, dan semuanya mendapat hak yang kamu
punya.

Untuk sebuah proyek:

- Commit `.claude/` dan `.mcp.json` dan review perubahannya seperti
  perubahan kode. Pull request yang mengedit hook adalah pull request yang
  menjalankan kode di mesin setiap developer.
- Jauhkan secret dari semuanya; pakai environment variable.
- Utamakan set tool terkecil: subagent read-only, hook yang mengerjakan
  satu hal, skill yang melapor dan tidak mengubah file.

## Lebih lanjut tentang bab ini

Satu halaman membahasnya lebih dalam, dengan contoh dan PR tambahan:

- [33a Hook secara detail](33a-hooks-in-detail.html)

## PR (pekerjaan rumah)

File PR ada di `exercises/33/homework/`.

::: homework
### Soal 1 — Hook go vet

Selesaikan `exercises/33/homework/01-govet-hook.sh`: setelah edit pada file
`.go`, jalankan `go vet` pada package-nya dan, kalau ia melaporkan
masalah, berikan laporannya ke Claude. Test dengan
`exercises/33/edit-sample.json`, sekali dengan file yang dikeluhkan
`go vet` dan sekali dengan file yang bersih.

### Soal 2 — Perbaiki subagent

`exercises/33/homework/02-test-writer.md` seharusnya menjadi reviewer test
yang read-only. Daftar apa yang salah di dalamnya dan tulis versi yang
sudah diperbaiki.

### Soal 3 — Konfigurasi MCP proyek

`exercises/33/homework/03-mcp.json` akan segera di-commit. Apa yang salah
dengannya? Perbaiki.

### Tantangan — Skill changelog

Tulis skill `/changelog-entry` yang menyusun draf entri changelog untuk
commit sejak tag terakhir, seperti yang dilakukan prompt 1 di
[Bab 31](31-versions-and-releases.html), dan tidak mengubah file apa pun.
Tentukan setting front matter yang dibutuhkannya dan jelaskan
masing-masing.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](33-extending-claude-code-solutions.html).
