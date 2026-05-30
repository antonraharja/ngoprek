-- Chapter 11 example: a script that uses the greet module.
--
-- Run from this folder:
--   cd exercises/11/examples
--   lua main.lua

local greet = require("greet")

greet.hello("Keiko")
greet.bye("Keiko")
