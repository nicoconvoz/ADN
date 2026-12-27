package main

import (
	"fmt"
	"math/big"
)

func main() {
	k, _ := new(big.Int).SetString("170141183460469231731687303715884105727", 10)
	var s int64
	for i := int64(1); i <= 3000000; i++ {
		s += i
	}
	fmt.Println(k.Mul(k, big.NewInt(s)))
}
