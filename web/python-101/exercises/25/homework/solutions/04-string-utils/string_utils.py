# Homework 25, challenge -- solution module.

def shout(s):
    return s.upper() + "!"

def echo(s, n):
    return " ".join([s] * n)

def reverse_words(s):
    words = s.split()
    words.reverse()
    return " ".join(words)
