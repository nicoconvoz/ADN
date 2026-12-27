package main

import (
	"fmt"
	"math/big"
)

func main() {
	total, one := new(big.Int), big.NewRat(1, 1)
	for rate := int64(10); rate <= 200; rate += 5 {
		x, f := big.NewRat(1000, 1), new(big.Rat)
		for i := 1; i <= 360; i++ {
			f.Add(one, f.SetFrac64(rate, 1000))
			x.Mul(x, f)
		}
		total.Add(total, new(big.Int).Quo(x.Num(), x.Denom()))
	}
	fmt.Println(total)
}
