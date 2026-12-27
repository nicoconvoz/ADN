package main

import (
	"fmt"
	"math/big"
)

func main() {
	k, _ := new(big.Int).SetString("170141183460469231731687303715884105727", 10)
	t, p, b := new(big.Int), new(big.Int), new(big.Int)
	for i := int64(1); i <= 3000000; i++ {
		b.SetInt64(i)
		p.Mul(k, b)
		t.Add(t, p)
	}
	fmt.Println(t)
}
