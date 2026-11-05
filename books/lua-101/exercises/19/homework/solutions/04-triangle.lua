-- growing
for row = 1, 6 do
    local line = ""
    for star = 1, row do
        line = line .. "*"
    end
    print(line)
end

-- shrinking
for row = 6, 1, -1 do
    local line = ""
    for star = 1, row do
        line = line .. "*"
    end
    print(line)
end
