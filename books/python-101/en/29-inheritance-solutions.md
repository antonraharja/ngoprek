# 29. Inheritance — Homework solutions

Solution `.py` files: `exercises/29/homework/solutions/`.

## Problem 1 — Vehicle, Car and Truck

**Problem.** A `Car` that inherits everything from `Vehicle`, and a
`Truck` with an attribute of its own.

**How to think about it.** `Car` adds nothing, so its body stays `pass`
and it uses `Vehicle`'s `__init__` and `describe`. `Truck` needs one more
piece of data, `load`, so it needs its own `__init__` with an extra
parameter. Its own `__init__` replaces the parent's, so the first line
calls `super().__init__(name)` to let `Vehicle` set `self.name`; the
second line stores `load`.

**Worked solution.**

```python
class Vehicle:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is a vehicle.")


class Car(Vehicle):
    pass


class Truck(Vehicle):
    def __init__(self, name, load):
        super().__init__(name)
        self.load = load

    def describe_load(self):
        print(f"{self.name} carries {self.load} tonnes.")


Car("Beetle").describe()

hauler = Truck("Hauler", 12)
hauler.describe()
hauler.describe_load()
```

Output:

```text
Beetle is a vehicle.
Hauler is a vehicle.
Hauler carries 12 tonnes.
```

`Car("Beetle").describe()` creates a car and calls a method on it in one
line, without storing it in a variable.

**Common mistakes.**

- Leaving out `super().__init__(name)` in `Truck`. `describe()` then fails
  with `AttributeError: 'Truck' object has no attribute 'name'`.
- Writing `Vehicle.__init__(name)`. That calls the method without an
  object, so Python raises `TypeError: Vehicle.__init__() missing 1
  required positional argument: 'name'`. Use `super().__init__(name)`.
- Giving `Car` an `__init__` that only calls `super().__init__(name)`.
  It works, but it does nothing the inherited one does not already do.

## Problem 2 — Override

**Problem.** `Car.describe()` says "car" instead of "vehicle".

**How to think about it.** To override, the child defines a method with
exactly the same name. Python finds the child's version first for a car,
and still finds the parent's for a plain vehicle. `Car` needs no
`__init__`, because the inherited one sets `name`.

**Worked solution.** Replace `Car` in the starter with:

```python
class Car(Vehicle):
    def describe(self):
        print(f"{self.name} is a car.")


Vehicle("Cart").describe()
Car("Beetle").describe()
```

Output:

```text
Cart is a vehicle.
Beetle is a car.
```

**Common mistakes.**

- Misspelling the name, for example `def descibe(self):`. That adds a new
  method instead of overriding, and `Car("Beetle").describe()` still
  prints `Beetle is a vehicle.`.
- Changing `Vehicle.describe` instead of adding one to `Car`. Then every
  vehicle says "car".

## Problem 3 — Extend the parent

**Problem.** `Car.describe()` runs the parent's version, then adds a line.

**How to think about it.** Extending is overriding plus one call: the
child's `describe` first asks the parent to do its part with
`super().describe()`, then prints its own line. The order of the two
lines in the method is the order of the output.

**Worked solution.** Replace `Car` in the starter with:

```python
class Car(Vehicle):
    def describe(self):
        super().describe()
        print("  It has four wheels.")


Car("Beetle").describe()
```

Output:

```text
Beetle is a vehicle.
  It has four wheels.
```

**Common mistakes.**

- Writing `self.describe()` instead of `super().describe()`. That calls
  `Car`'s own `describe` again, which calls itself again, and so on.
  Python stops it after about a thousand calls with
  `RecursionError: maximum recursion depth exceeded`.
- Forgetting the brackets: `super.describe()`. `super` must be called:
  `super().describe()`.

## Challenge — Two children

**Problem.** `Bird` and `Fish` both inherit from `Animal` and override
`move`.

**How to think about it.** Put the shared part, the name, in `Animal`.
Each child only overrides `move`; neither needs its own `__init__`. In
the loop, `c.move()` is the same line for every object, but Python looks
up `move` on each object's own class, so a bird flies and a fish swims.

**Worked solution.**

```python
class Animal:
    def __init__(self, name):
        self.name = name

    def move(self):
        print(f"{self.name} moves.")


class Bird(Animal):
    def move(self):
        print(f"{self.name} flies.")


class Fish(Animal):
    def move(self):
        print(f"{self.name} swims.")


creatures = [Bird("Robin"), Fish("Nemo")]
for c in creatures:
    c.move()
```

Output:

```text
Robin flies.
Nemo swims.
```

The loop does not check what kind of animal it has. Each object brings
its own `move`. Add a third child later, and the loop works without any
change.

**Common mistakes.**

- Testing the type in the loop, as in
  `if isinstance(c, Bird): print("flies")`. It works, but every new kind
  of animal means another `if`. Overriding `move` keeps that knowledge in
  the class.

## Done?

You can share code in a parent class and adapt it in children:
inheriting, overriding, extending, and adding attributes with
`super().__init__()`. The last chapter of Part 6, **Designing a small
class**, asks how to make a class safe and pleasant to use.
