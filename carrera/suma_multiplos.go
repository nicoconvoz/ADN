package main

import "fmt"

func main() {
	var t, i int64 = 0, 1
	for i <= 300000000 {
		if i%7 == 0 {
			t = t + i
		}
		i = i + 1
	}
	fmt.Println(t)
}
