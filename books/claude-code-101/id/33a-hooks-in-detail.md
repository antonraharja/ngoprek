# 33a. Hook secara detail

[Bab 33](33-extending-claude-code.html) menulis dua hook: `gofmt` setelah
setiap edit, dan penjaga terhadap pembacaan `.env`. Keduanya menjawab
dengan exit code. Halaman ini melihat seluruh antarmukanya: apa yang
diterima hook, dua cara hook menjawab, apa yang dilakukan exit code 2
untuk setiap event, timeout, dan cara men-test dan men-debug hook sebelum
Claude menjalankannya. Di akhir ada tiga hook lagi untuk Snipbox: satu
yang membekukan test selama perbaikan, satu yang menjalankan test sebelum
Claude boleh selesai, dan satu yang memberi tahu Claude keadaan
repository saat session dimulai.

Detailnya diperiksa dengan Claude Code 2.1.348 dan referensi hook di
`https://code.claude.com/docs/en/hooks`. Script dan contoh input-nya ada
di `exercises/33/practice/`. Semuanya butuh `jq`.

## Apa yang diterima hook

Setiap hook menerima satu objek JSON di standard input. Beberapa field
sama untuk semua event:

| Field | Isi |
|---|---|
| `session_id` | Session-nya |
| `transcript_path` | File berisi percakapan |
| `cwd` | Direktori saat ini |
| `permission_mode` | `default`, `plan`, `acceptEdits`, `auto`, `dontAsk`, atau `bypassPermissions` |
| `hook_event_name` | Event-nya, misalnya `PreToolUse` |
| `agent_id`, `agent_type` | Ada kalau hook berjalan di dalam subagent |

Setiap event menambahkan field-nya sendiri. `PreToolUse` menambahkan
`tool_name`, `tool_input` (argumen panggilan tool; untuk tool file,
`tool_input.file_path`), dan `tool_use_id`. `Stop` menambahkan
`stop_hook_active` dan `last_assistant_message`. Untuk field event lain,
seperti hasil tool di `PostToolUse` atau teks prompt di
`UserPromptSubmit`, baca bagian event itu di referensi hook; halaman ini
tidak memakainya.

Environment variable `CLAUDE_PROJECT_DIR` berisi direktori tempat session
dimulai. Hook memakainya untuk menemukan proyek, karena direktori saat
ini bisa berubah selama session.

Cara tercepat melihat input asli adalah hook yang hanya merekamnya.
`33a-dump-input.sh`:

```bash
#!/usr/bin/env bash
# Debugging hook: append the JSON that Claude Code sends to a log file,
# then do nothing else. Attach it to any event to see its input.
set -euo pipefail

log="${CLAUDE_PROJECT_DIR:-.}/.claude/hook-input.log"
cat >>"$log"
echo >>"$log"
exit 0
```

Pasang ke sebuah event selama beberapa menit, lakukan sesuatu di session,
dan baca `.claude/hook-input.log`. Salin salah satu barisnya ke sebuah
file: itulah input test-mu. Lalu lepas hook-nya; log-nya bisa berisi path
file dan prompt.

## Dua cara menjawab

Hook menjawab dengan **exit code dan standard error**, seperti di Bab 33,
atau dengan **objek JSON di standard output**. Claude Code membaca JSON
hanya kalau exit code-nya 0.

Exit code:

- **0**: sukses. Kalau standard output berisi JSON, JSON itu dibaca.
- **2**: error yang memblokir. Apa yang diblokir tergantung event-nya
  (bagian berikutnya). Standard error adalah pesannya.
- **lainnya**: error yang tidak memblokir. Claude Code melanjutkan.

Field output JSON:

| Field | Arti |
|---|---|
| `continue` | `false` mengakhiri giliran Claude. Default `true` |
| `stopReason` | Teks yang ditampilkan kalau `continue` bernilai `false` |
| `systemMessage` | Peringatan yang ditampilkan kepadamu, sang user |
| `decision`, `reason` | `"block"` dan alasannya, untuk event seperti `PostToolUse`, `Stop`, dan `UserPromptSubmit` |
| `hookSpecificOutput` | Field untuk satu event. Harus berisi `hookEventName` |

Di dalam `hookSpecificOutput`:

- `permissionDecision` dan `permissionDecisionReason` untuk `PreToolUse`.
  `"deny"` menolak panggilan tool dan memberi Claude alasannya. Referensi
  hook mendaftar nilai lainnya.
- `additionalContext` menambahkan teks ke context Claude. `SessionStart`,
  `UserPromptSubmit`, `PreToolUse`, `PostToolUse`, dan `Stop` termasuk
  event yang menerimanya.

`continue: false` saja tidak menolak panggilan `PreToolUse`; untuk
menolaknya, kembalikan juga `permissionDecision: "deny"`.

JSON adalah jawaban yang lebih baik kalau kamu ingin lebih dari satu
efek: menolak panggilan, memberi Claude alasan, dan menampilkan satu
baris untukmu sendiri, sekaligus.

## Exit code 2, event demi event

| Event | Yang dilakukan exit code 2 |
|---|---|
| `PreToolUse` | Memblokir panggilan tool |
| `UserPromptSubmit` | Memblokir prompt |
| `Stop`, `SubagentStop` | Claude tidak berhenti; standard error masuk ke Claude, dan ia melanjutkan |
| `PostToolUse` | Standard error masuk ke Claude. Tool-nya sudah jalan |
| `PreCompact` | Memblokir compaction |
| `SessionStart`, `SessionEnd` | Standard error hanya ditampilkan kepadamu |
| `Notification` | Exit code diabaikan |

Baris `PostToolUse` menjelaskan hook `gofmt` di Bab 33: exit 2 tidak bisa
membatalkan edit, tapi menaruh error-nya di depan Claude, dan itu cukup
untuk membuat file-nya diperbaiki.

## Timeout dan hook paralel

Setiap handler menerima `timeout`, dalam detik. Command hook yang tidak
mengaturnya mendapat 600 detik; hook `UserPromptSubmit` mendapat 30. Hook
yang menjalankan test suite sebaiknya memakai batas yang sesuai dengan
test-mu; hook yang memeriksa nama file sebaiknya memakai batas kecil.

Semua hook yang cocok dengan sebuah event **berjalan paralel**. Dua hook
`PostToolUse` di `Edit|Write` tidak berjalan satu per satu, jadi yang satu
tidak bisa mengandalkan hasil yang lain. Handler yang sama yang
dikonfigurasi di dua file settings hanya berjalan sekali.

`/hooks` mendaftar setiap hook yang dikonfigurasi, diberi label asalnya
(user, project, local, plugin, atau session), dan menampilkan perintah
serta file-nya. Ia hanya menampilkan; kamu mengubah hook di file
settings.

## Membekukan test

Kebiasaan buruk yang dikenal dari coding agent yang terdesak: sebuah test
gagal, lalu test-nya yang diubah, bukan kodenya. Saat kamu memperbaiki
bug, kamu mungkin ingin test-nya tetap seperti semula.
`33a-freeze-tests.sh` menolak edit pada `*_test.go` selama file
`.claude/tests-frozen` ada:

```bash
#!/usr/bin/env bash
# PreToolUse hook for Edit and Write: while .claude/tests-frozen exists,
# refuse edits to *_test.go files, with a JSON answer. Needs jq.
set -euo pipefail

input="$(cat)"
file="$(jq -r '.tool_input.file_path // empty' <<<"$input")"

case "$file" in
*_test.go) ;;
*) exit 0 ;;
esac
[ -e "${CLAUDE_PROJECT_DIR:-.}/.claude/tests-frozen" ] || exit 0

jq -n --arg file "$file" '{
  hookSpecificOutput: {
    hookEventName: "PreToolUse",
    permissionDecision: "deny",
    permissionDecisionReason: ("Tests are frozen while a fix is in progress. Do not edit " + $file + "; change the code under test instead.")
  },
  systemMessage: ("Blocked an edit to " + $file + " (tests are frozen).")
}'
exit 0
```

`touch .claude/tests-frozen` sebelum perbaikan, `rm` setelahnya. Di-test
dengan contoh input, di checkout Snipbox dengan hook-nya di
`.claude/hooks/`:

```bash
export CLAUDE_PROJECT_DIR=$PWD
.claude/hooks/freeze-tests.sh < 33a-edit-test-sample.json; echo "exit=$?"
touch .claude/tests-frozen
.claude/hooks/freeze-tests.sh < 33a-edit-test-sample.json; echo "exit=$?"
.claude/hooks/freeze-tests.sh < 33a-edit-main-sample.json; echo "exit=$?"
```

Output:

    exit=0
    {
      "hookSpecificOutput": {
        "hookEventName": "PreToolUse",
        "permissionDecision": "deny",
        "permissionDecisionReason": "Tests are frozen while a fix is in progress. Do not edit /home/ana/snipbox/store_test.go; change the code under test instead."
      },
      "systemMessage": "Blocked an edit to /home/ana/snipbox/store_test.go (tests are frozen)."
    }
    exit=0
    exit=0

Tidak dibekukan, tidak terjadi apa-apa. Dibekukan, edit pada test ditolak
dengan alasan untuk Claude dan satu baris untukmu. Edit pada `store.go`
lolos.

## Test sebelum Claude selesai

Hook `Stop` berjalan saat Claude akan mengakhiri gilirannya. Menjawab
`decision: "block"` dengan alasan membuatnya tetap bekerja, dengan alasan
itu sebagai instruksi berikutnya. `33a-stop-tests.sh` menjalankan
`go test ./...` kalau ada file Go yang berubah sejak commit terakhir:

```bash
#!/usr/bin/env bash
# Stop hook: when Go files have changed, run the tests before Claude
# may finish its turn. Needs jq and git.
set -euo pipefail

input="$(cat)"

# Claude is already continuing because of this hook: let it stop,
# so a test that cannot be fixed does not keep the turn going.
if [ "$(jq -r '.stop_hook_active // false' <<<"$input")" = "true" ]; then
	exit 0
fi

cd "${CLAUDE_PROJECT_DIR:-.}"

# Nothing to test when no Go file differs from the last commit.
if [ -z "$(git status --porcelain -- '*.go' 'go.mod' 'go.sum')" ]; then
	exit 0
fi

if out="$(go test ./... 2>&1)"; then
	exit 0
fi

jq -n --arg out "$(tail -n 30 <<<"$out")" '{
  decision: "block",
  reason: ("go test ./... fails. Fix the cause before finishing:\n" + $out)
}'
exit 0
```

Tiga bagiannya ada untuk mencegah loop dan pemborosan:

- **`stop_hook_active`** bernilai `true` kalau Claude sudah melanjutkan
  karena sebuah hook Stop. Script-nya lalu membiarkan Claude berhenti.
  Tanpa pemeriksaan ini, test yang tidak bisa diperbaiki Claude membuat
  giliran terus berjalan. Claude Code punya batasnya sendiri, mengabaikan
  hook Stop yang memblokir delapan kali berturut-turut tanpa panggilan
  tool di antaranya, tapi hook sebaiknya tidak bergantung pada itu.
- **Pemeriksaan `git status`** melewatkan test kalau tidak ada file Go
  yang berubah, jadi menjawab pertanyaan tidak memakan satu kali test.
- **`tail -n 30`** menjaga alasannya tetap pendek. Nama test yang gagal
  dan pesannya ada di akhir output.

Di-test di checkout Snipbox, pertama tanpa perubahan, lalu dengan
pemeriksaan judul kosong dihapus dari `handlers.go`:

```bash
.claude/hooks/stop-tests.sh < 33a-stop-sample.json; echo "exit=$?"
sed -i 's/if title == "" || utf8/if utf8/' handlers.go
.claude/hooks/stop-tests.sh < 33a-stop-sample.json; echo "exit=$?"
.claude/hooks/stop-tests.sh < 33a-stop-active-sample.json; echo "exit=$?"
git checkout handlers.go
```

Output:

    exit=0
    {
      "decision": "block",
      "reason": "go test ./... fails. Fix the cause before finishing:\n--- FAIL: TestCreateValidation (0.00s)\n    --- FAIL: TestCreateValidation/empty_title (0.00s)\n        handlers_test.go:98: got 303, want 422\nFAIL\nFAIL\texample.com/snipbox\t0.007s\nFAIL"
    }
    exit=0
    exit=0

Konfigurasinya mengatur timeout yang memberi ruang untuk test suite:
`"timeout": 300`.

## Context di awal

Hook `SessionStart` berjalan saat session dimulai. Matcher-nya memilih
cara session dimulai: `startup`, `resume`, `clear`, atau `compact`.
`33a-session-context.sh` memberi Claude nama branch, commit terakhir, dan
file yang belum di-commit lewat `additionalContext`:

```bash
#!/usr/bin/env bash
# SessionStart hook: give Claude the branch, the last commits and the
# uncommitted files at the start of a session. Needs jq and git.
set -euo pipefail

cd "${CLAUDE_PROJECT_DIR:-.}"
git rev-parse --is-inside-work-tree >/dev/null 2>&1 || exit 0

branch="$(git branch --show-current)"
commits="$(git log --oneline -5)"
changes="$(git status --short)"

context="Branch: ${branch:-(detached HEAD)}
Last commits:
${commits}
Uncommitted files:
${changes:-(none)}"

jq -n --arg context "$context" '{
  hookSpecificOutput: {
    hookEventName: "SessionStart",
    additionalContext: $context
  }
}'
exit 0
```

Di-test dengan satu perubahan yang belum di-commit, hanya mencetak
context-nya:

```bash
.claude/hooks/session-context.sh < 33a-session-start-sample.json | jq -r .hookSpecificOutput.additionalContext
```

Output:

    Branch: main
    Last commits:
    bd53dea Add raw view
    58ec306 Snipbox v1
    Uncommitted files:
     M store.go

Matcher di konfigurasinya adalah `startup|clear|compact`: setelah
`/clear` dan setelah compaction, context-nya baru dan ringkasan repository
layak ditambahkan lagi.

## Konfigurasinya

`exercises/33/practice/33a-settings.json`, untuk digabung ke bagian
`hooks` di `.claude/settings.json`:

```json
{
  "hooks": {
    "SessionStart": [
      {
        "matcher": "startup|clear|compact",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/session-context.sh",
            "timeout": 10
          }
        ]
      }
    ],
    "PreToolUse": [
      {
        "matcher": "Edit|Write",
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/freeze-tests.sh",
            "timeout": 10
          }
        ]
      }
    ],
    "Stop": [
      {
        "hooks": [
          {
            "type": "command",
            "command": "\"$CLAUDE_PROJECT_DIR\"/.claude/hooks/stop-tests.sh",
            "timeout": 300
          }
        ]
      }
    ]
  }
}
```

`Stop` tidak berkaitan dengan tool, jadi entrinya tidak punya matcher.
Path-nya diberi tanda kutip karena folder proyek bisa berisi spasi.

## Men-debug hook

Kalau sebuah hook tampaknya tidak bekerja, periksa dengan urutan ini:

1. **Apakah dimuat?** `/hooks` menampilkannya, atau tidak.
2. **Apakah matcher-nya cocok?** `Edit|Write` mencocokkan nama tool
   persis. Matcher dengan karakter lain adalah regular expression.
3. **Apakah jalan sendiri?** Kirim contoh input ke script-nya, seperti di
   atas, dan lihat exit code-nya. Apakah script-nya executable
   (`chmod +x`)? Apakah `jq` ter-install?
4. **Apakah input-nya seperti yang kamu kira?** Pakai hook dump.
5. **Apakah JSON-nya dibaca?** Hanya dengan exit code 0. Hook yang
   mencetak JSON dan keluar dengan 2 hanya mengirim standard error-nya,
   yang sering kosong.

Hook yang crash dihitung sebagai error yang tidak memblokir. Diberi
sesuatu yang bukan JSON:

```bash
echo 'not json' | .claude/hooks/freeze-tests.sh; echo "exit=$?"
```

Output:

    jq: parse error: Invalid numeric literal at line 1, column 4
    exit=5

Exit code 5 bukan 2, jadi Claude Code melanjutkan dan edit-nya tidak
ditolak. Hook penjaga yang rusak **gagal dalam keadaan terbuka**. Itu satu
alasan lagi untuk menyimpan deny rule dari
[halaman 14a](14a-a-permission-setup.html) di samping hook penjaga mana
pun.

## Hook dan keamanan

- Hook berjalan dengan hak-mu, pada setiap event yang cocok, tanpa
  prompt. `.claude/settings.json` sebuah proyek bisa menambahkan hook;
  baca file itu dan setiap script yang disebutnya sebelum kamu menjalankan
  Claude Code di repository yang bukan tulisanmu.
- Input-nya adalah data dari session, yang bisa berisi teks dari file dan
  halaman web. Beri tanda kutip pada setiap variabel, pakai `--` sebelum
  nama file, dan jangan pernah meneruskan input ke `eval` atau `sh -c`.
- Jaga hook tetap pendek dan beri timeout. Hook yang lambat memperlambat
  setiap event yang cocok.
- Catat apa yang ditolak hook penjaga, seperti yang dilakukan
  `block-env.sh`, dan perlakukan log-nya sebagai log keamanan: log itu
  menunjukkan apa yang dicoba.

::: try-this
Pasang `33a-dump-input.sh` ke `PreToolUse` dengan matcher `Bash`, minta
Claude menjalankan `go vet ./...`, dan baca `.claude/hook-input.log`.
Field mana yang berisi perintahnya? Lepas hook-nya setelah itu.
:::

## PR (pekerjaan rumah)

::: homework
### Soal 1 — Exit code 2

`exercises/33/homework/33a-01-exit-codes.txt` mendaftar enam event. Untuk
masing-masing, apa yang terjadi kalau hook mencetak pesan di standard
error dan keluar dengan code 2? Dan apa yang terjadi pada JSON yang
dicetak dengan exit code 2?

### Soal 2 — Dari exit code ke JSON

`exercises/33/homework/33a-02-block-env.sh` adalah penjaga `.env` dari
Bab 33. Tulis ulang supaya menjawab dengan keputusan permission dalam
JSON, dengan alasan untuk Claude dan satu baris untukmu, dan pertahankan
baris log-nya. Test dengan `read-env-sample.json` dan
`read-main-sample.json` dari `exercises/33/`.

### Soal 3 — Hook Stop yang rusak

`exercises/33/homework/33a-03-broken-stop.sh` seharusnya membuat Claude
terus bekerja sampai test-nya lulus. Ada empat masalah di dalamnya.
Temukan, perbaiki, dan test hasilnya dengan test yang gagal.

### Tantangan — Jangan di main

Tulis hook `SessionStart` yang, kalau session dimulai di branch `main`,
menampilkan peringatan kepadamu dan meminta Claude mengusulkan branch
sebelum mengedit apa pun. Di branch lain hook itu tidak melakukan apa-apa.
:::

Stuck atau sudah selesai? Buka
[halaman solusi PR](33a-hooks-in-detail-solutions.html).
