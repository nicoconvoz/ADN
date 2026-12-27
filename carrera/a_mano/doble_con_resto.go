package main

import "fmt"

func main() {
	var t int64
	n := int64(9000)
	for i := int64(1); i <= n; i++ {
		r := (i + 1) % 7
		for j := int64(1); j <= n; j++ {
			if r == 0 {
				t += i * j
			}
			r++
			if r >= 7 {
				r -= 7
			}
		}
	}
	fmt.Println(t)
}
