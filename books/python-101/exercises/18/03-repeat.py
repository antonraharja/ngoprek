# Chapter 18 example: while True with break runs the body at least once.

count = 1
while True:
    print(count)
    count = count + 1
    if count > 5:
        break
