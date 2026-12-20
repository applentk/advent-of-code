package main

import (
	_ "embed"
	"fmt"
	"regexp"
	"strconv"
	"strings"
)

//go:embed input.txt
var input string

func main() {
	part1(input)
	part2(input)
}

func part1(input string) {
	inputs := strings.Split(input, "\n")
	adj := map[string]string{}

	for _, input := range inputs {
		tok := strings.Split(input, " is ")
		adj[tok[0]] = tok[1] 
	}

	var dfs func(string) (int, int)
	dfs = func(src string) (int, int) {
		means := adj[src]
		if strings.Contains(means, "at") {
			nums := regexp.MustCompile(`\d+`).FindAllString(means, -1)
			x, _ := strconv.Atoi(nums[0])
			y, _ := strconv.Atoi(nums[1])

			return x, y
		} else if strings.Contains(means, "from") {
			nums := regexp.MustCompile(`[+-]\d+`).FindAllString(means, -1)
			from := regexp.MustCompile(`from (.+)`).FindStringSubmatch(means)[1]

			dx, _ := strconv.Atoi(nums[0])
			dy, _ := strconv.Atoi(nums[1])
			
			x, y := dfs(from)
			
			return x + dx, y + dy
		} 

		from := regexp.MustCompile(`(\w+) and (\w+)`).FindStringSubmatch(means)[1:]
		ax, ay := dfs(from[0])
		bx, by := dfs(from[1])

		return (ax + bx) / 2, (ay + by) / 2
	}

	x, y := dfs("SHOVEL")
	fmt.Printf("%d,%d\n", x, y)
}

func part2(input string) {
	inputs := strings.Split(input, "\n")
	adj := map[string]string{}

	for _, input := range inputs {
		tok := strings.Split(input, " is ")
		adj[tok[0]] = tok[1] 
	}

	save := map[string][2]int{}
	
	var dfs func(string) (int, int)
	dfs = func(src string) (int, int) {
		if _, exists := save[src]; exists {
			return save[src][0], save[src][1]
		}

		means := adj[src]

		if strings.Contains(means, "at") {
			nums := regexp.MustCompile(`\d+`).FindAllString(means, -1)
			x, _ := strconv.Atoi(nums[0])
			y, _ := strconv.Atoi(nums[1])
			
			save[src] = [2]int{x, y}
			
			return x, y
		} else if strings.Contains(means, "from") {
			nums := regexp.MustCompile(`[+-]\d+`).FindAllString(means, -1)
			from := regexp.MustCompile(`from (.+)`).FindStringSubmatch(means)[1]

			dx, _ := strconv.Atoi(nums[0])
			dy, _ := strconv.Atoi(nums[1])

			x, y := dfs(from)
			save[src] = [2]int{x + dx, y + dy}
			return x + dx, y + dy
		} 

		from := regexp.MustCompile(`(\w+) and (\w+)`).FindStringSubmatch(means)[1:]
		ax, ay := dfs(from[0])
		bx, by := dfs(from[1])

		save[src] = [2]int{(ax + bx) / 2, (ay + by) / 2}
		return (ax + bx) / 2, (ay + by) / 2
	}

	dfs("SHOVEL")
	
}
