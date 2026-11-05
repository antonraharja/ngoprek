local first
for i = 1, 100 do
    if i * i > 200 then
        first = i
        break
    end
end
print(first)       -- 15   (14×14 = 196, 15×15 = 225)
