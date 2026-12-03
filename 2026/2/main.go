// https://adventofcode.com/2026/day/2
package main

import (
	"fmt"
	"os"
	"strings"
)

const colors = "roygbv"

func colorIndex(c rune) int {
	i := strings.IndexRune(colors, c)
	if i < 0 {
		panic(fmt.Sprintf("unknown color %q", c))
	}
	return i
}

// dist is how far the robot travels from waypoint color `from` to the next
// waypoint of color `to`. It always moves forward at least one step, so
// landing on the same color means a full lap of 6.
func dist(from, to int) int {
	d := ((to-from)%6 + 6) % 6
	if d == 0 {
		d = 6
	}
	return d
}

// space: O(1)
// time:  O(n)
func p1(data string) int {
	pos, total := 0, 0
	for _, c := range strings.TrimSpace(data) {
		target := colorIndex(c)
		total += dist(pos, target)
		pos = target
	}
	return total
}

// Greedily pick whichever remaining color moves the robot furthest. From
// `pos` that is pos itself (6), then pos-1 (5), pos-2 (4), ... pos+1 (1).
// space: O(1)
// time:  O(n)
func p2(data string) int {
	var counts [6]int
	for _, c := range strings.TrimSpace(data) {
		counts[colorIndex(c)]++
	}

	pos, total := 0, 0
	for {
		next := -1
		for back := range 6 {
			if cand := ((pos-back)%6 + 6) % 6; counts[cand] > 0 {
				next = cand
				break
			}
		}
		if next < 0 {
			return total
		}
		counts[next]--
		total += dist(pos, next)
		pos = next
	}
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
