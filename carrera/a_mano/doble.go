package main

import "fmt"

func main() {
	var t int64
	for i := int64(20000); i > 0; i-- {
		var s int64
		for j := int64(1); j <= 20000; j++ {
			s += j
		}
		t += i * s
	}
	fmt.Println(t)
}
