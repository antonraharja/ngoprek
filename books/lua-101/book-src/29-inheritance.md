# 29. Inheritance in depth

Chapter 27 ended with a short look at **inheritance**: one class building
on another. That idea deserves its own chapter, because it is how you
avoid writing the same code twice. A `Dog` and a `Cat` are both
`Animal`s — they share a name and the ability to be described, and only
*differ* in the sound they make. Inheritance lets you write the shared
part once.

## The base class

Start with a general class. Everything common to the whole family lives
here:

```lua
local Animal = {}
Animal.__index = Animal

function Animal.new(name)
    local self = setmetatable({}, Animal)
    self.name = name
    return self
end

function Animal:describe()
    print(self.name .. " is an animal.")
end
```

## A child class that inherits

A child class points its lookups at the base class. The two-line setup
from Chapter 27:

```lua
local Dog = setmetatable({}, { __index = Animal })
Dog.__index = Dog

function Dog.new(name)
    local self = Animal.new(name)     -- build with Animal's fields
    return setmetatable(self, Dog)    -- but tagged as a Dog
end
```

`Dog` has no `describe` method of its own, but because its metatable's
`__index` points at `Animal`, a `Dog` instance finds `describe` there:

```lua
local rex = Dog.new("Rex")
rex:describe()    -- Rex is an animal.   (inherited from Animal)
```

The lookup walks `rex` → `Dog` → `Animal`, and stops at the first place
it finds `describe`.

## Adding behaviour the child alone has

Give the child methods the parent does not have. They live on the child
class and are invisible to the parent and to siblings:

```lua
function Dog:fetch()
    print(self.name .. " fetches the ball.")
end

rex:fetch()       -- Rex fetches the ball.
```

## Overriding: replacing a parent method

If the child defines a method with the **same name** as the parent's,
the child's version is found first and wins. This is called
**overriding**:

```lua
function Dog:describe()
    print(self.name .. " is a dog.")
end

rex:describe()    -- Rex is a dog.   (Dog's version, not Animal's)
```

Now the lookup finds `describe` on `Dog` and never reaches `Animal`.

## Calling the parent's version too

Sometimes you want to *extend* the parent's method, not throw it away —
do what the parent does, then add to it. Call the parent method directly
by name, passing `self`:

```lua
function Dog:describe()
    Animal.describe(self)                 -- do the Animal part first
    print("  ...specifically, a dog.")    -- then the Dog part
end

rex:describe()
-- Rex is an animal.
--   ...specifically, a dog.
```

`Animal.describe(self)` uses the dot form and hands in `self` by hand,
which runs the parent's method on this instance. This "call up to the
parent" move is one of the most useful tools in object-oriented code.

::: try-this
Open `exercises/29/01-animals.lua`. It has `Animal` and `Dog`. Add a
`Cat` class that also inherits from `Animal`, overrides `describe` to
say it is a cat, and adds a `meow` method. Make one cat and call both.
:::

## Homework

Homework files are in `exercises/29/homework/`.

::: homework
### Problem 1 — Vehicle and Car

Open `exercises/29/homework/01-vehicle.lua`. Build a base `Vehicle`
class with `.new(name)` and a `:describe()` that prints `<name> is a
vehicle.`. Then build a `Car` that inherits from it. Make a car and call
`:describe()` — it should print using the inherited method.

### Problem 2 — Override

Open `exercises/29/homework/02-override.lua`. Starting from the
`Vehicle`/`Car` classes, override `:describe()` on `Car` so it prints
`<name> is a car.` instead. Confirm a `Vehicle` still says "vehicle" and
a `Car` says "car".

### Problem 3 — Extend the parent

Open `exercises/29/homework/03-extend.lua`. Override `Car:describe()` so
it first calls `Vehicle.describe(self)` and then prints an extra line,
`  It has four wheels.`. Both lines should appear.

### Challenge — Two children

Open `exercises/29/homework/04-two-children.lua`. Build `Animal` plus
two children, `Bird` and `Fish`. Each overrides `:move()` to print how
it gets around (`flies`, `swims`). Make one of each, put them in a list,
and loop over the list calling `:move()` on each.
:::

Stuck or finished? Open the
[homework solutions page](29-inheritance-solutions.html).
