# 33a. Hook secara detail — Solusi PR

File solusinya ada di `exercises/33/homework/solutions/`.

## Soal 1 — Exit code 2

**Cara berpikir.** Untuk setiap event, tanyakan apakah masih ada yang
bisa diblokir. Sebelum tool berjalan, panggilannya bisa ditolak. Setelah
berjalan, hanya Claude yang bisa diberi tahu. Di awal session tidak ada
yang bisa ditolak, jadi hanya kamu yang diberi tahu.

**Solusi yang dikerjakan.**

| Event | Exit code 2 |
|---|---|
| `PreToolUse`, matcher `Bash` | Perintah shell tidak jalan. Standard error masuk ke Claude sebagai alasan |
| `PostToolUse`, matcher `Edit\|Write` | Edit-nya sudah terjadi. Standard error masuk ke Claude |
| `UserPromptSubmit` | Prompt-nya diblokir |
| `Stop` | Claude tidak berhenti. Standard error masuk ke Claude, yang melanjutkan |
| `SessionStart` | Standard error hanya ditampilkan kepadamu |
| `Notification` | Diabaikan |

JSON yang dicetak dengan exit code 2 sama sekali tidak dibaca. Claude Code
membaca JSON hanya kalau exit code-nya 0. Dengan exit code 2, hanya
standard error yang dihitung.

**Kesalahan umum.** Memperlakukan `PostToolUse` sebagai penjaga. Untuk
mencegah sebuah edit, hook-nya harus berjalan sebelumnya, di
`PreToolUse`.

## Soal 2 — Dari exit code ke JSON

**Cara berpikir.** Keputusannya pindah dari exit code ke
`hookSpecificOutput`, exit code-nya menjadi 0 supaya JSON-nya dibaca, dan
`systemMessage` menambahkan baris untukmu yang tidak bisa diberikan exit
code 2.

**Solusi yang dikerjakan.** Bagian akhir
`exercises/33/homework/solutions/33a-02-block-env-json.sh`; bagian awal,
yang membaca nama file dan menulis baris log, tidak berubah:

```bash
# JSON is read only when the exit code is 0.
jq -n --arg name "$name" '{
  hookSpecificOutput: {
    hookEventName: "PreToolUse",
    permissionDecision: "deny",
    permissionDecisionReason: ("Reading " + $name + " is not allowed in this project. Ask the user for the value you need.")
  },
  systemMessage: ("Blocked a read of " + $name + ".")
}'
exit 0
```

Disalin ke `.claude/hooks/block-env.sh` di checkout Snipbox, dengan dua
file contoh dari `exercises/33/` di sebelahnya:

```bash
.claude/hooks/block-env.sh < read-env-sample.json; echo "exit=$?"
.claude/hooks/block-env.sh < read-main-sample.json; echo "exit=$?"
cat .claude/security-events.log
```

Output:

    {
      "hookSpecificOutput": {
        "hookEventName": "PreToolUse",
        "permissionDecision": "deny",
        "permissionDecisionReason": "Reading .env is not allowed in this project. Ask the user for the value you need."
      },
      "systemMessage": "Blocked a read of .env."
    }
    exit=0
    exit=0
    {"time":"2026-12-16T05:52:54Z","event":"env_read_blocked","file":".env","session":"abc123"}

**Kesalahan umum.**

- Mempertahankan `exit 2` setelah JSON. JSON-nya lalu diabaikan, dan
  standard error-nya kosong, jadi Claude tidak mendapat alasan.
- Menyusun JSON dengan `echo` dan menempel string. Nama file yang berisi
  tanda kutip merusak JSON-nya; `jq -n --arg` meng-escape-nya.

## Soal 3 — Hook Stop yang rusak

**Cara berpikir.** Jalankan di kepalamu dua kali: sekali saat test-nya
gagal dan Claude mencoba lagi, sekali saat Claude hanya menjawab
pertanyaan.

**Solusi yang dikerjakan.** Empat masalahnya:

1. **Tidak ada pemeriksaan `stop_hook_active`.** Kalau Claude tidak bisa
   memperbaiki test-nya, hook memblokir setiap stop sampai batas Claude
   Code sendiri, delapan blokir berturut-turut, menghentikannya.
2. **JSON dengan exit code 2.** JSON-nya tidak dibaca; standard error
   kosong. Di-test dengan test yang gagal, hook yang rusak mencetak 244
   byte JSON, 0 byte di standard error, dan keluar dengan 2. Claude akan
   terus dijalankan tanpa diberi tahu alasannya.
3. **Tidak ada `cd` ke proyek.** Test-nya jalan di direktori mana pun hook
   dimulai. Pakai `CLAUDE_PROJECT_DIR`.
4. **Test di setiap stop.** Pertanyaan tentang kode memakan satu kali
   test penuh. Periksa dulu file Go yang berubah dengan
   `git status --porcelain`.

Satu lagi yang lebih kecil: seluruh output test masuk ke alasan. Ambil
bagian akhirnya dengan `tail`.

Hook yang sudah diperbaiki adalah
`exercises/33/homework/solutions/33a-03-stop-tests.sh`, sama dengan
`33a-stop-tests.sh` di halaman ini. Hook itu juga membaca standard input
sekali ke sebuah variabel, karena input-nya hanya bisa dibaca sekali.

## Tantangan — Jangan di main

**Cara berpikir.** Dua penerima: kamu mendapat `systemMessage`, Claude
mendapat `additionalContext`. Di branch lain hook-nya tidak mencetak apa
pun dan keluar dengan 0.

**Solusi yang dikerjakan.** `exercises/33/homework/solutions/33a-challenge-main-warning.sh`:

```bash
cd "${CLAUDE_PROJECT_DIR:-.}"
branch="$(git branch --show-current 2>/dev/null || true)"
[ "$branch" = "main" ] || exit 0

jq -n '{
  systemMessage: "This session started on main. Create a branch before changing files.",
  hookSpecificOutput: {
    hookEventName: "SessionStart",
    additionalContext: "The current branch is main. Do not commit to main. Before editing, propose a branch name and wait for the user."
  }
}'
exit 0
```

Di `main` hook-nya mencetak JSON; setelah `git switch -c search` ia tidak
mencetak apa-apa, exit code 0 untuk keduanya. Daftarkan di bawah
`SessionStart` dengan matcher `startup|resume`.

Instruksi untuk Claude adalah context, bukan penegakan aturan. Untuk
membuat commit di `main` tidak mungkin, lindungi branch-nya di GitHub
([Bab 32](32-claude-on-github.html)).
