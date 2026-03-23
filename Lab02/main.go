package main

import (
	"fmt"
	"time"
)

const MAX = 1000

var A [MAX][MAX]float64
var x [MAX]float64
var y [MAX]float64

func libro1() {
	for i := 0; i < MAX; i++ {
		for j := 0; j < MAX; j++ {
			y[i] += A[i][j] * x[j]
		}
	}
}

func libro2() {
	for j := 0; j < MAX; j++ {
		for i := 0; i < MAX; i++ {
			y[i] += A[i][j] * x[j]
		}
	}
}

func multi_nor(A, B, C [][]int, n int) {
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			for k := 0; k < n; k++ {
				C[i][j] += A[i][k] * B[k][j]
			}
		}
	}
}

func multi_bloques(A, B, C [][]int, n, tamanoBloque int) {
	for i := 0; i < n; i++ {
		for j := 0; j < n; j++ {
			C[i][j] = 0
		}
	}

	for i := 0; i < n; i += tamanoBloque {
		for j := 0; j < n; j += tamanoBloque {
			for k := 0; k < n; k += tamanoBloque {
				for ii := i; ii < min(i+tamanoBloque, n); ii++ {
					for jj := j; jj < min(j+tamanoBloque, n); jj++ {
						for kk := k; kk < min(k+tamanoBloque, n); kk++ {
							C[ii][jj] += A[ii][kk] * B[kk][jj]
						}
					}
				}
			}
		}
	}
}

func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}

func main() {
	for i := 0; i < MAX; i++ {
		x[i] = 1.0
		y[i] = 0.0
		for j := 0; j < MAX; j++ {
			A[i][j] = 1.0
		}
	}

	/*
		start1 := time.Now()
		libro1()
		elapsed1 := time.Since(start1)
		fmt.Printf("libro1 por filas:    %f s\n", elapsed1.Seconds())
	*/

	// for i := 0; i < MAX; i++ { y[i] = 0.0 }

	start2 := time.Now()
	libro2()
	elapsed2 := time.Since(start2)
	fmt.Printf("libro2 por columnas: %f s\n\n", elapsed2.Seconds())

	/*
		n := 256
		tamanoBloque := 64

		MatA := make([][]int, n)
		MatB := make([][]int, n)
		MatC_nor := make([][]int, n)
		MatC_bloq := make([][]int, n)

		for i := 0; i < n; i++ {
			MatA[i] = make([]int, n)
			MatB[i] = make([]int, n)
			MatC_nor[i] = make([]int, n)
			MatC_bloq[i] = make([]int, n)
			for j := 0; j < n; j++ {
				MatA[i][j] = 1
				MatB[i][j] = 1
			}
		}
	*/

	/*
		start3 := time.Now()
		multi_nor(MatA, MatB, MatC_nor, n)
		elapsed3 := time.Since(start3)
		fmt.Printf("multi_nor:              %f s\n", elapsed3.Seconds())
	*/

	/*
		start4 := time.Now()
		multi_bloques(MatA, MatB, MatC_bloq, n, tamanoBloque)
		elapsed4 := time.Since(start4)
		fmt.Printf("multi_bloques:   %f s\n", elapsed4.Seconds())
	*/
}
