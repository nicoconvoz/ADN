package main

import "fmt"

func matrix(n int) [][]int64 {
	m := make([][]int64, n)
	for i := range m {
		m[i] = make([]int64, n)
	}
	return m
}

func main() {
	n := 400
	a, b, c := matrix(n), matrix(n), matrix(n)
	for i := 1; i <= n; i++ {
		for j := 1; j <= n; j++ {
			a[i-1][j-1] = int64((i*7+j*3)%1000 - 500)
			b[i-1][j-1] = int64((i*5+j*11)%1000 - 500)
		}
	}
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			var s int64
			for k := 0; k < n; k++ {
				s += a[i][k] * b[k][j]
			}
			c[i][j] = s
		}
	}
	var t int64
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			t += c[i][j] * int64(i+1)
		}
	}
	fmt.Println(t)
}
