package main

import "fmt"

// Only the last turn counts.
func main() {
	k, i := int64(3), int64(50000000)
	fmt.Println((k * (i + (i + 1) + (i + 2) + (i + 3))) % 1000003)
}
