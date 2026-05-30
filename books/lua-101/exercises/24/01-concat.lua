-- Chapter 24 example: joining a list with table.concat.
local nums = {1, 2, 3, 4}
print(table.concat(nums, " + "))   -- 1 + 2 + 3 + 4
print(table.concat(nums, " "))     -- 1 2 3 4
