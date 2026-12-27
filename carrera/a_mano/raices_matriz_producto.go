package main

import "fmt"

// p/scale + q/scale x root of 2, with the scale already known
type value struct{ p, q int64 }

const n = 200

func number(x, scale int64) string {
	s := fmt.Sprintf("%d.%08d", x/scale, x%scale*(100000000/scale))
	for s[len(s)-1] == '0' {
		s = s[:len(s)-1]
	}
	if s[len(s)-1] == '.' {
		s = s[:len(s)-1]
	}
	return s
}

func main() {
	a, b := new([n][n]value), new([n][n]value)
	for i := range a {
		for j := range a[i] {
			a[i][j] = value{int64(i + 1), 100 * int64(i+j+2)}
		}
	}
	const scale = 100 * 100
	for i := range a {
		for k := range a {
			x := a[i][k]
			for j := range a {
				y := &a[k][j]
				b[i][j].p += x.p*y.p + 2*x.q*y.q
				b[i][j].q += x.p*y.q + x.q*y.p
			}
		}
	}
	show := func(v value) string { return number(v.p, scale) + "+" + number(v.q, scale) + "√2" }
	fmt.Println(show(b[2][3]), show(b[199][199]), show(b[199][0]))
}
