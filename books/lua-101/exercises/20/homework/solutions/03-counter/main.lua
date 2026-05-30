-- Homework 20, problem 3 -- solution main.

local counter = require("counter")

counter.increment()
counter.increment()
counter.increment()
print(counter.get())

counter.reset()
print(counter.get())
