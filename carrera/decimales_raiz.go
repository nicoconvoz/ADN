package main

import (
	"fmt"
	"math/big"
)

func main() {
	x, y, two, half := big.NewRat(1, 1), new(big.Rat), big.NewRat(2, 1), big.NewRat(1, 2)
	for i := 1; i <= 16; i++ {
		y.Quo(two, x)
		x.Add(x, y)
		x.Mul(x, half)
	}
	fmt.Println(x.RatString())
}
