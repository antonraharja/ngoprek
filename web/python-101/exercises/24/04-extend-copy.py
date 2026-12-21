# Chapter 24 example: extend, append and copy.
#
# Run with: python exercises/24/04-extend-copy.py

bag = ["torch", "rope"]
chest = ["coin", "map"]

bag.extend(chest)
print(bag)

other_bag = ["torch", "rope"]
other_bag.append(chest)
print(other_bag)

backup = bag.copy()
bag.remove("map")
print(bag)
print(backup)
