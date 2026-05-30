# 12. Methods and self

You have called functions stored on tables many times now —
`string.format`, `table.insert`, `math.floor`. The values inside
those tables behave like functions because that is what they are.
This chapter shows how to define your own functions that *belong to*
a particular table and what the colon syntax (`obj:method()`) does
under the hood. The colon is everywhere in Roblox; understanding it
once explains a great deal of Roblox code.

## Functions on tables, the long way

A function on a table is just a value at a string key:

```lua
local counter = { count = 0 }

function counter.step(c)
    c.count = c.count + 1
end

counter.step(counter)
counter.step(counter)
counter.step(counter)
print(counter.count)   -- 3
```

The function `counter.step` takes the table itself as its first
argument. The body uses that argument to read and update the
counter. The call has to pass `counter` explicitly:
`counter.step(counter)`. This works but reads awkwardly.

## The colon shortcut

Lua's colon does two things at once. It is a small piece of syntax
sugar that makes the table-bound calling style cleaner.

**Calling with `:`** automatically passes the table itself as the
first argument:

```lua
counter:step()   -- exactly the same as counter.step(counter)
```

**Defining with `:`** automatically declares a parameter named
`self` that receives the table:

```lua
function counter:step()
    self.count = self.count + 1
end
```

This is the same definition as before, written more compactly.
Combine both shortcuts:

```lua
local counter = { count = 0 }

function counter:step()
    self.count = self.count + 1
end

counter:step()
counter:step()
counter:step()
print(counter.count)   -- 3
```

Inside the body, `self` is just a normal parameter name. You can
write `self.x` to read a field or `self.x = ...` to change one. The
name `self` is a convention. Lua does not enforce it (it is just the
implicit parameter created by the colon definition).

::: try-this
Open `exercises/12/01-counter.lua`. The file has a `counter:step`
defined. Add a `counter:reset` that sets `self.count` back to `0`.
Call it from the bottom of the file.
:::

## Built-in colon calls

Many built-in functions can be called with either dot or colon
syntax. The two forms are interchangeable:

```lua
local name = "anton"

print(string.upper(name))   -- ANTON
print(name:upper())         -- ANTON     -- same
```

`name:upper()` passes `name` as the first argument to `string.upper`.
This works because strings carry an implicit pointer to the `string`
table — Lua wires it up so that any string method can be called as
`s:method()`. You will see this everywhere in real Lua code; it is
the dominant style.

## A small game object

Method syntax is most useful when you have several pieces of state
that go together. A dog with a name and a number of barks left:

```lua
local dog = {
    name = "Rex",
    barks_left = 3,
}

function dog:bark()
    if self.barks_left <= 0 then
        print(self.name .. " is hoarse.")
        return
    end
    print(self.name .. ": Woof!")
    self.barks_left = self.barks_left - 1
end

dog:bark()       -- Rex: Woof!
dog:bark()       -- Rex: Woof!
dog:bark()       -- Rex: Woof!
dog:bark()       -- Rex is hoarse.
```

The `dog` table holds the state; the method changes the state every
time it is called. This is the small piece of object orientation you
need for the next chapter, and the same pattern you will see in
Roblox: an `Instance` (a table) with methods like `:Destroy()`,
`:GetChildren()`, `:Clone()`.

## Common mistake: mixing the two forms

`obj.method()` and `obj:method()` are **not** the same call. The
first does *not* pass `obj` automatically. If the method was defined
with `:`, calling with `.` and forgetting to pass `obj` leaves
`self` as `nil`:

```lua
dog.bark()        -- error: attempt to index a nil value (local 'self')
```

The fix is one character: use `:`.

The reverse mistake — `obj:method(obj)` — passes `obj` twice. The
first goes into `self`, and the second becomes an extra argument.
Most of the time the second is just ignored, but it can confuse
debugging.

## Homework

::: homework
### Problem 1 — Counter object

Open `exercises/12/homework/01-counter-object.lua`. Build a `counter`
table with the fields and methods:

- `counter.count` — starts at `0`.
- `counter:inc()` — adds `1`.
- `counter:get()` — returns the current count.
- `counter:reset()` — sets `count` back to `0`.

Call them in sequence and print the value at each step.

### Problem 2 — Dog with bark

Open `exercises/12/homework/02-dog.lua`. Build a `dog` table with a
`name` field and a `:bark()` method that prints `<name>: Woof!`.
Make a second dog with a different name. Call both `:bark()` and
confirm each one prints its own name.

### Problem 3 — Calculator object

Open `exercises/12/homework/03-calculator.lua`. Build a calculator
table with:

- `calc.value` — starts at `0`.
- `calc:add(n)` — adds `n` to `calc.value`.
- `calc:sub(n)` — subtracts.
- `calc:mul(n)` — multiplies.
- `calc:show()` — prints the current value with a label.

Chain a few calls and confirm the value updates as expected.

### Challenge — Stack

Open `exercises/12/homework/04-stack.lua`. Build a `stack` table that
behaves like a stack of values:

- `stack.items` — a list.
- `stack:push(v)` — adds `v` to the top.
- `stack:pop()` — removes and returns the top.
- `stack:peek()` — returns the top without removing it (or `nil` if
  empty).
- `stack:size()` — returns how many items are stored.

Use `table.insert` and `table.remove` without the second argument —
that gives push/pop at the end of the list, which is the standard
stack behaviour.
:::

Stuck or finished? Open the
[homework solutions page](12-methods-and-self-solutions.html).
