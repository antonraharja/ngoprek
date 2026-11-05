class Health:
    def __init__(self, max):
        self.max = max
        self.current = max

    def heal(self, n):
        if n < 0:
            return
        self.current = self.current + n
        if self.current > self.max:
            self.current = self.max

    def damage(self, n):
        if n < 0:
            return
        self.current = self.current - n
        if self.current < 0:
            self.current = 0

    def get(self):
        return self.current


h = Health(100)
h.damage(30)
print(h.get())
h.heal(1000)
print(h.get())
h.damage(9999)
print(h.get())
