package main

import (
	"fmt"
	"math/big"
)

func main() {
	n := new(big.Int).Exp(big.NewInt(10), big.NewInt(20000), nil)
	s := n.Sqrt(n.Lsh(n, 1)).String()
	fmt.Printf("%s.%s\n", s[:1], s[1:])
}
