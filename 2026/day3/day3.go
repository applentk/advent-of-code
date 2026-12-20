package main

import (
	"cmp"
	_ "embed"
	"fmt"
	"slices"
	"strings"
)

//go:embed input.txt
var input string

type Coord struct {
	x, y int
} 

func main() {
	// Part 1
	a := strings.Split(input, "\n")
	n := len(a)
	m := len(a[0])
	
	var coords []Coord
	
	for x, rows := range a {
		for y, char := range []byte(rows) {
			if char == '#' {
				coords = append(coords, Coord { x, y })
			}
		}
	}

	ans := 0
	isFound := func(coord Coord) bool {
		_, found := slices.BinarySearchFunc(coords, coord, func (a, b Coord) int {
			return cmp.Or(
				cmp.Compare(a.x, b.x),
				cmp.Compare(a.y, b.y),
			)
		})
		
		return found
	}
	
	for _, coord := range coords {
		for sz := 1; sz + coord.x < n && sz + coord.y < m; sz++ {
			if isFound(Coord{ coord.x + sz, coord.y }) &&
				isFound(Coord{ coord.x, coord.y + sz }) &&
				isFound(Coord{ coord.x + sz, coord.y + sz }) {
					ans += 1
				}
		}
	}

	fmt.Println(ans)

	// Part 2
	ans = 0
	for _, coord := range coords {
		for sz := 1; sz + coord.x < n || sz + coord.y < m; sz++ {
			for xx := 0; xx < sz; xx++ {
				if isFound(Coord{ coord.x + sz - xx, coord.y - xx }) &&
					isFound(Coord{ coord.x + xx, coord.y + sz - xx }) &&
					isFound(Coord{ coord.x + sz, coord.y + sz - xx * 2 }) {
						ans += 1
					}
			}
		}
	}

	fmt.Println(ans)
}