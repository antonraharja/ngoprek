package main

import "fmt"

type ageError struct {
	age int
}

func (e ageError) Error() string {
	if e.age < 0 {
		return fmt.Sprintf("age %d is below 0", e.age)
	}
	return fmt.Sprintf("age %d is above 150", e.age)
}

func checkAge(age int) error {
	if age < 0 || age > 150 {
		return ageError{age: age}
	}
	return nil
}

func report(age int) {
	err := checkAge(age)
	if err != nil {
		fmt.Printf("%d: %v\n", age, err)
		return
	}
	fmt.Printf("%d: OK\n", age)
}

func main() {
	report(30)  // 30: OK
	report(-3)  // -3: age -3 is below 0
	report(200) // 200: age 200 is above 150
}
