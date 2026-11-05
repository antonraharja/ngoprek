local total = 0
local evens = 0
local has_nine = false

for i = 1, 20 do
    total = total + i
    if i % 2 == 0 then evens = evens + 1 end
    if i % 9 == 0 then has_nine = true end
end

print("total", total)        -- 210
print("evens", evens)        -- 10
print("divisible by 9", has_nine)  -- true   (9 and 18)
