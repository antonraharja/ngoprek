# Homework 25, challenge -- solution: the string_utils module.
#
# Run with: python exercises/25/homework/solutions/04-string-utils/main.py
# Test the module alone with:
#   python exercises/25/homework/solutions/04-string-utils/string_utils.py

def shout(s):
    return s.upper() + "!"

def echo(s, n):
    copies = []
    for _ in range(n):
        copies.append(s)
    return " ".join(copies)

def reverse_words(s):
    words = s.split()
    return " ".join(words[::-1])

if __name__ == "__main__":
    print(shout("test"))
    print(echo("ok", 3))
    print(reverse_words("a b c"))
