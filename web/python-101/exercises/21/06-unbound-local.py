# Chapter 21a example: this program crashes on purpose.
#
# score is assigned inside add_point, so Python treats score as a
# new local variable there. The right side reads that local before
# it has a value, and Python raises UnboundLocalError.
#
# Run with: python exercises/21/06-unbound-local.py

score = 0

def add_point():
    score = score + 1

add_point()
print(score)
