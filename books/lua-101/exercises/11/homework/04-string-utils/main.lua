-- Homework 11, challenge -- main script.
--
-- Run from this folder:
--   cd exercises/11/homework/04-string-utils
--   lua main.lua

local su = require("string_utils")

print(su.shout("hello"))
print(su.echo("hi", 4))
print(su.reverse_words("one two three four"))
