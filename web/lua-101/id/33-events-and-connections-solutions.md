# 33. Event dan Koneksi — Solusi PR

Cuplikan kode Roblox — tempel ke dalam `Script` di Studio untuk mencobanya. Cuplikan
yang memakai `part` butuh sebuah Part bernama `Coin` di Workspace dan, kalau cuplikannya
belum memuatnya, baris `local part = workspace.Coin` di atasnya. File
`.lua` ada di `exercises/33/homework/solutions/`.

## Soal 1 — Touched printer

**Solusi.**

```lua
part.Touched:Connect(function(otherPart)
    print(otherPart.Name .. " touched it")
end)
```

`:Connect` mendaftarkan fungsinya; fungsi itu dijalankan setiap kali ada sesuatu yang
menyentuh Part, dan Part yang menyentuh diteruskan sebagai `otherPart`.

## Soal 2 — Sapa saat bergabung

**Solusi.**

```lua
local Players = game:GetService("Players")

Players.PlayerAdded:Connect(function(player)
    print("Welcome, " .. player.Name .. "!")
end)
```

`PlayerAdded` dipicu sekali untuk setiap pemain yang bergabung, dan kamu mendapatkan objek `player`-nya.

## Soal 3 — Tambah debounce

**Solusi.**

```lua
local part = workspace.Coin
local collected = false

part.Touched:Connect(function(otherPart)
    if collected then return end
    collected = true
    print("bang!")
end)
```

`return` di awal melewatkan setiap sentuhan setelah yang pertama, sehingga `bang!` hanya
dicetak sekali.

**Kesalahan umum.**

- Mendeklarasikan `collected` *di dalam* fungsi yang di-connect. Nilainya akan
  direset ke `false` setiap kali ada sentuhan dan tidak akan memblokir apa pun. Flag
  harus berada di luar, supaya nilainya bertahan di antara sentuhan.

## Tantangan — Sentuhan khusus pemain

**Solusi.**

```lua
local Players = game:GetService("Players")

part.Touched:Connect(function(otherPart)
    local character = otherPart.Parent
    if character == nil then return end

    local player = Players:GetPlayerFromCharacter(character)
    if player then
        print(player.Name .. " scored")
    end
end)
```

`GetPlayerFromCharacter` mengembalikan `nil` untuk apa pun yang bukan bagian dari
karakter pemain, sehingga penjaga `if player` mengabaikan benda-benda lain dan
hanya bereaksi terhadap pemain. Fungsi ini juga mengembalikan `nil` ketika topi atau
aksesori lain yang menyentuh, karena `Parent` dari Part itu adalah aksesorinya, bukan
karakternya.

## Selesai?

Kodemu sekarang bisa bereaksi terhadap dunia — sentuhan, pemain yang bergabung, dan masih banyak lagi — dengan
debounce untuk menjaganya tetap terkendali. Selanjutnya, **Services dan Data Model** memetakan
container-container besar yang bisa diakses oleh skripmu: `Workspace`, `Players`, dan
seterusnya.
