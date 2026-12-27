package main

import (
	"fmt"
	"math/big"
)

func main() {
	t, p, x := new(big.Rat), new(big.Rat), new(big.Rat)
	tenth, top, less := big.NewRat(1, 10), big.NewRat(1000, 1), big.NewRat(99975, 100)
	for i := int64(1); i <= 3000000; i++ {
		x.SetInt64(i)
		t.Add(t, p.Mul(tenth, x))
		if t.Cmp(top) > 0 {
			t.Sub(t, less)
		}
	}
	whole := new(big.Int).Quo(t.Num(), t.Denom())
	r := "no"
	if t.Sub(t, x.SetInt(whole)).Cmp(big.NewRat(1, 4)) == 0 {
		r = "si"
	}
	fmt.Println(whole, r)
}
