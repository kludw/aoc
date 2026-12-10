// https://adventofcode.com/2026/day/10
package main

import (
	"container/heap"
	"fmt"
	"math/big"
	"os"
	"slices"
	"strings"
)

const inf = 1 << 30

type region struct {
	w      int
	open   []bool // path or shelter
	robots []int
	shelts []int
	dist   [][]int // dist[s][cell]: steps from shelter s ignoring robots
}

func parseRegion(block string) *region {
	lines := strings.Fields(block)
	r := &region{w: len(lines[0])}
	for y, line := range lines {
		if len(line) != r.w {
			panic("ragged region")
		}
		for x := range len(line) {
			c := y*r.w + x
			r.open = append(r.open, line[x] != '#')
			switch line[x] {
			case '@':
				r.robots = append(r.robots, c)
			case 'S':
				r.shelts = append(r.shelts, c)
			}
		}
	}
	if len(r.shelts) < len(r.robots) {
		panic("fewer shelters than robots")
	}
	for _, s := range r.shelts {
		r.dist = append(r.dist, r.bfs(s))
	}
	return r
}

func (r *region) neighbors(c int) []int {
	var out []int
	x := c % r.w
	for _, n := range []int{c - r.w, c + r.w, c - 1, c + 1} {
		if n < 0 || n >= len(r.open) || !r.open[n] {
			continue
		}
		if (n == c-1 && x == 0) || (n == c+1 && x == r.w-1) {
			continue
		}
		out = append(out, n)
	}
	return out
}

func (r *region) bfs(src int) []int {
	d := make([]int, len(r.open))
	for i := range d {
		d[i] = inf
	}
	d[src] = 0
	q := []int{src}
	for len(q) > 0 {
		c := q[0]
		q = q[1:]
		for _, n := range r.neighbors(c) {
			if d[n] == inf {
				d[n] = d[c] + 1
				q = append(q, n)
			}
		}
	}
	return d
}

// matching is the cheapest assignment of robots to distinct shelters using
// solo shortest paths (bitmask DP over shelters). It ignores robots blocking
// each other, so it is a lower bound on the true answer, and one move changes
// it by at most 1 — a consistent A* heuristic.
func (r *region) matching(pos []int) int {
	s := len(r.shelts)
	dp := map[int]int{0: 0}
	for _, p := range pos {
		next := map[int]int{}
		for mask, cost := range dp {
			for j := range s {
				if mask&(1<<j) != 0 || r.dist[j][p] >= inf {
					continue
				}
				m, c := mask|1<<j, cost+r.dist[j][p]
				if old, ok := next[m]; !ok || c < old {
					next[m] = c
				}
			}
		}
		dp = next
	}
	best := inf
	for _, c := range dp {
		best = min(best, c)
	}
	return best
}

type node struct {
	pos  []int
	g, f int
}
type pq []node

func (q pq) Len() int           { return len(q) }
func (q pq) Less(i, j int) bool { return q[i].f < q[j].f || (q[i].f == q[j].f && q[i].g > q[j].g) }
func (q pq) Swap(i, j int)      { q[i], q[j] = q[j], q[i] }
func (q *pq) Push(x any)        { *q = append(*q, x.(node)) }
func (q *pq) Pop() any          { o := *q; n := o[len(o)-1]; *q = o[:len(o)-1]; return n }
func key(pos []int) string      { return fmt.Sprint(pos) }

// solve is A* over joint robot positions: each move shifts one robot one step
// onto a free open tile. Robots are interchangeable, so positions are sorted.
func (r *region) solve() int {
	isShelter := map[int]bool{}
	for _, s := range r.shelts {
		isShelter[s] = true
	}
	start := slices.Sorted(slices.Values(r.robots))
	best := map[string]int{key(start): 0}
	q := &pq{{start, 0, r.matching(start)}}
	for q.Len() > 0 {
		cur := heap.Pop(q).(node)
		if cur.g > best[key(cur.pos)] {
			continue
		}
		done := true
		for _, p := range cur.pos {
			done = done && isShelter[p]
		}
		if done {
			return cur.g
		}
		for i, p := range cur.pos {
			for _, n := range r.neighbors(p) {
				if slices.Contains(cur.pos, n) {
					continue
				}
				next := slices.Clone(cur.pos)
				next[i] = n
				slices.Sort(next)
				k, g := key(next), cur.g+1
				if old, ok := best[k]; ok && old <= g {
					continue
				}
				h := r.matching(next)
				if h >= inf {
					continue
				}
				best[k] = g
				heap.Push(q, node{next, g, g + h})
			}
		}
	}
	panic("robots cannot all reach shelters")
}

// space/time: A* over joint states; with little blocking it stays close to
// the matching lower bound and explores few states.
func p1(data string) *big.Int {
	product := big.NewInt(1)
	for block := range strings.SplitSeq(strings.TrimSpace(data), "\n\n") {
		product.Mul(product, big.NewInt(int64(parseRegion(block).solve())))
	}
	return product
}

// automaton is one robot's walled-off area: move[c][d] is where the robot on
// local cell c ends up after broadcast direction d (staying put if blocked).
type automaton struct {
	move  [][4]int
	dist  []int // steps to the shelter
	start int
	goal  int
}

// compartments splits a region into each robot's reachable area. Robots in
// broadcast mode only interact if they share an area, which this rejects.
func (r *region) compartments() []automaton {
	owner := make([]int, len(r.open))
	for i := range owner {
		owner[i] = -1
	}
	var out []automaton
	for ri, start := range r.robots {
		if owner[start] >= 0 {
			panic("two robots share an area; broadcast collisions not modelled")
		}
		local := map[int]int{start: 0}
		cells := []int{start}
		owner[start] = ri
		for i := 0; i < len(cells); i++ {
			for _, n := range r.neighbors(cells[i]) {
				if owner[n] < 0 {
					owner[n] = ri
					local[n] = len(cells)
					cells = append(cells, n)
				}
			}
		}
		a := automaton{move: make([][4]int, len(cells)), dist: make([]int, len(cells)), goal: -1}
		for li, c := range cells {
			x := c % r.w
			for d, n := range []int{c - r.w, c + r.w, c - 1, c + 1} {
				a.move[li][d] = li
				if n < 0 || n >= len(r.open) || !r.open[n] ||
					(d == 2 && x == 0) || (d == 3 && x == r.w-1) {
					continue
				}
				a.move[li][d] = local[n]
			}
			if slices.Contains(r.shelts, c) {
				if a.goal >= 0 {
					panic("area has more than one shelter")
				}
				a.goal = li
			}
		}
		if a.goal < 0 {
			panic("robot's area has no shelter")
		}
		// Moves are reversible, so BFS from the shelter gives distances.
		for i := range a.dist {
			a.dist[i] = inf
		}
		a.dist[a.goal] = 0
		q := []int{a.goal}
		for len(q) > 0 {
			c := q[0]
			q = q[1:]
			for _, n := range a.move[c] {
				if a.dist[n] == inf {
					a.dist[n] = a.dist[c] + 1
					q = append(q, n)
				}
			}
		}
		out = append(out, a)
	}
	return out
}

// broadcast is A* over the product of every robot's automaton. States pack
// each robot's local cell into one uint64 (mixed radix). The heuristic is the
// farthest robot's own distance: one broadcast moves each robot at most one
// step closer, so it is consistent.
func (r *region) broadcast() int {
	autos := r.compartments()
	radix := make([]uint64, len(autos))
	total := uint64(1)
	for i, a := range autos {
		radix[i] = total
		n := uint64(len(a.move))
		if total > (1<<63)/n {
			panic("state space too large to pack")
		}
		total *= n
	}
	decode := func(s uint64, i int) int { return int(s / radix[i] % uint64(len(autos[i].move))) }
	h := func(s uint64) int {
		m := 0
		for i, a := range autos {
			m = max(m, a.dist[decode(s, i)])
		}
		return m
	}

	var start uint64
	for i, a := range autos {
		start += uint64(a.start) * radix[i]
	}
	g := map[uint64]int{start: 0}
	buckets := [][]uint64{} // by f = g + h
	push := func(s uint64, f int) {
		for len(buckets) <= f {
			buckets = append(buckets, nil)
		}
		buckets[f] = append(buckets[f], s)
	}
	push(start, h(start))
	for f := 0; f < len(buckets); f++ {
		for len(buckets[f]) > 0 {
			s := buckets[f][len(buckets[f])-1]
			buckets[f] = buckets[f][:len(buckets[f])-1]
			gs := g[s]
			hs := h(s)
			if gs+hs != f {
				continue // stale entry
			}
			if hs == 0 {
				return gs
			}
			for d := range 4 {
				var next uint64
				for i, a := range autos {
					next += uint64(a.move[decode(s, i)][d]) * radix[i]
				}
				if old, ok := g[next]; ok && old <= gs+1 {
					continue
				}
				g[next] = gs + 1
				push(next, gs+1+h(next))
			}
		}
	}
	panic("robots can never all be sheltered at once")
}

// space/time: A* over reachable joint states of all robots' areas.
func p2(data string) *big.Int {
	product := big.NewInt(1)
	for block := range strings.SplitSeq(strings.TrimSpace(data), "\n\n") {
		product.Mul(product, big.NewInt(int64(parseRegion(block).broadcast())))
	}
	return product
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
