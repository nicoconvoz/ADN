package main

import "fmt"

func main() {
	var s int64
	k := int64(3)
	for i := int64(1); i <= 100000000; i++ {
		s += i
	}
	fmt.Println(k * s)
}
