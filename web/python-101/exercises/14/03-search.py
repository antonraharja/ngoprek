# Chapter 14 example: in, find, replace, and other string methods.
#
# Run with: python exercises/14/03-search.py

message = "A rusty Sword lies here"

print("Sword" in message)
print("sword" in message)
print("sword" in message.lower())

print(message.find("rusty"))
print(message.find("shield"))

print(message.replace("rusty", "shiny"))

padded = "  Keiko  "
print(f"[{padded}]")
print(f"[{padded.strip()}]")

command = "go north"
print(command.startswith("go"))
print(command.split())

filename = "hero.png"
print(filename.endswith(".png"))
