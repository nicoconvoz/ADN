package main

import "fmt"

func main() {
	var t int64
	for i := int64(1); i <= 300000000; i++ {
		t += i
	}
	fmt.Println(t)
}
