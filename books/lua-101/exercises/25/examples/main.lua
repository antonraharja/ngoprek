-- Chapter 25 example: a script that uses the greet module.
--
-- Run from this folder:
--   cd exercises/25/examples
--   lua main.lua

local greet = require("greet")

greet.hello("Keiko")
greet.bye("Keiko")
