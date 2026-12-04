// https://adventofcode.com/2026/day/4
package main

import (
	"fmt"
	"os"
	"strings"
)

// minPeriod is the shortest instruction list that reproduces the barcode:
// the smallest p where every known color agrees with the others at the same
// position mod p. '?' matches anything.
func minPeriod(code string) int {
	for p := 1; p < len(code); p++ {
		if fits(code, p) {
			return p
		}
	}
	return max(len(code), 1)
}

// fits reports whether instructions of length p can produce code, tracking
// the color each instruction slot is forced to (0 while still free).
func fits(code string, p int) bool {
	slot := make([]byte, p)
	for i := range len(code) {
		c := code[i]
		if c == '?' {
			continue
		}
		switch s := &slot[i%p]; *s {
		case 0:
			*s = c
		case c:
		default:
			return false
		}
	}
	return true
}

// space: O(1)
// time:  O(n * L^2) for n barcodes of length L
func p1(data string) int {
	total := 0
	for code := range strings.FieldsSeq(data) {
		total += minPeriod(code)
	}
	return total
}

// The whole document is one barcode with stray newlines.
// space: O(n)
// time:  O(n^2) worst case
func p2(data string) int {
	return minPeriod(strings.Join(strings.Fields(data), ""))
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
