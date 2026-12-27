package main

import "fmt"

func main() {
	var t int64
	n := int64(9000)
	for i := int64(1); i <= n; i++ {
		for j := int64(1); j <= n; j++ {
			if (i+j)%7 == 0 {
				t += i * j
			}
		}
	}
	fmt.Println(t)
}
