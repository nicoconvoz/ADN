package main

import (
	"fmt"
	"math/big"
)

// p + q x root of 2, exact
type value struct{ p, q big.Rat }

var two = big.NewRat(2, 1)

func (z *value) add(x, y *value) { z.p.Add(&x.p, &y.p); z.q.Add(&x.q, &y.q) }

func (z *value) addProduct(x, y *value, t *big.Rat) {
	z.p.Add(&z.p, t.Mul(&x.p, &y.p))
	z.p.Add(&z.p, t.Mul(t.Mul(&x.q, &y.q), two))
	z.q.Add(&z.q, t.Mul(&x.p, &y.q))
	z.q.Add(&z.q, t.Mul(&x.q, &y.p))
}

func number(r *big.Rat) string {
	if r.IsInt() {
		return r.Num().String()
	}
	s := r.FloatString(8)
	for s[len(s)-1] == '0' {
		s = s[:len(s)-1]
	}
	return s
}

func (z *value) String() string { return number(&z.p) + "+" + number(&z.q) + "√2" }

const n = 200

func main() {
	a, b := new([n][n]value), new([n][n]value)
	for i := range a {
		for j := range a[i] {
			a[i][j].p.SetFrac64(int64(i+1), 100)
			a[i][j].q.SetInt64(int64(i + j + 2))
		}
	}
	for i := range a {
		for j := range a[i] {
			b[i][j].p.Set(&a[i][j].p)
			b[i][j].q.Set(&a[i][j].q)
		}
	}
	for k := 0; k < 20; k++ {
		for i := range a {
			for j := range a[i] {
				b[i][j].add(&b[i][j], &a[i][j])
			}
		}
	}
	fmt.Println(&b[2][3], &b[199][199], &b[199][0])
}
