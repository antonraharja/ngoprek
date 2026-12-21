# Homework 28, challenge -- solution.
# A Party class that owns a list of heroes and removes the fallen.
# Run with: python exercises/28/homework/solutions/05-party-class.py

# A small Hero class (provided).
class Hero:
    def __init__(self, name, hp):
        self.name = name
        self.hp = hp
        self.max_hp = hp


class Party:
    def __init__(self):
        self.heroes = []

    def add(self, hero):
        self.heroes.append(hero)

    def total_hp(self):
        total = 0
        for h in self.heroes:
            total = total + h.hp
        return total

    def remove_fallen(self):
        standing = []
        for h in self.heroes:
            if h.hp > 0:
                standing.append(h)
        self.heroes = standing

    def names(self):
        result = []
        for h in self.heroes:
            result.append(h.name)
        return result


party = Party()
party.add(Hero("Ada", 100))
party.add(Hero("Ben", 80))
party.add(Hero("Cara", 120))
party.add(Hero("Dev", 60))

party.heroes[0].hp = 0
party.heroes[1].hp = 0

party.remove_fallen()
print(party.names())
print(party.total_hp())
