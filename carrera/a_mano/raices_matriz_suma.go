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
	const scale = 100
	*b = *a
	for k := 0; k < 20; k++ {
		for i := range a {
			for j := range a[i] {
				b[i][j].p += a[i][j].p
				b[i][j].q += a[i][j].q
			}
		}
	}
	show := func(v value) string { return number(v.p, scale) + "+" + number(v.q, scale) + "√2" }
	fmt.Println(show(b[2][3]), show(b[199][199]), show(b[199][0]))
}
