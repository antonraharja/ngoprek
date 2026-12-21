# Chapter 21 example: print shows a value, return hands it back.
#
# Run with: python exercises/21/04-print-vs-return.py

def add_print(a, b):
    print(a + b)

def add_return(a, b):
    return a + b

x = add_print(2, 3)
y = add_return(2, 3)

print("x is", x)
print("y is", y)
