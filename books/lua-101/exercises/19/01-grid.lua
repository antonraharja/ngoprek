-- Chapter 19 example: a 3x3 grid. Change both ranges to make it 5x5.
for row = 1, 3 do
    local line = ""
    for col = 1, 3 do
        line = line .. (row * col) .. "\t"
    end
    print(line)
end
