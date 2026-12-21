# Chapter 30 example: an Account whose methods guard the balance.
# The balance is stored in _balance: the underscore means "use the methods".
# Run with: python exercises/30/01-account.py

class Account:
    def __init__(self, owner):
        self.owner = owner
        self._balance = 0

    def deposit(self, amount):
        if amount > 0:
            self._balance = self._balance + amount
            return True
        return False

    def withdraw(self, amount):
        if amount > 0 and amount <= self._balance:
            self._balance = self._balance - amount
            return True
        return False

    def get_balance(self):
        return self._balance


acc = Account("Keiko")
acc.deposit(100)
acc.withdraw(30)
print(acc.get_balance())

print(acc.withdraw(1000))
print(acc.get_balance())

# Try this: add a can_afford(amount) method that returns True when the
# balance is at least amount, without changing it. Use it in an if
# before a withdraw.
