package main

import (
	"fmt"
	"strconv"
)

func main() {
	nombre := "Nico"
	veces := 0
	for i := 1; i <= 1000000; i++ {
		if "Hola, "+nombre+strconv.Itoa(i%1000) == "Hola, Nico7" {
			veces++
		}
	}
	fmt.Println(veces)
}
