class Switch:
    def __init__(self):
        self.on = False

    def toggle(self):
        self.on = not self.on

    def is_on(self):
        return self.on


s = Switch()
print(s.is_on())
s.toggle()
print(s.is_on())
s.toggle()
print(s.is_on())
