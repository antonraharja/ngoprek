# Chapter 16 example: truthy and falsy values.
# 0, 0.0, "", None and False are falsy. Everything else is truthy.
#
# Run with: python exercises/16/02-truthy.py

if 0:
    print("0 is truthy")
else:
    print("0 is falsy")

if "":
    print("empty string is truthy")
else:
    print("empty string is falsy")

if "false":
    print("the STRING 'false' is truthy (it is just text)")

if None:
    print("None is truthy")
else:
    print("None is falsy")

if False:
    print("False is truthy")
else:
    print("False is falsy")
