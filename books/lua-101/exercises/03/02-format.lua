-- Chapter 03 example: string.format with %s and %d.

local name = "Keiko"
local level = 7
local hp = 95

print(string.format("%s (Lv %d) HP %d", name, level, hp))

-- Try changing the format string so the output reads:
--   Keiko has 95 HP at level 7
