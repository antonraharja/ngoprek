# 30. Designing a small class

You can build classes, make many instances, and inherit. This last
chapter of Part 6 adds almost no new syntax. It is about designing a class
that is safe and easy to use. The main idea has a long name,
**encapsulation**, but it is simple.

## Let the methods guard the data

Encapsulation means keeping an object's data valid by changing it only
through its own methods. Other code asks the object to do things; it does
not reach in and change the attributes directly.

Here is a bank account. The balance must never go negative, and a deposit
must be a positive amount. The methods check those rules:

```python
class Account:
    def __init__(self, owner):
        self.owner = owner
        self._balance = 0

    def deposit(self, amount):
        if amount > 0:
            self._balance = self._balance + amount
            return True
        return False

    def withdraw(self, amount):
        if amount > 0 and amount <= self._balance:
            self._balance = self._balance - amount
            return True
        return False

    def get_balance(self):
        return self._balance


acc = Account("Keiko")
acc.deposit(100)
acc.withdraw(30)
print(acc.get_balance())

print(acc.withdraw(1000))
print(acc.get_balance())
```

Output:

```text
70
False
70
```

`deposit` and `withdraw` return `True` when they worked and `False` when
they refused, so the caller can tell what happened. The refused withdrawal left the
balance at `70`.

As long as every change goes through a method that checks first, the
account cannot reach an impossible state.

## The underscore: "use the methods"

The balance is stored in `self._balance`, not `self.balance`. A name that
starts with one underscore is a signal to other programmers: *this is
internal; do not use it from outside the class, use the methods*.
Chapter 25 used the same convention for helper functions in a module.

Python does not enforce it. `acc._balance = -500` still works and breaks
the rule. The underscore only makes the mistake easy to see: code outside
the class that writes `._something` is breaking the deal.

`owner` has no underscore. Reading it from outside, as in
`print(acc.owner)`, is fine.

## A small public side

Think of a class as having two sides:

- The **inside**: attributes like `_balance`, and any helper logic.
  Details that may change later.
- The **outside**: the methods other code calls. Here: `deposit`,
  `withdraw` and `get_balance`.

Keep the outside small and clear. Someone using `Account` needs three
methods and does not need to know how the balance is stored. If you later
store it in cents, as a whole number, only the inside changes; every
program that uses the three methods keeps working.

## Names: verbs for methods, nouns for attributes

Methods *do* things, so name them with verbs: `deposit`, `withdraw`,
`move`, `attack`, `reset`. Attributes *hold* things, so name them with
nouns: `balance`, `name`, `hp`. `acc.withdraw(30)` reads like an
instruction, and it is one.

Do not use the name of a built-in function, such as `max`, `min`, `sum`,
`list` or `round`, for a variable or parameter. A parameter called `max`
hides the `max()` function inside that method. Write `max_hp` or `limit`
instead. A method name is different: `door.open()` is fine, because it
is reached through the object and does not hide the built-in `open()`.

::: try-this
Open `exercises/30/01-account.py`. Add a `can_afford(amount)` method that
returns `True` if the balance is at least `amount`, without changing it.
Use it in an `if` before a withdraw.
:::

## Three questions for any class

When you design a class, ask:

1. **What does it know?** Its attributes: an account knows its owner and
   balance.
2. **What can it do?** Its methods: deposit, withdraw, report the
   balance.
3. **What must always stay true?** The rules the methods protect: the
   balance is never negative.

Answer those three before you write code, and most of the class follows.

## Homework

Homework files: `exercises/30/homework/`. Store the state that changes
in attributes that start with an underscore.

::: homework
### Problem 1 — Locked door

Open `exercises/30/homework/01-door.py`. Design a `Door` that starts
closed and locked, with a secret code. `unlock(code)` unlocks it only
with the right code; `lock()` locks it, but only if it is closed;
`open()` opens it only if it is unlocked; `close()` closes it;
`is_open()` reports. Methods that can refuse return `True` or `False`.
The rule to protect: a locked door is never open.

### Problem 2 — Clamped health

Open `exercises/30/homework/02-health.py`. Design a `Health` class with
a `max_hp`. `heal(n)` raises health but never above `max_hp`; `damage(n)`
lowers it but never below `0`; `get()` reads it. Both ignore a negative
`n`. The rule to protect: health stays between `0` and `max_hp`.

### Problem 3 — Light switch

Open `exercises/30/homework/03-switch.py`. Design a `Switch` that is
on or off. `toggle()` flips it, `is_on()` reports its state. Start it
off, toggle a few times, and print the state after each.

### Challenge — Stack with a guard

Open `exercises/30/homework/04-stack.py`. Redesign your Chapter 26
`Stack` so it cannot crash: `pop()` and `peek()` on an empty stack return
`None` instead of raising an `IndexError`. Store the list in `_items` and
add an `is_empty()` method. Show it working, including a `pop` on an
empty stack.
:::

Stuck or finished? Open the
[homework solutions page](30-designing-a-class-solutions.html).
