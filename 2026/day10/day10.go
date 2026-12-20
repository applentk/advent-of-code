package main

import (
	_ "embed"
	"fmt"
	"math"
	"strings"
)

//go:embed input.txt
var input string

func main() {
	part1(input)
	part2(input)
}

func traverseGoal(n, m, x, y int, region []string) int {
	vst := map[[2]int]struct{}{}

	dx := [4]int{0, 0, 1, -1}
	dy := [4]int{1, -1, 0, 0}
	
	var dfs func(x, y int) int
	dfs = func(x, y int) int {
		if region[x][y] == 'S' {
			return 0
		}
		
		if _, ok := vst[[2]int{x, y}]; ok {
			return math.MaxInt16
		}

		vst[[2]int{x, y}] = struct{}{}

		sum := math.MaxInt16
		for i := range 4 {
			xx, yy := x + dx[i], y + dy[i]
			
			if xx < 0 || xx > n-1 || yy < 0 || yy > m-1 {
				continue
			}

			if region[x][y] == '#' {
				continue
			}
			
			sum = min(sum, dfs(xx, yy))
		}

		return sum + 1
	}

	return dfs(x, y)
}

func traverseRegion(region []string) int {
	x := 0
	for i := range len(region) {
		for j := range len(region[i]) {
			if region[i][j] == '@' {
				x += traverseGoal(len(region), len(region[i]), i, j, region)
			}
		}
	}
	return x
}

func part1(input string) {
	inputs := strings.Split(input, "\n\n")
	ans := 1

	for _, input := range inputs {
		region := strings.Split(input, "\n")
		ans *= traverseRegion(region)
	}

	fmt.Println(ans)
}

func part2(input string) {
	
}