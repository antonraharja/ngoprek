local hits = 0
for i = 1, 50 do
    if i % 7 == 0 then
        hits = hits + 1
    end
end
print(hits)        -- 7   (7, 14, 21, 28, 35, 42, 49)
