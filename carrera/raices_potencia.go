package main

import (
	"fmt"
	"math/big"
)

// p + q times the root of 2, multiplied by itself: whoever wrote it knew which root there would be.
func main() {
	p, q, s := big.NewInt(1), big.NewInt(1), new(big.Int)
	for i := 1; i <= 16; i++ {
		s.Mul(q, q)
		q.Mul(q, p)
		q.Lsh(q, 1)
		p.Mul(p, p)
		p.Add(p, s.Lsh(s, 1))
	}
	fmt.Printf("%s+%s√2\n", p, q)
}
