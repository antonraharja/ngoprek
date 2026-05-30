# 12. Methods and self — Homework solutions

The `.lua` solution files are in `exercises/12/homework/solutions/`.

## Problem 1 — Counter object

**Problem.** A counter table with `inc`, `get`, and `reset` methods.

**How to think about it.** The table holds the state in `count`.
Each method reads or changes `self.count`. The colon definition and
colon call do the wiring for you.

**Worked solution.**

```lua
local counter = { count = 0 }

function counter:inc()
    self.count = self.count + 1
end

function counter:get()
    return self.count
end

function counter:reset()
    self.count = 0
end

counter:inc()
counter:inc()
counter:inc()
print(counter:get())   -- 3

counter:reset()
print(counter:get())   -- 0
```

**Common mistakes.**

- Writing `function counter.inc(self)` — that works (it is the
  expanded form) but reads as if you forgot to use the colon. Pick
  one style.
- Calling `counter.inc()` instead of `counter:inc()`. Without the
  colon, `self` is `nil` and the assignment fails.

## Problem 2 — Dog with bark

**Problem.** Two dog tables with their own names, each calling its
own `:bark()` method.

**How to think about it.** Two tables, each with a `name` field, both
sharing the *same* method definition. Or — if you want to be
explicit — each table defines its own `bark` method. Both work; the
second wastes memory and is rarely worth it.

**Worked solution.**

```lua
local function makeDog(name)
    local dog = { name = name }
    function dog:bark()
        print(self.name .. ": Woof!")
    end
    return dog
end

local rex = makeDog("Rex")
local lassie = makeDog("Lassie")

rex:bark()      -- Rex: Woof!
lassie:bark()   -- Lassie: Woof!
```

A simpler version without the helper function:

```lua
local rex = { name = "Rex" }
function rex:bark()
    print(self.name .. ": Woof!")
end

local lassie = { name = "Lassie" }
function lassie:bark()
    print(self.name .. ": Woof!")
end

rex:bark()
lassie:bark()
```

Both produce the same output. The first is the pattern chapter 13
generalises into a proper class.

**Common mistakes.**

- Sharing one `bark` method by writing `lassie.bark = rex.bark`.
  That *does* work (and prints `Lassie: Woof!` because `self.name`
  reads from whichever table the call started on). It is a perfectly
  valid optimisation. Just be sure you know what you are doing.

## Problem 3 — Calculator object

**Problem.** A calc table with several arithmetic methods that
update an internal value.

**Worked solution.**

```lua
local calc = { value = 0 }

function calc:add(n)
    self.value = self.value + n
end

function calc:sub(n)
    self.value = self.value - n
end

function calc:mul(n)
    self.value = self.value * n
end

function calc:show()
    print("Value: " .. self.value)
end

calc:add(10)
calc:show()    -- Value: 10
calc:mul(3)
calc:show()    -- Value: 30
calc:sub(5)
calc:show()    -- Value: 25
```

**Common mistakes.**

- Returning the new value from each method instead of updating
  `self.value`. Both designs are reasonable; the spec asks for
  in-place updates, so the methods modify `self.value`.

## Challenge — Stack

**Problem.** A LIFO stack with `push`, `pop`, `peek`, `size`.

**Worked solution.**

```lua
local stack = { items = {} }

function stack:push(v)
    table.insert(self.items, v)
end

function stack:pop()
    return table.remove(self.items)
end

function stack:peek()
    return self.items[#self.items]
end

function stack:size()
    return #self.items
end

stack:push("a")
stack:push("b")
stack:push("c")
print(stack:size())    -- 3
print(stack:peek())    -- c
print(stack:pop())     -- c
print(stack:pop())     -- b
print(stack:size())    -- 1
```

`table.insert` and `table.remove` without a position both work at
the end of the list, which is the right place for stack operations.

**Common mistakes.**

- Using `table.insert(self.items, 1, v)` and `table.remove(self.items, 1)`.
  That inserts at the *front* and is a queue, not a stack. It also
  costs more because every other item has to shift.
- Forgetting to return from `pop` and `peek`. The default return
  value is `nil`, which silently breaks the test.

## Done?

The next chapter takes this object pattern one step further. With
**metatables**, you can stop writing the same boilerplate for every
"class" and start sharing method tables across many instances.
