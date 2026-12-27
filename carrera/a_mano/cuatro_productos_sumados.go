package main

import "fmt"

func main() {
	var t int64
	k := int64(3)
	r, d := (k*(1+2+3+4))%1000003, (k*4)%1000003
	for i := int64(1); i <= 50000000; i++ {
		t += r
		r += d
		if r >= 1000003 {
			r -= 1000003
		}
	}
	fmt.Println(t)
}
