class Animal:
    def __init__(self, name):
        self.name = name

    def move(self):
        print(f"{self.name} moves.")


class Bird(Animal):
    def __init__(self, name):
        super().__init__(name)

    def move(self):
        print(f"{self.name} flies.")


class Fish(Animal):
    def __init__(self, name):
        super().__init__(name)

    def move(self):
        print(f"{self.name} swims.")


creatures = [Bird("Robin"), Fish("Nemo")]
for c in creatures:
    c.move()
