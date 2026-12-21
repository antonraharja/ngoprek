# Part 2 mini-project: Trip Planner

Build a program that asks about a car trip and prints the driving time
and the fuel cost per person. It uses variables, arithmetic, input and
`std::format`.

## What to build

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

    $ g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/starter.cpp
    $ ./trip-planner

## Plan it first

Write down the formulas before the code:

- time in hours = distance / speed
- litres = distance / kilometres per litre
- cost = litres * price
- share = cost / people

Then work out the example by hand, so you have numbers to compare with.

## Hints

- Read one value and print it back before you add the next one.
- For the time, calculate the total **minutes**, round them with
  `std::round`, convert to `int` with `static_cast`, then use `/` and
  `%`.
- `{:02}` shows a number with two digits: 9 becomes `09`.
- To align the time like the numbers, first format it into a string,
  then put that string in a wide column.

## Try breaking it

Enter 0 as the number of people. Dividing a `double` by zero does not
stop the program. It gives `inf`, for infinity. Dividing an `int` by
zero, on the other hand, normally crashes the program. Part 3 teaches
how to check for such input.

Next is [Chapter 9, Decisions](09-decisions.html).
