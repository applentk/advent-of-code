package main

import (
	_ "embed"
	"fmt"
	"strings"
)

//go:embed input.txt
var input string

func calc(line string) int {
	ans := 0
	
	var pos []int
	for i, char := range []byte(line) {
		if char != '?' {
			pos = append(pos, i)
		}
	}

	for i := 1; i <= len(line); i++ {
		set := make(map[int]byte)
		isOk := true
		
		for _, p := range pos {
			if x, exists := set[p % i]; exists && x != line[p] {
				isOk = false
			} else {
				set[p % i] = line[p]
			}
		}

		if isOk {
			ans += i
			break
		}
	}

	return ans
}

func main() {
	// Part 1
	a := strings.Split(input, "\n")
	ans := 0
	for _, line := range a {
		ans += calc(line)
	}
	fmt.Println(ans)
	
	// Part 2
	b := strings.Join(a, "")
	ans = calc(b)
  	fmt.Println(ans)
}