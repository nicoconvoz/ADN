package main

import "fmt"

// Half of the table, doubled, and the diagonal; i multiplies once per row.
func main() {
	var t, d int64
	n := int64(20000)
	for i := int64(1); i <= n; i++ {
		var s int64
		for j := int64(1); j < i; j++ {
			s += j
		}
		t += i * s
		d += i * i
	}
	fmt.Println(2*t + d)
}
