package main

import "fmt"

// Hundredths in an int64: exact because whoever wrote it knew how many decimals there are, and that it fits.
func main() {
	var t int64
	for i := int64(1); i <= 3000000; i++ {
		t += 10 * i
		if t > 100000 {
			t -= 99975
		}
	}
	r := "no"
	if t%100 == 25 {
		r = "si"
	}
	fmt.Println(t/100, r)
}
