# Homework 23, problem 2 -- solution: Inventory weights.
#
# Run with: python exercises/23/homework/solutions/02-inventory-weights.py

inventory = {
    "sword": 3.5,
    "shield": 5.0,
    "potion": 0.2,
    "map": 0.1,
    "coins": 0.05,
}

total = 0
for weight in inventory.values():
    total = total + weight

print(f"Total weight: {total:.2f}")

for item, weight in inventory.items():
    if weight > 1:
        print(item)
