package main

import (
	"fmt"
	"math/big"
)

func main() {
	h, x := new(big.Rat), new(big.Rat)
	for i := int64(1); i <= 5000; i++ {
		h.Add(h, x.SetFrac64(1, i))
	}
	fmt.Println(h.RatString())
}
