package main

import (
	"fmt"
	"math/big"
)

// An integer and a power of 1000 apart: exact because whoever wrote it knew that every rate is in thousandths.
func main() {
	total := new(big.Int)
	scale := new(big.Int).Exp(big.NewInt(1000), big.NewInt(360), nil)
	for rate := int64(10); rate <= 200; rate += 5 {
		x, f := big.NewInt(1000), big.NewInt(1000+rate)
		for i := 1; i <= 360; i++ {
			x.Mul(x, f)
		}
		total.Add(total, x.Quo(x, scale))
	}
	fmt.Println(total)
}
