# Chapter 22 example: assigning a list does not copy it.

a = [1, 2, 3]
b = a
b[0] = 99
print(a[0])   # 99  -- changing through b changes a as well
