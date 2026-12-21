# Homework 30, problem 1: Locked door.
#
# Design a Door class. The rule to protect: a locked door is never open.
#   Door(code)       -- starts closed and locked; stores the code in _code
#   unlock(code)     -- unlocks and returns True if code is right,
#                       otherwise stays locked and returns False
#   lock()           -- locks the door and returns True, but only if it
#                       is closed; an open door cannot be locked (False)
#   open()           -- opens and returns True if unlocked, else False
#   close()          -- closes the door
#   is_open()        -- returns True or False
#
# Keep the state in attributes that start with an underscore. Show:
# open while locked, a wrong code, the right code, open, lock while
# open, close, lock. Print each result.
#
# Run with: python exercises/30/homework/01-door.py

# Your code goes here:
