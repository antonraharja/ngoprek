# Part 2 mini-project: Trip Planner

Build a program that asks about a car trip and prints the driving time
and the fuel cost per person. It uses variables, arithmetic, input and
`std::format`.

## What to build

Input:

```text
Yogyakarta
430
70
12
10000
4
```

Output:

    Destination: Yogyakarta
    Distance (km): 430
    Average speed (km/h): 70
    Fuel use (km per litre): 12
    Fuel price per litre: 10000
    People: 4

    Trip to Yogyakarta
    ------------------------------
    Driving time        6 h 09 min
    Fuel (litres)             35.8
    Fuel cost               358333
    Per person               89583

Requirements:

- The destination may contain spaces.
- The distance, speed, fuel use and fuel price may have decimals.
- The time is shown in hours and minutes, with two digits for the
  minutes.
- The results line up in two columns.

## Files

`projects/01-trip-planner/` has `starter.cpp`, which reads the
destination and leaves the rest to you, and `finished.cpp`.

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/starter.cpp
./trip-planner
```

Try to finish the program from the starter before you open
`finished.cpp`. When you are stuck, open it for one step only, then
close it again.

## Plan it first

Write down the formulas before the code:

- time in hours = distance / speed
- litres = distance / kilometres per litre
- cost = litres * price
- share = cost / people

Then work out the example by hand, so you have numbers to compare with.
For the trip to Yogyakarta:

| Value | Calculation | Result |
|---|---|---|
| time in hours | 430 / 70 | 6.142857... |
| time in minutes | 6.142857... * 60 | 368.57..., rounded 369 |
| hours and minutes | 369 / 60 and 369 % 60 | 6 h 9 min |
| litres | 430 / 12 | 35.833... |
| cost | 35.833... * 10000 | 358333.33... |
| share | 358333.33... / 4 | 89583.33... |

These are the numbers your program must print, rounded the way the
output shows them. If your result differs, you know which line of the
table to look at.

Then decide the type of each value, as in Chapter 5:

| Value | Type | Why |
|---|---|---|
| destination | `std::string` | text, may contain spaces |
| distance, speed, fuel use, fuel price | `double` | measurements, may have decimals |
| people | `int` | counted |
| minutes per hour | `constexpr int` | fixed, never changes |
| total minutes, hours, minutes | `int` | whole numbers for `/` and `%` |
| litres, cost, share | `double` | results of `double` calculations |

## Build it in stages

Do not write the whole program and then compile it for the first time.
Add one stage, compile, run, and compare with the table above. When
something goes wrong, the mistake is then in the few lines you just
added.

### Stage 1: read everything

The starter reads the destination with `std::getline`. That is the
first read in the program, so there is no newline waiting yet, and
`std::ws` is not needed. All the later values are single numbers, which
`>>` reads.

Add the variables, one prompt and one `>>` per value. Give each
variable a starting value of 0. Then print every value back, one per
line, before doing any calculation.

**Test:** type the Yogyakarta example. All six values must come back
exactly as you typed them. Also try a destination with a space, such as
`Banda Aceh`. If only `Banda` comes back, the destination was read with
`>>`.

### Stage 2: the driving time

Calculate the time in minutes as a `double`, round it with
`std::round`, and convert it to an `int` with `static_cast`. Then split
it with `/` and `%`, as in the homework of Chapter 6. Print hours and
minutes on one line, still without formatting. `std::round` is in
`<cmath>`, which the starter does not include yet: add
`#include <cmath>` at the top.

**Test:** the example must give 6 and 9. Also try trips whose time you
know without a calculator: 120 km at 60 km/h is exactly 2 hours, so 2
and 0. 90 km at 60 km/h is 1 and 30.

### Stage 3: fuel and cost

Add the litres, the cost and the share. They are three short lines,
each using the line before it.

**Test:** compare all three with the table. 35.833..., 358333.33... and
89583.33... may print as `35.8333`, `358333` and `89583.3`, because
`std::cout` shows 6 significant digits. That is fine at this stage.
Formatting comes next.

### Stage 4: the output

Replace the test output with the plan. Use one pattern for all four
lines: a label 16 wide on the left, a value 14 wide on the right, 30 in
total. The ruler line is an empty string filled with `-` to 30
characters.

- Litres with one decimal: `{:>14.1f}`.
- Money with no decimals: `{:>14.0f}`. The rupiah has no smaller unit
  in daily use, so a decimal would only be noise.
- The time is two numbers and some text, not one value. Format it into
  a string first, with `{:02}` for the minutes, and then put that string
  in the same 14-wide column.

**Test:** the output must match the example at the top of this page,
character for character. Spaces count.

## Design choices

**Round the total, then split.** The program rounds the total minutes
once, and then splits them. Rounding the parts separately goes wrong
near a full hour. Take 419.9 km at 60 km/h, which is 419.9 minutes.
Cutting the hours gives 6, and rounding the remaining 59.9 minutes
gives 60, so the result would be `6 h 60 min`. Rounding 419.9 first
gives 420, and 420 / 60 and 420 % 60 give 7 and 0.

**Keep the full value, round when printing.** The litres are kept as
35.833... and only shown as 35.8. The cost is calculated from the full
value. If the litres were rounded to 35.8 first, the cost would be
358000 instead of 358333. Rounding early makes every later result a
little wrong.

**Money as a `double`.** Chapter 6 says to keep money that must add up
exactly in whole units. The fuel cost is not such an amount: it is an
estimate calculated from a measured distance and an average fuel use,
and the share per person is a division that rarely comes out even. Like
the litres, it stays a `double` with its full value and is rounded only
when printed. A shop or a bank, where every rupiah has to match, would
use whole numbers.

**Name the 60.** `constexpr int minutes_per_hour = 60;` appears in three
calculations. With a name, each line says what it does.

## Testing without typing

Each test needs six answers. As Chapter 8 showed, `printf` can type
them for you. Here the finished program is tested with the two trips
from the design choices and stage 2, by sending the answers through a
pipe:

```bash
g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/finished.cpp
printf 'Bandung\n120\n60\n12\n10000\n2\n' | ./trip-planner
```

Output:

    Destination: Distance (km): Average speed (km/h): Fuel use (km per litre): Fuel price per litre: People:
    Trip to Bandung
    ------------------------------
    Driving time        2 h 00 min
    Fuel (litres)             10.0
    Fuel cost               100000
    Per person               50000

```bash
printf 'Somewhere\n419.9\n60\n12\n10000\n3\n' | ./trip-planner
```

Output:

    Destination: Distance (km): Average speed (km/h): Fuel use (km per litre): Fuel price per litre: People:
    Trip to Somewhere
    ------------------------------
    Driving time        7 h 00 min
    Fuel (litres)             35.0
    Fuel cost               349917
    Per person              116639

The prompts run together on one line, because the answers are not
typed and so are not shown. The results are what matters. The first
trip is exactly 2 hours, with the minutes shown as `00`. The second one
shows `7 h 00 min`, not `6 h 60 min`.

Use the same commands for your own version. Keep a few such lines in a
text file, and you can test every stage again with one paste.

## Hints

- Read one value and print it back before you add the next one.
- For the time, calculate the total **minutes**, round them with
  `std::round`, convert to `int` with `static_cast`, then use `/` and
  `%`.
- `{:02}` shows a number with two digits: 9 becomes `09`.
- To align the time like the numbers, first format it into a string,
  then put that string in a wide column.
- If the program does not wait for an answer, look at the line before
  it. A failed read, such as letters typed for the distance,
  makes every later read fail too.

## Try breaking it

Enter 0 as the number of people. Dividing a `double` by zero does not
stop the program. It gives `inf`, for infinity. Dividing an `int` by
zero, on the other hand, is undefined behaviour, and on Linux it
usually stops the program, as Chapter 6 showed. Part 3 teaches how to
check for such input.

```bash
printf 'Bandung\n150\n60\n12\n10000\n0\n' | ./trip-planner
```

Output:

    Destination: Distance (km): Average speed (km/h): Fuel use (km per litre): Fuel price per litre: People:
    Trip to Bandung
    ------------------------------
    Driving time        2 h 30 min
    Fuel (litres)             12.5
    Fuel cost               125000
    Per person                 inf

`cost / people` is a `double` divided by an `int`, so it is a `double`
division, and the result is `inf`. The program goes on and prints it.

Other input is worse. An average speed of 0 makes the time infinite as
well, and converting an infinite `double` to an `int` with
`static_cast` is undefined behaviour: the printed time cannot be
trusted. Letters instead of a number make every later read fail, as
Chapter 8 showed. For now, the program trusts its user. Part 3 adds the
checks.

Next is [Chapter 9, Decisions](09-decisions.html).
