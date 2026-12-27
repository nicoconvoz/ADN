package main

import "fmt"

func main() {
	var t int64
	k := int64(3)
	for i := int64(1); i <= 50000000; i++ {
		t = (k * (i + (i + 1) + (i + 2) + (i + 3))) % 1000003
	}
	fmt.Println(t)
}
