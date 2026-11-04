local scores = {30, 12, 45, 7, 24, 50}
table.sort(scores, function(a, b)
    return a > b
end)
local top = {scores[1], scores[2], scores[3]}
print(table.concat(top, " "))
