package main

import "fmt"

func main() {
	var t int64
	k := int64(3)
	for i := int64(1); i <= 100000000; i++ {
		t += k * i
	}
	fmt.Println(t)
}
