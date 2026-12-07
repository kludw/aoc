// https://adventofcode.com/2026/day/5
package main

import (
	"fmt"
	"math/big"
	"os"
	"regexp"
	"strings"
)

type button func(v *big.Int) *big.Int

func fromDigits(s string) *big.Int {
	if s == "" {
		return new(big.Int)
	}
	n, ok := new(big.Int).SetString(s, 10)
	if !ok {
		panic(fmt.Sprintf("bad number %q", s))
	}
	return n
}

func parseButtons(data string) []button {
	var buttons []button
	for _, m := range regexp.MustCompile(`\[([^\]]*)\]`).FindAllStringSubmatch(data, -1) {
		label := m[1]
		var b button
		switch {
		case label == "oct":
			b = func(v *big.Int) *big.Int { return fromDigits(v.Text(8)) }
		case label == "bksp":
			b = func(v *big.Int) *big.Int {
				s := v.String()
				return fromDigits(s[:len(s)-1])
			}
		case strings.HasPrefix(label, "*"):
			a := fromDigits(label[1:])
			b = func(v *big.Int) *big.Int { return new(big.Int).Mul(v, a) }
		case strings.HasPrefix(label, "/"):
			a := fromDigits(label[1:])
			b = func(v *big.Int) *big.Int { return new(big.Int).Quo(v, a) }
		case strings.Contains(label, "->"):
			from, to, _ := strings.Cut(label, "->")
			b = func(v *big.Int) *big.Int {
				return fromDigits(strings.ReplaceAll(v.String(), from, to))
			}
		default:
			a := fromDigits(label) // validates it's a number
			b = func(v *big.Int) *big.Int {
				if v.Sign() == 0 {
					return new(big.Int).Set(a)
				}
				return fromDigits(v.String() + label)
			}
		}
		buttons = append(buttons, b)
	}
	return buttons
}

// reachable sums every distinct screen value reachable from 0 in at most
// maxPresses presses (-1 for unlimited). If limit is non-nil, a press that
// would push the value above it does nothing.
func reachable(buttons []button, maxPresses int, limit *big.Int) *big.Int {
	seen := map[string]*big.Int{"0": new(big.Int)}
	frontier := []*big.Int{new(big.Int)}
	for presses := 0; len(frontier) > 0 && presses != maxPresses; presses++ {
		var next []*big.Int
		for _, v := range frontier {
			for _, b := range buttons {
				w := b(v)
				if limit != nil && w.Cmp(limit) > 0 {
					continue
				}
				if k := w.String(); seen[k] == nil {
					seen[k] = w
					next = append(next, w)
				}
			}
		}
		frontier = next
	}

	sum := new(big.Int)
	for _, v := range seen {
		sum.Add(sum, v)
	}
	return sum
}

// space: O(b^3)
// time:  O(b^3) for b buttons
func p1(data string) *big.Int {
	return reachable(parseButtons(data), 3, nil)
}

// The four-digit screen caps the state space at 10^4 values.
// space: O(10^4)
// time:  O(10^4 * b)
func p2(data string) *big.Int {
	return reachable(parseButtons(data), -1, big.NewInt(9999))
}

func main() {
	raw, err := os.ReadFile("input.txt")
	if err != nil {
		panic(err)
	}
	data := string(raw)
	fmt.Printf("1: %s\n", p1(data))
	fmt.Printf("2: %s\n", p2(data))
}
