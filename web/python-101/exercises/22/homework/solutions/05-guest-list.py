# Homework 22, challenge -- solution: Guest list.
#
# Run with: python exercises/22/homework/solutions/05-guest-list.py

requests = ["Keiko", "Budi", "Sari", "Keiko", "Rina", "Budi", "Tono"]
not_invited = ["Rina"]

guests = []
for name in requests:
    if name not in guests and name not in not_invited:
        guests.append(name)

print(guests)

guests.remove("Budi")
print(guests)
print("Guests:", len(guests))
