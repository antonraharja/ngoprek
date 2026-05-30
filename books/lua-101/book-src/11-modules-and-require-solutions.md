# 11. Modules and require — Homework solutions

Every problem has its own folder under
`exercises/11/homework/solutions/`. To run a solution:

    cd exercises/11/homework/solutions/01-greet-module
    lua main.lua

## Problem 1 — Greet module

**Problem.** Finish a `greet.lua` module that exposes `hello` and
`bye`.

**How to think about it.** Follow the standard pattern: create `M`,
add functions, return `M`. The two functions are tiny — one
`print` each.

**Worked solution.** `greet.lua`:

```lua
local M = {}

function M.hello(name)
    print("Hello, " .. name .. "!")
end

function M.bye(name)
    print("Goodbye, " .. name .. ".")
end

return M
```

`main.lua`:

```lua
local greet = require("greet")

greet.hello("Keiko")
greet.bye("Keiko")
```

**Common mistakes.**

- Forgetting `return M` at the end of the module. `require` then
  returns `true` instead of the table, and `greet.hello` fails with
  *attempt to index a boolean value*.
- Running from the wrong directory. `cd` into the folder first.

## Problem 2 — Math helpers

**Problem.** A module with `double` and `triple`.

**How to think about it.** Same shape as problem 1 but with simple
maths instead of prints. Note that the module's `M.double` takes
*the value* and returns *a new value* — the caller does the printing.

**Worked solution.** `math_helpers.lua`:

```lua
local M = {}

function M.double(x)
    return x * 2
end

function M.triple(x)
    return x * 3
end

return M
```

`main.lua`:

```lua
local mh = require("math_helpers")

print(mh.double(7))    -- 14
print(mh.triple(7))    -- 21
print(mh.double(mh.triple(5)))   -- 30
```

**Common mistakes.**

- `print` inside the module. The point of returning values is that
  the caller decides what to do with them.

## Problem 3 — Counter

**Problem.** A module with `increment`, `get`, and `reset`. The
internal counter must persist across calls.

**How to think about it.** A `local` declared at the top of the
module file (outside any function) lives for the lifetime of the
module — which, thanks to `require`'s caching, is for the lifetime
of the whole program. The three exposed functions all read and
modify that same variable.

**Worked solution.** `counter.lua`:

```lua
local M = {}

local count = 0

function M.increment()
    count = count + 1
end

function M.get()
    return count
end

function M.reset()
    count = 0
end

return M
```

`main.lua`:

```lua
local counter = require("counter")

counter.increment()
counter.increment()
counter.increment()
print(counter.get())     -- 3

counter.reset()
print(counter.get())     -- 0
```

**Common mistakes.**

- Declaring `count` *inside* `M.increment`. Then every call resets it
  to `0` and the first line bumps it to `1` again. Outside the
  function is where the persistent state has to live.
- Putting `count` *on* `M` (i.e. `M.count`). That works, but it also
  lets every other file read and overwrite `count` directly. The
  whole point of the module is to expose only a controlled surface.

## Challenge — String utilities

**Problem.** A module with three string functions of your own design.

**How to think about it.** Pick three. The example below shows a
working `shout`, `echo`, and `reverse_words`. The third one walks
the string character by character to split on spaces; if that feels
too much, replace it with something simpler like
`M.exclaim(s) -> s .. "!"`.

**Worked solution.** `string_utils.lua`:

```lua
local M = {}

function M.shout(s)
    return string.upper(s) .. "!"
end

function M.echo(s, n)
    local parts = {}
    for i = 1, n do
        parts[i] = s
    end
    return table.concat(parts, " ")
end

function M.reverse_words(s)
    local words = {}
    for word in string.gmatch(s, "%S+") do
        table.insert(words, 1, word)
    end
    return table.concat(words, " ")
end

return M
```

`main.lua`:

```lua
local su = require("string_utils")

print(su.shout("hello"))             -- HELLO!
print(su.echo("hi", 4))              -- hi hi hi hi
print(su.reverse_words("one two three four"))  -- four three two one
```

`string.gmatch` is a built-in that walks every match of a pattern in
a string. The pattern `%S+` means *one or more non-whitespace
characters* — exactly a word. The `table.insert(..., 1, word)` form
puts each new word at position 1, pushing the previous ones along,
which is how the list ends up reversed.

**Common mistakes.**

- Forgetting that `string.gmatch` is part of the standard library
  and is fine to use even though it has not had its own section.
  All built-in functions are available the moment Lua starts.

## Done?

Part 4 is finished once the four homework programs run. The Part 4
mini-project — a [Text Adventure](project-04-text-adventure.html) —
combines functions, tables, and modules into a tiny game world.
