# Chapter 16 example: an if inside an if (a nested block).
#
# Run with: python exercises/16/04-nested-if.py

age = 11
has_ticket = True

if has_ticket:
    print("Ticket checked.")
    if age >= 13:
        print("Enjoy the film.")
    else:
        print("This film is for 13 and up.")
else:
    print("Please buy a ticket first.")

print("Next in line, please.")
