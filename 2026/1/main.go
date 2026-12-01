// https://adventofcode.com/2026/day/1
package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

// byFrequency returns the distinct IDs sorted from most to least common.
func byFrequency(data string) []int {
	counts := map[int]int{}
	for line := range strings.FieldsSeq(data) {
		id, err := strconv.Atoi(line)
		if err != nil {
			panic(err)
		}
		counts[id]++
	}

	ids := make([]int, 0, len(counts))
	for id := range counts {
		ids = append(ids, id)
	}
	sort.Slice(ids, func(i, j int) bool { return counts[ids[i]] > counts[ids[j]] })
	return ids
}

func product(ids []int) int {
	p := 1
	for _, id := range ids {
		p *= id
	}
	return p
}

// space: O(k) for k distinct IDs
// time:  O(n + k log k)
func p1(data string) int {
	return product(byFrequency(data)[:3])
}

// space: O(k) for k distinct IDs
// time:  O(n + k log k)
func p2(data string) int {
	ids := byFrequency(data)
	return product(ids[len(ids)-3:])
}

func main() {
	raw, err := os.ReadFile("input.txt")
	if err != nil {
		panic(err)
	}
	data := string(raw)
	fmt.Printf("1: %d\n", p1(data))
	fmt.Printf("2: %d\n", p2(data))
}
