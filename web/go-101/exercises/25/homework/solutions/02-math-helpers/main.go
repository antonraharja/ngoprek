package main

import (
	"fmt"

	mh "mathmodule/mathhelpers"
)

func main() {
	fmt.Println(mh.Double(7))            // 14
	fmt.Println(mh.Triple(7))            // 21
	fmt.Println(mh.Double(mh.Triple(5))) // 30
}
