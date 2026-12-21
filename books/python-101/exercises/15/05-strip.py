# Chapter 15 example: .strip() removes spaces typed before and after
# the answer.
#
# Run with: python exercises/15/05-strip.py

name = input("Name: ")
print(f"[{name}]")

name = name.strip()
print(f"[{name}]")
