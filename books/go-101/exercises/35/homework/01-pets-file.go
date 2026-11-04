// Homework 35, problem 1: Pets in a file.
//
// This program has no server. Write loadPets and savePets for the file
// pets.json. A missing file means an empty slice, and a broken file is an error.
// main is finished: each run adds one pet and saves. The file is created in the
// folder you run the program from.
//
// Run with: go run exercises/35/homework/01-pets-file.go

package main

import "fmt"

const petsFile = "pets.json"

type pet struct {
	Name string
	Age  int
}

func loadPets() ([]pet, error) {
	// TODO: read petsFile, and use errors.Is with os.ErrNotExist.
	return []pet{}, nil
}

func savePets(list []pet) error {
	// TODO: write the list to petsFile as JSON.
	fmt.Println("TODO: savePets does not save yet")
	return nil
}

func main() {
	pets, err := loadPets()
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	pets = append(pets, pet{Name: "Rex", Age: len(pets) + 1})

	err = savePets(pets)
	if err != nil {
		fmt.Println("Error:", err)
		return
	}

	fmt.Println("Pets:", pets)
}
