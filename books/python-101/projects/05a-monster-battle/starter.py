# Monster Battle -- starter.
# Two monsters trade blows until one faints. Fill in the TODOs in order.
# Run with: python projects/05a-monster-battle/starter.py
#
# This file runs as it is, but prints nothing until you add code.

import random

# TODO 1: build a Monster class with __init__(self, name, hp, attack)
#         and these methods:
#   is_alive()           -> True while hp > 0
#   take_damage(amount)  -> lowers hp by amount, never below 0
#   hit(other)           -> picks damage = random.randint(1, self.attack),
#                           calls other.take_damage(damage), and prints
#                           what happened

# TODO 2: create two monsters (a hero and a goblin) with their own
#         hp and attack values.

# TODO 3: a while loop: while both are alive, print the round number,
#         the hero hits, then the goblin hits back if it is still alive.
#         Count the rounds in a variable called round_number.

# TODO 4: after the loop, print which monster won.
