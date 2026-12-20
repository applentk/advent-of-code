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
	bracketRe := regexp.MustCompile(`[\[|\]]`)
	inputs := strings.Split(bracketRe.ReplaceAllLiteralString(input, ""), " ")

	sumSet := map[int]struct{}{}

	eval := func(values []string) int {
		x := "0"

		for _, value := range values {
			newX := x
			if value == "oct" {
				y, _ := strconv.Atoi(x)
				newX = fmt.Sprintf("%o", y)
			} else if value == "bksp" {
				if len(x) == 1 {
					newX = "0"
				} else {
					y := []byte(x)
					newX = string(y[:len(y)-1])
				}
			} else if strings.Contains(value, "->") {
				y := []byte(x)
				for i := range y {
					if y[i] == value[0] {
						y[i] = value[3]
					}
				}
				newX = string(y)
			} else if strings.Contains(value, "*") {
				y, _ := strconv.Atoi(x)
				z, _ := strconv.Atoi(string(value[1]))
				newX = strconv.Itoa(y * z)
			} else if strings.Contains(value, "/") {
				y, _ := strconv.Atoi(x)
				z, _ := strconv.Atoi(string(value[1]))
				newX = strconv.Itoa(y / z)
			} else {
				if x == "0" {
					newX = value
				} else {
					newX += value
				}
			}

			x = newX
		}

		ans, _ := strconv.Atoi(x)
		return ans
	}
		
	var dfs func (int, []string)
	dfs = func (n int, values []string) {
		if n == -1 {
			return
		}

		evaled := eval(values)
		sumSet[evaled] = struct{}{}

		for _, token := range inputs {
			newValues := values
			newValues = append(newValues, token)
			dfs(n-1, newValues)
		}
	}

	dfs(3, []string{})

	ans := 0
	for key := range sumSet {
		ans += key
	}
	fmt.Println(ans)
} 

func part2(input string) {
	bracketRe := regexp.MustCompile(`[\[|\]]`)
	inputs := strings.Split(bracketRe.ReplaceAllLiteralString(input, ""), " ")

	sumSet := map[int]struct{}{}

	eval := func(values []string) int {
		x := "0"

		for _, value := range values {
			newX := x
			if value == "oct" {
				y, _ := strconv.Atoi(x)
				newX = fmt.Sprintf("%o", y)
			} else if value == "bksp" {
				if len(x) == 1 {
					newX = "0"
				} else {
					y := []byte(x)
					newX = string(y[:len(y)-1])
				}
			} else if strings.Contains(value, "->") {
				y := []byte(x)
				for i := range y {
					if y[i] == value[0] {
						y[i] = value[3]
					}
				}
				newX = string(y)
			} else if strings.Contains(value, "*") {
				y, _ := strconv.Atoi(x)
				z, _ := strconv.Atoi(string(value[1]))
				newX = strconv.Itoa(y * z)
			} else if strings.Contains(value, "/") {
				y, _ := strconv.Atoi(x)
				z, _ := strconv.Atoi(string(value[1]))
				newX = strconv.Itoa(y / z)
			} else {
				if x == "0" {
					newX = value
				} else {
					newX += value
				}
			}

			if len(newX) > 4 {
				break
			}
			x = newX
		}

		ans, _ := strconv.Atoi(x)
		return ans
	}
		
	var dfs func (int, []string)
	dfs = func (n int, values []string) {
		if n == -1 {
			return
		}

		evaled := eval(values)
		if _, ok := sumSet[evaled]; ok {
			return
		}
		sumSet[evaled] = struct{}{}

		for _, token := range inputs {
			newValues := values
			newValues = append(newValues, token)
			dfs(n-1, newValues)
		}
	}

	dfs(5000, []string{})

	ans := 0
	for key := range sumSet {
		ans += key
	}
	fmt.Println(ans)
}