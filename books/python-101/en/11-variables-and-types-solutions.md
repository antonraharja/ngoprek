# 11. Variables and types — Homework solutions

The `.py` solution files are in
`exercises/11/homework/solutions/`. The walkthroughs below explain the
thinking.

## Problem 1 — Player vitals

**Problem.** Create four variables of the right types and print each
with a label.

**How to think about it.** Four assignments, four print lines. Match
types to values: a string for `name`, whole numbers for `level` and
`hit_points`, a boolean for `alive`. Each label is plain text, so an
f-string with the label and the name in braces does the job.

**Worked solution.**

```python
name = "Keiko"
level = 7
hit_points = 95
alive = True

print(f"Name: {name}")
print(f"Level: {level}")
print(f"Hit points: {hit_points}")
print(f"Alive: {alive}")
```

Output:

```text
Name: Keiko
Level: 7
Hit points: 95
Alive: True
```

The f-string turns the boolean `True` into the text `True` by itself.
The comma form from Chapter 9 works as well: `print("Alive:", alive)`.

**Common mistakes.**

- Quoting `True` or `False`. Quoting `True` makes it the string
  `"True"`; it prints the same but is a str, as `type(alive)` would
  show.
- Writing `true` or `false` in lower case. Python raises a
  `NameError`, because `true` is not a name it knows.

## Problem 2 — Type checker

**Problem.** Print the type of five values.

**How to think about it.** `type(value)` gives the type, and `print`
shows it. Put one inside the other: `print(type(42))`. Python runs the
inner call first. No variables are needed.

**Worked solution.**

```python
print(type("world"))
print(type(42))
print(type(3.14))
print(type(False))
print(type(None))
```

Output:

```text
<class 'str'>
<class 'int'>
<class 'float'>
<class 'bool'>
<class 'NoneType'>
```

**Common mistakes.**

- Writing `type(42)` without `print`. In a file, the type is worked out
  and then thrown away; nothing appears.
- Wrapping the call in quotes: `print("type(42)")`. That prints the
  text `type(42)`. Without quotes, Python runs it.

## Problem 3 — Rename and reassign

**Problem.** Rename three poorly named variables, print them after the
label `Before:`, give them new values, and print them again after the
label `After:`.

**How to think about it.** Read the values to find out what each
variable is for: `a = "Sword of Light"` is an item name, so call it
`item_name`; `12` next to an item is likely its level; `True` could be
"is it equipped". Then follow the steps: print, assign new values,
print.

**Worked solution.** The starter has:

```python
a = "Sword of Light"
b = 12
c = True
```

A reasonable rewrite:

```python
item_name = "Sword of Light"
item_level = 12
is_equipped = True

print("Before:", item_name, item_level, is_equipped)

item_name = "Shield of Ages"
item_level = 5
is_equipped = False

print("After:", item_name, item_level, is_equipped)
```

Output:

```text
Before: Sword of Light 12 True
After: Shield of Ages 5 False
```

**Common mistakes.**

- Renaming the variable in the first line but not in the `print`
  lines. The old name no longer exists, so Python raises a
  `NameError`.
- Naming a variable after a keyword like `class` or `None`. Python
  raises a `SyntaxError` because those words already have a meaning.

## Challenge — The None mystery

**Problem.** Give a variable `None`, print its type, then give it a
string and print its type again.

**How to think about it.** A variable has no fixed type: its type is
the type of the value it holds right now. So the same name can show
two different types at two moments. Assign `None`, print
`type(treasure)`, assign `"Gold Coin"`, print the type again.

**Worked solution.**

```python
# None is Python's way of saying "there is no value here".
# It is not the same as 0, "" or False. Give a variable the value
# None when it has no real value yet, for example a treasure that
# has not been found.

treasure = None
print("Before:", type(treasure))

treasure = "Gold Coin"
print("After:", type(treasure))
```

Output:

```text
Before: <class 'NoneType'>
After: <class 'str'>
```

**Common mistakes.**

- Writing `none` in lower case. Python raises a `NameError`; the
  spelling is `None` with a capital N.
- Thinking `None` is the same as `False` or `0`. They are different
  values of different types. Chapters 16 and 17 show where they
  behave alike.

## Done?

Next, [Chapter 12 — Strings](12-strings.html) looks closely at the type you have used most. Then
numbers, working with text, keyboard input, and the Part 3
mini-project.
