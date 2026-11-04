package counter

var count = 0

func Increment() {
	count++
}

func Get() int {
	return count
}

func Reset() {
	count = 0
}
