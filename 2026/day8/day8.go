package main

import (
	_ "embed"
	"fmt"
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
	seed := strings.Split(inputs[0], ": ")[1]
	start, _ := strconv.Atoi(strings.Split(inputs[1], ": ")[1])
	length, _ := strconv.Atoi(strings.Split(inputs[2], ": ")[1])

	cur := 1
	for len(seed) < start + length {
		back := []byte(seed[cur-1:cur-1+cur])
		for i := 0; i < len(back) / 2; i++ {
			back[i], back[len(back)-i-1] = back[len(back)-i-1], back[i]
		}
		
		seed += string(back) 
		cur += 1
	}

	fmt.Println(seed[start-1:start-1+length])
}

func part2(input string) {
	inputs := strings.Split(input, "\n")
	seed := strings.Split(inputs[0], ": ")[1]
	start, _ := strconv.Atoi(strings.Split(inputs[1], ": ")[1])
	length, _ := strconv.Atoi(strings.Split(inputs[2], ": ")[1])

	start += 100000000000000
	var ans strings.Builder

	var dfs func(int) string
	dfs = func(i int) string {
		for i > len(seed) {
			cur := len(seed)
			inc := 1

			for cur + inc < i {
				cur += inc
				inc++
			}
	
			offset := (cur + inc) - i
			i = inc + offset
		}
		
		return seed[i-1:i]
	}
	
	for i := range length {
		ans.WriteString(dfs(start + i))
	}

	fmt.Println(ans.String())
}