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
	n := 1000
	a, b := matrix(n), matrix(n)
	for i := 1; i <= n; i++ {
		for j := 1; j <= n; j++ {
			a[i-1][j-1] = int64(i + j)
			b[i-1][j-1] = int64(i - j*2)
		}
	}
	for k := 0; k < 100; k++ {
		for i := 0; i < n; i++ {
			row, from := a[i], b[i][:len(a[i])]
			for j := range row {
				row[j] += from[j]
			}
		}
	}
	fmt.Println(a[0][0], a[999][0], a[0][999], a[776][332])
}
