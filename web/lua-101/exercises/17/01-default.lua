-- Chapter 17 example: give a value a default with `or`.
local chosen = nil
local move = chosen or "rock"
print(move)            -- rock  (chosen was nil)
-- Try: change chosen to "paper" above and run again.
