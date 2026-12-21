// Homework 45, problem 2: A strict order reader.
//
// 1. Give order struct tags, so that the names in JSON are product and
//    quantity.
// 2. Write decodeOrder(body io.Reader) (order, error), which reads exactly one
//    JSON object with no unknown fields, as decodeInput does in the chapter.
// 3. Write checkOrder(o order) error. It refuses an empty product, and a
//    quantity outside 1 to 10.
// 4. In main, for each body: decode it, trim the spaces around the product,
//    and check it. Print one line per body:
//      OK: 3 x Tea
//      Invalid JSON: <the decoder's error>
//      Refused: <the check's error>
//
// You need the encoding/json, errors and io packages.
// Write the code that uses them first. When you save, VS Code adds the
// imports for you. An import added by hand before any code uses it is
// removed again when you save. The import block should end up as:
//   import (
//       "encoding/json"
//       "errors"
//       "fmt"
//       "io"
//       "strings"
//   )
//
// Run with: go run exercises/45/homework/06-strict-order.go

package main

import (
	"fmt"
	"strings"
)

type order struct {
	Product  string
	Quantity int
}

// TODO: write decodeOrder and checkOrder here.

func main() {
	bodies := []string{
		`{"product": "Tea", "quantity": 3}`,
		`{"product": "Tea", "quantity": 30}`,
		`{"product": "   ", "quantity": 1}`,
		`{"product": "Tea"}`,
		`{"product": "Tea", "amount": 3}`,
		`{"product": "Tea", "quantity": 3}]`,
	}

	for _, body := range bodies {
		// TODO: write your code here, in place of these placeholder lines:
		_ = strings.NewReader(body)
		fmt.Println("TODO: replace this line")
	}
}
