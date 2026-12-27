package main

import "fmt"

func main() {
	var t int64
	for i := int64(300000000); i != 0; i-- {
		t += i
	}
	fmt.Println(t)
}
