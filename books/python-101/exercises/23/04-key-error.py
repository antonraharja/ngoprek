# Chapter 23 example: this program crashes on purpose.
#
# The dictionary has no key "email", so Python raises KeyError.
#
# Run with: python exercises/23/04-key-error.py

player = {"name": "Keiko", "level": 7}
print(player["email"])
