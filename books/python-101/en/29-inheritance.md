# 29. Inheritance

A dog and a fish are both animals: each has a name and can be described.
They differ in a few things: a dog fetches, a fish does not. **Inheritance**
lets one class build on another, so the shared part is written once and
each new class adds only what is different.

## Parent and child

The class you build on is the **parent class**. The new class that builds
on it is the **child class**. You will also read *base class* for parent
and *subclass* for child; they mean the same.

Start with the parent. Everything the family has in common goes here:

```python
class Animal:
    def __init__(self, name):
        self.name = name

    def describe(self):
        print(f"{self.name} is an animal.")
```

## A child that inherits everything

Name the parent in brackets after the child's name. The child gets all of
the parent's methods, `__init__` included:

```python
class Dog(Animal):
    def fetch(self):
        print(f"{self.name} fetches the ball.")


rex = Dog("Rex")
rex.describe()
rex.fetch()
```

Output:

```text
Rex is an animal.
Rex fetches the ball.
```

`Dog` has no `__init__` of its own, so `Dog("Rex")` runs `Animal`'s
`__init__`, which sets `self.name`. `Dog` has no `describe` either.
When you call `rex.describe()`, Python looks for `describe` on the object,
then on `Dog`, then on `Animal`, and uses the first one it finds.

`fetch` is defined on `Dog` only. A plain `Animal` has no `fetch`.

### An empty child: `pass`

A class body cannot be empty; Python needs at least one line. When a
child adds nothing, write `pass`, a statement that does nothing:

```python
class Fish(Animal):
    pass


nemo = Fish("Nemo")
nemo.describe()
```

Output:

```text
Nemo is an animal.
```

`Fish` is a new class that behaves exactly like `Animal`. `pass` works the
same way in an empty function body or an empty `if` branch.

::: try-this
Open `exercises/29/01-animals.py`. Add a `Cat` class that inherits from
`Animal` and has a `meow()` method that prints `<name>: Meow.`. Make one
cat and call `describe()` and `meow()` on it.
:::

## Overriding: replacing a parent method

If the child defines a method with the same name as one in the parent,
Python finds the child's version first and uses it. This is called
**overriding**:

```python
class Dog(Animal):
    def describe(self):
        print(f"{self.name} is a dog.")


Animal("Thing").describe()
Dog("Rex").describe()
```

Output:

```text
Thing is an animal.
Rex is a dog.
```

The parent is not changed. A plain `Animal` still uses its own
`describe`.

## Extending: calling the parent's version too

Sometimes you want the parent's method *plus* something extra.
`super()` gives you the parent class, so `super().describe()` runs
`Animal`'s `describe` on this object:

```python
class Cat(Animal):
    def describe(self):
        super().describe()
        print("  It is also a cat.")


Cat("Tom").describe()
```

Output:

```text
Tom is an animal.
  It is also a cat.
```

::: try-this
Open `exercises/29/02-override.py` and run it. Then swap the two lines
inside `Cat`'s `describe()`, so the `print` comes before
`super().describe()`, and run it again. The order of the lines in the
method is the order of the output.
:::

## A child with its own attribute

Often a child needs data the parent does not have. A dog knows a trick;
other animals do not. The child then needs its own `__init__`:

```python
class Dog(Animal):
    def __init__(self, name, trick):
        super().__init__(name)
        self.trick = trick

    def show_trick(self):
        print(f"{self.name} can {self.trick}.")


rex = Dog("Rex", "roll over")
rex.describe()
rex.show_trick()
```

Output:

```text
Rex is an animal.
Rex can roll over.
```

When a child defines `__init__`, it replaces the parent's, so Python no
longer runs `Animal`'s `__init__` by itself. `super().__init__(name)` runs
it by hand, and that sets `self.name`. Then the child sets its own
attribute. Call `super().__init__(...)` first, so the parent's setup is
done before the child adds to it.

This pattern matters later. In pygame, a game object is often a child of
pygame's `Sprite` class, and its `__init__` starts with
`super().__init__()` before setting its own attributes. Chapter 36a uses
exactly that.

`exercises/29/03-own-attribute.py` holds this example. Try making a
second dog with another trick.

### Common mistake: forgetting `super().__init__()`

Leave the call out, and the parent's attributes are never set:

```python
class Dog(Animal):
    def __init__(self, name, trick):
        self.trick = trick


rex = Dog("Rex", "roll over")
rex.describe()
```

Output:

```text
Traceback (most recent call last):
  File "/home/keiko/Workspace/Python/exercises/29/04-forgot-super.py", line 19, in <module>
    rex.describe()
    ~~~~~~~~~~~~^^
  File "/home/keiko/Workspace/Python/exercises/29/04-forgot-super.py", line 10, in describe
    print(f"{self.name} is an animal.")
             ^^^^^^^^^
AttributeError: 'Dog' object has no attribute 'name'
```

The traceback has two places. Read it from the bottom: the error happened
inside `describe` (line 10), which was called from line 19. `Dog`'s
`__init__` never set `self.name`, and `Animal`'s `__init__` never ran.
The file is `exercises/29/04-forgot-super.py`.

If the child does not need its own `__init__`, leave it out completely,
as in the first `Dog` and in `Fish`. An `__init__` that only calls
`super().__init__(name)` and does nothing else is not needed.

## Side note: `isinstance`

`isinstance(obj, ClassName)` returns `True` if `obj` was made by that
class or by one of its children. This example uses the `Dog` with a
trick, from "A child with its own attribute":

```python
rex = Dog("Rex", "sit")
print(isinstance(rex, Dog))
print(isinstance(rex, Animal))
print(isinstance(Animal("Thing"), Dog))
```

Output:

```text
True
True
False
```

A dog is an animal, but an animal is not necessarily a dog. You will not
need `isinstance` often; usually it is better to give each class its own
version of a method and let Python pick the right one.

## Homework

Homework files are in `exercises/29/homework/`.

::: homework
### Problem 1 — Vehicle, Car and Truck

Open `exercises/29/homework/01-vehicle.py`. A `Vehicle` class with
`__init__(name)` and a `describe()` that prints `<name> is a vehicle.` is
provided, along with a `Car` whose body is only `pass`. Make a car and
call `describe()`. Then add a `Truck` child with its own attribute,
`load`, and a method `describe_load()` that prints
`<name> carries <load> tonnes.`. Make a truck and call both methods.

### Problem 2 — Override

Open `exercises/29/homework/02-override.py`. Change `Car` so it overrides
`describe()` to print `<name> is a car.`. Check that a `Vehicle` still
says "vehicle" and a `Car` says "car".

### Problem 3 — Extend the parent

Open `exercises/29/homework/03-extend.py`. Change `Car` so its
`describe()` first calls `super().describe()`, then prints
`  It has four wheels.`. Both lines should appear.

### Challenge — Two children

Open `exercises/29/homework/04-two-children.py`. Build `Animal` with a
`move()` method, plus two children, `Bird` and `Fish`. Each overrides
`move()` to print how it gets around (`flies`, `swims`). Make one of
each, put them in a list, and loop over it calling `move()`.
:::

Stuck or finished? Open the
[homework solutions page](29-inheritance-solutions.html).
