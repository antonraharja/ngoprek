# Chapter 18 example: break out of a while-true loop.

n = 1
while True:
    if n * n > 100:
        break
    n = n + 1
print("First number whose square is over 100 is " + str(n))
