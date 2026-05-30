-- Chapter 12 example: built-in methods work with the colon too.

local name = "anton"

print(string.upper(name))   -- ANTON  (dot form)
print(name:upper())         -- ANTON  (colon form, same thing)

print(("hello"):rep(3))     -- hellohellohello
