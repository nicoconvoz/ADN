package main

import "fmt"

func main() {
	var t []any
	for i := 1; i <= 2000000; i++ {
		t = append(t, i)
		t = append(t, "ab")
	}
	suma, veces := 0, 0
	for i := 0; i < len(t); i += 2 {
		suma += t[i].(int)
		if t[i+1].(string) == "ab" {
			veces++
		}
	}
	fmt.Println(suma, veces)
}
