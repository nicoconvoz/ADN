package main

import "fmt"

// Half of the table, doubled, and the diagonal; the remainder moves with j.
func main() {
	var t, d int64
	n := int64(9000)
	for i := int64(1); i <= n; i++ {
		r := (i + 1) % 7
		for j := int64(1); j < i; j++ {
			if r == 0 {
				t += i * j
			}
			r++
			if r >= 7 {
				r -= 7
			}
		}
		if (i+i)%7 == 0 {
			d += i * i
		}
	}
	fmt.Println(2*t + d)
}
