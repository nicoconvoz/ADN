package main

import (
	"fmt"
	"math/big"
)

// The three roots with 128 bits: enough for these numbers, and whoever wrote it knew that they are never equal.
func main() {
	a, b, c := new(big.Float).SetPrec(128), new(big.Float).SetPrec(128), new(big.Float).SetPrec(128)
	times := 0
	for i := int64(1); i <= 300000; i++ {
		a.Sqrt(a.SetInt64(i))
		b.Sqrt(b.SetInt64(i + 2))
		c.Sqrt(c.SetInt64(i + 1))
		if a.Add(a, b).Cmp(c.Add(c, c)) > 0 {
			times++
		}
	}
	fmt.Println(times)
}
