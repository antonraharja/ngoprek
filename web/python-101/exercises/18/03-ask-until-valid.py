# Chapter 18 example: ask again until the input is valid.
# Type something that is not 1, 2 or 3 to see the program ask again.
#
# Run with: python exercises/18/03-ask-until-valid.py

while True:
    text = input("Pick a level (1-3): ").strip()
    if text.isdecimal():
        level = int(text)
        if level >= 1 and level <= 3:
            break
    print("Please type 1, 2 or 3.")

print("Starting level", level)
