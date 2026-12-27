package main

import (
	"fmt"
	"math/big"
)

// The first turn and the last one, by half of the turns.
func main() {
	k, _ := new(big.Int).SetString("170141183460469231731687303715884105727", 10)
	n := big.NewInt(3000000)
	t := new(big.Int).Mul(k, n)
	t.Add(t, k)
	t.Mul(t, n)
	fmt.Println(t.Rsh(t, 1))
}
