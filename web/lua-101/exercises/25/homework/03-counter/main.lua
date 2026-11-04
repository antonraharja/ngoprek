-- Homework 25, problem 3 -- main script.
--
-- Run from this folder:
--   cd exercises/25/homework/03-counter
--   lua main.lua

local counter = require("counter")

counter.increment()
counter.increment()
counter.increment()
print(counter.get())     -- expect 3

counter.reset()
print(counter.get())     -- expect 0
