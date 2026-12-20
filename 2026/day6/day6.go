package main

import (
	_ "embed"
	"fmt"
	"slices"
	"strings"
)

//go:embed input.txt
var input string

func main() {
	part1(input)
	part2(input)
}

func part1(input string) {
	adj := make(map[string][]string)
	inputs := strings.SplitSeq(input, "\n")

	for input := range inputs {
		inpSplit := strings.Split(input, "-")
		src := inpSplit[0]
		dests := strings.SplitSeq(inpSplit[1], ",")

		for dest := range dests {
			adj[src] = append(adj[src], dest)
			adj[dest] = append(adj[dest], src)
		}
	}

	for len(adj) != 1 {
		cornors := []string{}
		for src, dest := range adj {
			if len(dest) == 2 {
				cornors = append(cornors, src)
			}
		}
	
		vst := make(map[string]struct{})	
		var dfsEdge func(string)
		dfsEdge = func(src string) {
			for _, dest := range adj[src] {
				if _, exists := vst[dest]; !exists && len(adj[dest]) < 4 {
					vst[dest] = struct{}{}
					dfsEdge(dest)
				}
			}
		}
		dfsEdge(cornors[0])
	
		for src, dests := range adj {
			adj[src] = slices.DeleteFunc(dests, func(val string) bool {
				_, exists := vst[val] 
				return exists
			})
		}
	
		for u, _ := range vst {
			delete(adj, u)
		}
	}

	for key, _ := range adj {
		fmt.Println(key)
	}
}

func part2(input string) {

}
