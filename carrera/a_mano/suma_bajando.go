package main

import "fmt"

// The first turn and the last one, by half of the turns.
func main() {
	n := int64(300000000)
	first, last := n, int64(1)
	fmt.Println((first + last) * n / 2)
}
