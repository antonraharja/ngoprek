# Chapter 18 example: a loop that never ends.
# count only goes up, so count > 0 stays True forever.
# Press Ctrl + C in the terminal to stop it.
#
# Run with: python exercises/18/07-forever.py

count = 1
while count > 0:
    print(count)
    count = count + 1
