// https://adventofcode.com/2026/day/3
package main

import (
	"fmt"
	"os"
	"strings"
)

// For every pair of trees on the same row, the gap between them fixes the
// square's side length s, so only one other row (s below) needs checking.
// space: O(1) beyond the grid
// time:  O(h * w^2)
func p1(data string) int {
	grid := strings.Fields(data)
	tree := func(y, x int) bool {
		return y < len(grid) && x < len(grid[y]) && grid[y][x] == '#'
	}

	count := 0
	for y, row := range grid {
		for x1 := range len(row) {
			if row[x1] != '#' {
				continue
			}
			for x2 := x1 + 1; x2 < len(row); x2++ {
				if row[x2] != '#' {
					continue
				}
				s := x2 - x1
				if tree(y+s, x1) && tree(y+s, x2) {
					count++
				}
			}
		}
	}
	return count
}

// Each ordered pair of trees (a, b) is a candidate side; rotating a->b by 90°
// gives the other two corners. Every square is found once per side going
// around it in the same direction, so it is counted 4 times.
// space: O(t) for t trees
// time:  O(t^2)
func p2(data string) int {
	grid := strings.Fields(data)
	tree := func(y, x int) bool {
		return y >= 0 && y < len(grid) && x >= 0 && x < len(grid[y]) && grid[y][x] == '#'
	}

	type pt struct{ y, x int }
	var trees []pt
	for y, row := range grid {
		for x := range len(row) {
			if row[x] == '#' {
				trees = append(trees, pt{y, x})
			}
		}
	}

	count := 0
	for i, a := range trees {
		for j, b := range trees {
			if i == j {
				continue
			}
			dy, dx := b.y-a.y, b.x-a.x
			if tree(b.y+dx, b.x-dy) && tree(a.y+dx, a.x-dy) {
				count++
			}
		}
	}
	return count / 4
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
