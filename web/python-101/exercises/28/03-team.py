# Chapter 28 example: composition. A Team object owns a list of Critters.
# Run with: python exercises/28/03-team.py

class Critter:
    def __init__(self, name, energy):
        self.name = name
        self.energy = energy

    def play(self):
        self.energy = self.energy - 1
        print(f"{self.name} plays. Energy: {self.energy}")

    def is_tired(self):
        return self.energy <= 0


class Team:
    def __init__(self, name):
        self.name = name
        self.critters = []

    def add(self, critter):
        self.critters.append(critter)

    def play_all(self):
        for c in self.critters:
            c.play()

    def remove_tired(self):
        awake = []
        for c in self.critters:
            if not c.is_tired():
                awake.append(c)
        self.critters = awake

    def size(self):
        return len(self.critters)


team = Team("Sparks")
team.add(Critter("Spark", 3))
team.add(Critter("Bolt", 2))
team.add(Critter("Nova", 1))

team.play_all()
team.remove_tired()
print(f"{team.name} has {team.size()} critters left.")

# Try this: add a method rest_all(self) that adds 2 to every critter's
# energy. Call it before remove_tired() and check how many are left.
