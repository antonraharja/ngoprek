# Chapter 24 example: joining a list with str.join.
nums = [1, 2, 3, 4]
str_nums = [str(n) for n in nums]
print(" + ".join(str_nums))   # 1 + 2 + 3 + 4
print(" ".join(str_nums))     # 1 2 3 4
