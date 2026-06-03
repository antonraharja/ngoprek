# Chapter 17 example: give a value a default with `or`.
chosen = None
move = chosen or "rock"
print(move)            # rock  (chosen was None)
# Try: change chosen to "paper" above and run again.
