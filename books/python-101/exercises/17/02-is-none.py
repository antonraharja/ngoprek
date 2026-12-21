# Chapter 17 example: None means "nothing here"; test it with `is None`.
#
# Run with: python exercises/17/02-is-none.py

key = None
if key is None:
    print("You need a key.")

key = "silver key"
if key is not None:
    print("You have the " + key + ".")

# `not` treats 0 and "" like None. `is None` does not.
lives = 0
if not lives:
    print("not lives is True: 0 is falsy")
if lives is None:
    print("this never prints: 0 is not None")
