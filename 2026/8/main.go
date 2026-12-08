// https://adventofcode.com/2026/day/8
package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

type params struct {
	seed          string
	start, length uint64 // start is 1-based
}

func parse(data string) params {
	var p params
	for line := range strings.Lines(data) {
		key, val, ok := strings.Cut(strings.TrimSpace(line), ":")
		if !ok {
			continue
		}
		val = strings.TrimSpace(val)
		switch strings.ToLower(strings.TrimSpace(key)) {
		case "seed":
			p.seed = val
		case "password start":
			p.start = mustUint(val)
		case "password length":
			p.length = mustUint(val)
		}
	}
	if p.seed == "" || p.start == 0 || p.length == 0 {
		panic("missing seed, password start or password length")
	}
	return p
}

func mustUint(s string) uint64 {
	n, err := strconv.ParseUint(s, 10, 64)
	if err != nil {
		panic(err)
	}
	return n
}

// letterAt finds the letter at 1-based position pos without building the
// string. After step N the string has L(N) = len(seed) + N(N+1)/2 letters;
// step N appends positions N..2N-1 in reverse, so the i-th letter it adds
// (i from 0) is a copy of position 2N-1-i. Follow copies back to the seed.
func letterAt(seed string, pos uint64) byte {
	l0 := uint64(len(seed))
	lenAfter := func(n uint64) uint64 { return l0 + n*(n+1)/2 }
	for pos > l0 {
		// Smallest step N whose output reaches pos.
		n := uint64(sort.Search(1<<32, func(k int) bool { return lenAfter(uint64(k)) >= pos }))
		before := lenAfter(n - 1)
		i := pos - before - 1
		src := 2*n - 1 - i
		if src > before {
			panic(fmt.Sprintf("step %d copies position %d before it exists", n, src))
		}
		pos = src
	}
	return seed[pos-1]
}

// space: O(k) for a k-letter password
// time:  O(k * log(start)) — each trace-back shrinks pos to about its square root
func p1(data string) string {
	return password(parse(data))
}

// Same password, but the start is shifted by 10^14 — still fine, since the
// trace-back never builds the string.
// space: O(k)
// time:  O(k * log(start))
func p2(data string) string {
	p := parse(data)
	p.start += 100_000_000_000_000
	return password(p)
}

func password(p params) string {
	out := make([]byte, p.length)
	for i := range out {
		out[i] = letterAt(p.seed, p.start+uint64(i))
	}
	return string(out)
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
