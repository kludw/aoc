// https://adventofcode.com/2026/day/6
package main

import (
	"fmt"
	"math/big"
	"os"
	"strings"
)

func parse(data string) map[string]map[string]bool {
	adj := map[string]map[string]bool{}
	link := func(a, b string) {
		if adj[a] == nil {
			adj[a] = map[string]bool{}
		}
		adj[a][b] = true
	}
	for line := range strings.FieldsSeq(data) {
		id, rest, ok := strings.Cut(line, "-")
		if !ok {
			panic(fmt.Sprintf("bad line %q", line))
		}
		if adj[id] == nil {
			adj[id] = map[string]bool{}
		}
		for other := range strings.SplitSeq(rest, ",") {
			link(id, other)
			link(other, id)
		}
	}
	return adj
}

// Peel the grid one ring at a time: in a square grid the outer ring is
// exactly the set of lights with fewer than 4 connections, and removing it
// leaves a smaller square grid. The last light standing is the middle.
// space: O(V + E)
// time:  O(V + E)
func p1(data string) string {
	adj := parse(data)
	for len(adj) > 1 {
		var ring []string
		for id, ns := range adj {
			if len(ns) < 4 {
				ring = append(ring, id)
			}
		}
		if len(ring) == len(adj) {
			panic("grid has no single middle light (even side length?)")
		}
		for _, id := range ring {
			for n := range adj[id] {
				delete(adj[n], id)
			}
			delete(adj, id)
		}
	}
	for id := range adj {
		return id
	}
	panic("empty grid")
}

type pt struct{ x, y int }

// layout assigns grid coordinates to every light: a corner goes at 0,0, row 0
// follows one edge of the grid, and each later row is the set of unplaced
// neighbors of the row above (exactly one per light).
func layout(adj map[string]map[string]bool) map[string]pt {
	var corner string
	for id, ns := range adj {
		if len(ns) == 2 {
			corner = id
			break
		}
	}
	if corner == "" {
		panic("no corner light")
	}

	pos := map[string]pt{corner: {0, 0}}
	row := []string{corner}
	// Walk the edge: from the corner, keep stepping to an unplaced boundary
	// (fewer than 4 connections) neighbor until reaching the next corner.
	for cur := corner; ; {
		next := ""
		for n := range adj[cur] {
			if _, done := pos[n]; !done && len(adj[n]) < 4 {
				next = n
				break
			}
		}
		if next == "" {
			break
		}
		pos[next] = pt{len(row), 0}
		row = append(row, next)
		if len(adj[next]) == 2 {
			break
		}
		cur = next
	}

	for y := 1; len(pos) < len(adj); y++ {
		below := make([]string, len(row))
		for x, id := range row {
			for n := range adj[id] {
				if _, done := pos[n]; !done {
					below[x] = n
					pos[n] = pt{x, y}
					break
				}
			}
			if below[x] == "" {
				panic(fmt.Sprintf("no light below %s", id))
			}
		}
		row = below
	}
	return pos
}

// The 8 rotations/reflections of the plane, as 2x2 integer matrices.
var orientations = [8][4]int{
	{1, 0, 0, 1}, {0, -1, 1, 0}, {-1, 0, 0, -1}, {0, 1, -1, 0},
	{-1, 0, 0, 1}, {0, 1, 1, 0}, {1, 0, 0, -1}, {0, -1, -1, 0},
}

func apply(m [4]int, p pt) pt { return pt{m[0]*p.x + m[1]*p.y, m[2]*p.x + m[3]*p.y} }

func sub(a, b pt) pt { return pt{a.x - b.x, a.y - b.y} }

// scaleFor returns s such that s*from == to (s > 0), or nil if none exists.
func scaleFor(from, to []int) *big.Rat {
	var s *big.Rat
	for i := range from {
		if from[i] == 0 {
			if to[i] != 0 {
				return nil
			}
			continue
		}
		r := big.NewRat(int64(to[i]), int64(from[i]))
		if s == nil {
			s = r
		} else if s.Cmp(r) != 0 {
			return nil
		}
	}
	if s == nil || s.Sign() <= 0 {
		return nil
	}
	return s
}

// place orients the grid so lights 1, 2, 3 land on the given targets (with
// uniform spacing between neighbors), then returns where light id ends up.
func place(data string, targets map[string]pt, id string) pt {
	pos := layout(parse(data))
	p1, p2, p3, q := pos["1"], pos["2"], pos["3"], pos[id]
	t1, t2, t3 := targets["1"], targets["2"], targets["3"]

	var answers []pt
	for _, m := range orientations {
		u, v := apply(m, sub(p2, p1)), apply(m, sub(p3, p1))
		U, V := sub(t2, t1), sub(t3, t1)
		s := scaleFor([]int{u.x, u.y, v.x, v.y}, []int{U.x, U.y, V.x, V.y})
		if s == nil {
			continue
		}
		w := apply(m, sub(q, p1))
		x := new(big.Rat).Mul(s, big.NewRat(int64(w.x), 1))
		y := new(big.Rat).Mul(s, big.NewRat(int64(w.y), 1))
		if !x.IsInt() || !y.IsInt() {
			continue
		}
		answers = append(answers, pt{t1.x + int(x.Num().Int64()), t1.y + int(y.Num().Int64())})
	}
	if len(answers) == 0 {
		panic("no orientation fits lights 1, 2 and 3")
	}
	for _, a := range answers[1:] {
		if a != answers[0] {
			panic(fmt.Sprintf("ambiguous orientation: %v", answers))
		}
	}
	return answers[0]
}

// space: O(V + E)
// time:  O(V + E)
func p2(data string) string {
	p := place(data, map[string]pt{"1": {47, 30}, "2": {29, 59}, "3": {56, 35}}, "2026")
	return fmt.Sprintf("%d,%d", p.x, p.y)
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
