-- Chapter 19 example: insert and remove.

local fruits = {"apple", "banana"}

table.insert(fruits, "cherry")
fruits[#fruits + 1] = "date"

table.insert(fruits, 1, "apricot")

print(table.concat(fruits, ", "))   -- apricot, apple, banana, cherry, date

table.remove(fruits, 1)
table.remove(fruits)

print(table.concat(fruits, ", "))
