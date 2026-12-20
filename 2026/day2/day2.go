package main

import (
	"cmp"
	_ "embed"
	"fmt"
	"slices"
)

//go:embed input.txt
var input string

func main() {
	// Part 1
	dist := map[byte]int {
		'r': 1,
		'o': 2,
		'y': 3,
		'g': 4,
		'b': 5,
		'v': 6,
	}

	path := "roygbv"
	cur := 0
	ans := 0
	
	for _, x := range input {
		src := dist[path[cur]]
		dest := dist[byte(x)]
		
		if src >= dest {
			dest += 6
		}
		
		ans += dest - src
		cur += (dest - src)
		cur %= len(path)
	}

	fmt.Println(ans)
	
	// Part 2
	cur = 0
	ans = 0

	sortedDist := map[byte]int {
		'r': 1,
		'o': 6,
		'y': 5,
		'g': 4,
		'b': 3,
		'v': 2,
	}

	inputs := []byte(input)
	slices.SortFunc(inputs, func (a, b byte) int {
		return cmp.Compare(sortedDist[a], sortedDist[b])
	})
	input = string(inputs)
	
	for _, x := range input {
		src := dist[path[cur]]
		dest := dist[byte(x)]
		
		if src >= dest {
			dest += 6
		}
		
		ans += dest - src
		cur += (dest - src)
		cur %= len(path)
	}
	
	fmt.Println(ans)
} 