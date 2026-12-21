# Chapter 18 example: continue skips the rest of one turn.
#
# Run with: python exercises/18/06-continue.py

for i in range(1, 11):
    if i % 2 == 0:
        continue
    print(i)
