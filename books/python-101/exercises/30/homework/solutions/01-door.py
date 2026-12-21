# Homework 30, problem 1 -- solution.
# A Door whose methods make sure a locked door is never open.
# Run with: python exercises/30/homework/solutions/01-door.py

class Door:
    def __init__(self, code):
        self._code = code
        self._locked = True
        self._open = False

    def unlock(self, code):
        if code == self._code:
            self._locked = False
            return True
        return False

    def lock(self):
        if self._open:
            return False
        self._locked = True
        return True

    def open(self):
        if self._locked:
            return False
        self._open = True
        return True

    def close(self):
        self._open = False

    def is_open(self):
        return self._open


door = Door("1234")
print(door.open())
print(door.unlock("0000"))
print(door.unlock("1234"))
print(door.open())
print(door.lock())
door.close()
print(door.lock())
print(door.is_open())
