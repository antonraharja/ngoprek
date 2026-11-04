# Homework 25, challenge -- solution module.

def shout(s):
    return s.upper() + "!"

def echo(s, n):
    parts = [s] * n
    return " ".join(parts)

def reverse_words(s):
    words = s.split()
    words.reverse()
    return " ".join(words)
