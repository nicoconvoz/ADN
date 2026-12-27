package main

import "fmt"

// The first turn and the last one, by half of the turns.
func main() {
	n := int64(300000000)
	first, last := int64(1), n
	fmt.Println((first + last) * n / 2)
}
