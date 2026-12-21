# Inventory -- main (finished).
#
# Imports Item and Inventory from inventory.py in the same folder.
# Run with: python projects/05-inventory/finished/main.py

from inventory import Item, Inventory

sword = Item("sword", 3.5, 50)
shield = Item("shield", 5.0, 30)
potion = Item("potion", 0.2, 5)

bag = Inventory()
bag.add(sword)
bag.add(shield)
bag.add(potion)

bag.show()

print()
removed = bag.remove("sword")
if removed is not None:
    print("(removed " + removed.name + ")")
print()

bag.show()
