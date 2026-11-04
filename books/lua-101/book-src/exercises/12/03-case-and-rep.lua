-- Chapter 12 example: upper, lower, rep.

local name = "Keiko"
print(string.upper(name))
print(string.lower(name))
print(name)   -- still the original

print(string.rep("-", 20))
print(string.rep("=", 4) .. " TITLE " .. string.rep("=", 4))
