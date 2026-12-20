package main

import (
	_ "embed"
	"fmt"
	"strings"
)

//go:embed input.txt
var input string

func main() {
	part1(input)
	part2(input)
}

// l, r, u, d
var traceFromDir = map[[4]bool]byte{
	{false, false, true, true}: '|',
	{true, true, false, false}: '-',
	{true, false, false, true}: '7',
	{true, false, true, false}: 'J',
	{false, true, false, true}: 'F',
	{false, true, true, false}: 'L',
}

func candidate(a [][]byte, x, y int) (byte, bool) {
	var l, r, u, d byte = '#', '#', '#', '#'
	if x != 0 {
		u = a[x-1][y]
	}
	if x != len(a)-1 {
		d = a[x+1][y]
	}
	if y != 0 {
		l = a[x][y-1]
	}
	if y != len(a[0])-1 {
		r = a[x][y+1]
	}

	lIn, rIn, uIn, dIn := true, true, true, true
	if l != '-' && l != 'L' && l != 'F' && l != '.' {
		lIn = false
	}
	if r != '-' && r != '7' && r != 'J' && r != '.' {
		rIn = false
	}
	if u != '|' && u != 'F' && u != '7' && u != '.' {
		uIn = false
	}
	if d != '|' && d != 'L' && d != 'J' && d != '.' {
		dIn = false
	}

	if trace, exists := traceFromDir[[4]bool{lIn, rIn, uIn, dIn}]; exists {
		return trace, true
	} else {
		fmt.Println([4]bool{lIn, rIn, uIn, dIn})
	}


	lIn, rIn, uIn, dIn = true, true, true, true
	if l != '-' && l != 'L' && l != 'F' {
		lIn = false
	}
	if r != '-' && r != '7' && r != 'J' {
		rIn = false
	}
	if u != '|' && u != 'F' && u != '7' {
		uIn = false
	}
	if d != '|' && d != 'L' && d != 'J' {
		dIn = false
	}

	if trace, exists := traceFromDir[[4]bool{lIn, rIn, uIn, dIn}]; exists {
		return trace, true
	}  else {
		fmt.Println([4]bool{lIn, rIn, uIn, dIn})
	}
	
	return '#', false
}

func deduce(a [][]byte) {
	n := len(a)
	m := len(a[0])

	hasCand := true
	for hasCand {
		hasCand = false
		for i := range n {
			for j := range m {
				if a[i][j] != '.' {
					continue
				}
				cand, ok := candidate(a, i, j)
				if ok {
					a[i][j] = cand
					hasCand = true
				}
			} 
		}
	}
}

var baseSec = map[byte]int{
	'|': 2,
	'-': 3,
	'F': 5,
	'7': 7,
	'L': 11,
	'J': 13,
}

func calc(a [][]byte) int {
	sum := 0
	for i := range len(a) {
		for j := range len(a[i]) {
			sum += baseSec[a[i][j]] * (1 + i + j * 1000) 
		}
	}

	return sum
}

func part1(input string) {
	inputs := strings.Split(input, "\n")
	a := make([][]byte, len(inputs))
	for i, s := range inputs {
		a[i] = []byte(s)
	}

	deduce(a)	
	fmt.Println(calc(a))
}

var (
	dx = []int{0, 0, 1, -1}
	dy = []int{1, -1, 0, 0}
)

func fullTrace(x, y int, dir byte, a [][]byte, vst map[[2]int]struct{}) {
	
}

func part2(input string) {
	inputs := strings.Split(input, "\n")
	a := make([][]byte, len(inputs))
	for i, s := range inputs {
		a[i] = []byte(s)
	}

	deduce(a)
	fullTrace(0, 0, a, map[[2]int]struct{}{})
	fmt.Println(calc(a))
}