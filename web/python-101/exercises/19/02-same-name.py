# Chapter 19 example: why the two loop variables need different names.
# Both loops use i. The outer loop still runs three times, but after
# the inner loop i holds the inner loop's last value.
#
# Run with: python exercises/19/02-same-name.py

for i in range(1, 4):
    for i in range(1, 3):
        print("inner", i)
    print("end of outer turn, i is", i)
