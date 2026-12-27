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
	n := 200
	a, b := matrix(n), matrix(n)
	for i := 1; i <= n; i++ {
		for j := 1; j <= n; j++ {
			a[i-1][j-1] = int64(i + j)
			b[i-1][j-1] = int64(i - j*2)
		}
	}
	for k := 0; k < 20; k++ {
		for i := 0; i < n; i++ {
			for j := 0; j < n; j++ {
				a[i][j] += b[i][j]
			}
		}
	}
	var t int64
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			t += a[i][j] * int64(i+1)
		}
	}
	fmt.Println(t)
}
