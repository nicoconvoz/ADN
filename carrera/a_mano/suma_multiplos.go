package main

import "fmt"

// The remainder moves with the counter.
func main() {
	var t int64
	r := int64(1)
	for i := int64(1); i <= 300000000; i++ {
		if r == 0 {
			t += i
		}
		r++
		if r >= 7 {
			r -= 7
		}
	}
	fmt.Println(t)
}
