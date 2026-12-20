package main

import (
	"cmp"
	_ "embed"
	"fmt"
	"maps"
	"slices"
	"strconv"
	"strings"
)

//go:embed input.txt
var input string

func main() {
	// Part 1
	a := strings.Split(input, "\n")
	count := make(map[string]int)

	for _, x := range a {
		count[x] += 1
	}

	sortedKeys := slices.SortedFunc(maps.Keys(count), func(a, b string) int {
		return cmp.Compare(count[b], count[a])
	})
	
	ans := 1
	for _, k := range sortedKeys[0:3] {
		x, _ := strconv.Atoi(k)
		ans *= x
	}

	fmt.Println(ans)

	// Part 2
	ans = 1
	for _, k := range sortedKeys[len(sortedKeys)-3:] {
		x, _ := strconv.Atoi(k)
		ans *= x
	}

	fmt.Println(ans)
} 