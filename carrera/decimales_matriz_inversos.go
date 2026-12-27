package main

import (
	"fmt"
	"math/big"
)

func matrix(n int) [][]*big.Rat {
	m := make([][]*big.Rat, n)
	for i := range m {
		m[i] = make([]*big.Rat, n)
		for j := range m[i] {
			m[i][j] = new(big.Rat)
		}
	}
	return m
}

func main() {
	n := 40
	a, c := matrix(n), matrix(n)
	for i := 1; i <= n; i++ {
		for j := 1; j <= n; j++ {
			a[i-1][j-1].SetFrac64(1, int64(i+j-1))
		}
	}
	q := new(big.Rat)
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			s := c[i][j]
			for k := 0; k < n; k++ {
				s.Add(s, q.Mul(a[i][k], a[k][j]))
			}
		}
	}
	t, x, p := new(big.Rat), new(big.Rat), new(big.Rat)
	for i := 0; i < n; i++ {
		x.SetInt64(int64(i + 1))
		for j := 0; j < n; j++ {
			t.Add(t, p.Mul(c[i][j], x))
		}
	}
	t.Mul(t, x.SetInt64(1000000000000))
	fmt.Println(new(big.Int).Quo(t.Num(), t.Denom()))
}
