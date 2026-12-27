package main

import (
	"fmt"
	"math/big"
)

func main() {
	f, b := big.NewInt(1), new(big.Int)
	for i := int64(1); i <= 5000; i++ {
		b.SetInt64(i)
		f.Mul(f, b)
	}
	m := big.NewInt(1000000007)
	c := new(big.Int).Rem(f, m)
	m, _ = new(big.Int).SetString("170141183460469231731687303715884105727", 10)
	for i := int64(1); i <= 300000; i++ {
		b.SetInt64(i)
		c.Mul(c, c)
		c.Add(c, b)
		c.Rem(c, m)
	}
	fmt.Println(c, f)
}
