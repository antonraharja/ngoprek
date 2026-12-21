# Homework 14, problem 3 -- solution: Censor.
#
# Replaces every "darn" with "****".
#
# Run with: python exercises/14/homework/solutions/03-censor.py

message = "this darn door is darn stuck"

censored = message.replace("darn", "****")
print(censored)
