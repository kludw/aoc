// https://adventofcode.com/2026/day/9
package main

import (
	"fmt"
	"os"
	"strings"
)

// Directions as bits: which sides a trace connects to.
const (
	up = 1 << iota
	right
	down
	left
)

var shapes = []struct {
	ch   byte
	dirs int
	cost int
}{
	{'|', up | down, 2},
	{'-', left | right, 3},
	{'F', down | right, 5},
	{'7', down | left, 7},
	{'L', up | right, 11},
	{'J', up | left, 13},
}

var steps = []struct{ dir, opp, dy, dx int }{
	{up, down, -1, 0}, {right, left, 0, 1}, {down, up, 1, 0}, {left, right, 0, -1},
}

// deduce narrows each tile to the shapes consistent with its neighbours
// (arc consistency): a shape survives only if, for every side, some remaining
// option of the neighbour agrees on whether that side is connected. Board
// edges and obstructions never connect. Returns per-tile candidate bitmasks
// over shapes (0 for obstructions).
func deduce(grid []string) [][]int {
	h := len(grid)
	cand := make([][]int, h)
	for y, row := range grid {
		cand[y] = make([]int, len(row))
		for x := range len(row) {
			switch c := row[x]; c {
			case '#':
			case '.':
				cand[y][x] = 1<<len(shapes) - 1
			default:
				for i, s := range shapes {
					if s.ch == c {
						cand[y][x] = 1 << i
					}
				}
				if cand[y][x] == 0 {
					panic(fmt.Sprintf("unknown tile %q", c))
				}
			}
		}
	}

	// canConnect / canRefuse: does some option of tile (y,x) connect / not
	// connect on side dir? Off-board and obstructions can only refuse.
	opts := func(y, x, dir int) (canConnect, canRefuse bool) {
		if y < 0 || y >= h || x < 0 || x >= len(grid[y]) || cand[y][x] == 0 {
			return false, true
		}
		for i, s := range shapes {
			if cand[y][x]&(1<<i) != 0 {
				if s.dirs&dir != 0 {
					canConnect = true
				} else {
					canRefuse = true
				}
			}
		}
		return
	}

	for changed := true; changed; {
		changed = false
		for y := range h {
			for x := range len(grid[y]) {
				c := cand[y][x]
				if c == 0 {
					continue
				}
				for i, s := range shapes {
					if c&(1<<i) == 0 {
						continue
					}
					for _, st := range steps {
						conn, refuse := opts(y+st.dy, x+st.dx, st.opp)
						if (s.dirs&st.dir != 0 && !conn) || (s.dirs&st.dir == 0 && !refuse) {
							c &^= 1 << i
							break
						}
					}
				}
				if c == 0 {
					panic(fmt.Sprintf("no shape fits at %d,%d", y, x))
				}
				if c != cand[y][x] {
					cand[y][x] = c
					changed = true
				}
			}
		}
	}
	return cand
}

// printTime sums base cost * (1 + row + 1000*col) over every tile whose shape
// is known exactly.
func printTime(grid []string, cand [][]int) int {
	total := 0
	for y := range cand {
		for x, c := range cand[y] {
			for i, s := range shapes {
				if c == 1<<i {
					total += s.cost * (1 + y + 1000*x)
				}
			}
		}
	}
	return total
}

func render(grid []string, cand [][]int) string {
	var b strings.Builder
	for y, row := range grid {
		for x := range len(row) {
			ch := row[x]
			for i, s := range shapes {
				if cand[y][x] == 1<<i {
					ch = s.ch
				}
			}
			b.WriteByte(ch)
		}
		b.WriteByte('\n')
	}
	return b.String()
}

// space: O(h*w)
// time:  O((h*w)^2) worst case for the propagation, far less in practice
func p1(data string) int {
	grid := strings.Fields(data)
	return printTime(grid, deduce(grid))
}

// Edge states for the loop solver.
const (
	unknown int8 = iota
	on
	off
)

// loop is the Part 2 solver state: every non-obstruction tile is a trace with
// exactly two of its four links "on", and the on-links form one closed loop.
type loop struct {
	w, h  int
	trace []bool   // per cell: not an obstruction
	edge  [][4]int // per cell, per side (up,right,down,left): edge id or -1
	n     int      // number of trace cells
}

type state []int8 // per edge

var sideBits = [4]int{up, right, down, left}
var sideStep = [4][2]int{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}

func newLoop(grid []string) (*loop, state) {
	h, w := len(grid), len(grid[0])
	l := &loop{w: w, h: h, trace: make([]bool, w*h), edge: make([][4]int, w*h)}
	for y := range h {
		for x := range w {
			l.trace[y*w+x] = grid[y][x] != '#'
			if grid[y][x] != '#' {
				l.n++
			}
		}
	}
	ne := 0
	for c := range l.edge {
		l.edge[c] = [4]int{-1, -1, -1, -1}
	}
	for y := range h {
		for x := range w {
			c := y*w + x
			if x+1 < w && l.trace[c] && l.trace[c+1] {
				l.edge[c][1], l.edge[c+1][3] = ne, ne
				ne++
			}
			if y+1 < h && l.trace[c] && l.trace[c+w] {
				l.edge[c][2], l.edge[c+w][0] = ne, ne
				ne++
			}
		}
	}
	st := make(state, ne)
	// Known tiles (given, or deduced in Part 1) fix all four of their links.
	cand := deduce(grid)
	for y := range h {
		for x := range w {
			c := y*w + x
			for i, sh := range shapes {
				if cand[y][x] != 1<<i {
					continue
				}
				for side, bit := range sideBits {
					e := l.edge[c][side]
					want := off
					if sh.dirs&bit != 0 {
						want = on
					}
					if e < 0 {
						if want == on {
							panic("known shape points off the board")
						}
						continue
					}
					st[e] = want
				}
			}
		}
	}
	return l, st
}

func (l *loop) neighbor(c, side int) int {
	return c + sideStep[side][0]*l.w + sideStep[side][1]
}

// propagate applies the degree-2 rule and the no-small-loop rule until
// nothing changes. Returns false on contradiction, and solved=true once the
// on-links form a single loop through every trace cell.
func (l *loop) propagate(st state) (ok, solved bool) {
	for {
		changed := false
		for c, isTrace := range l.trace {
			if !isTrace {
				continue
			}
			nOn, nUnk := 0, 0
			for _, e := range l.edge[c] {
				if e >= 0 {
					switch st[e] {
					case on:
						nOn++
					case unknown:
						nUnk++
					}
				}
			}
			if nOn > 2 || nOn+nUnk < 2 {
				return false, false
			}
			if nUnk > 0 && (nOn == 2 || nOn+nUnk == 2) {
				set := off
				if nOn < 2 {
					set = on
				}
				for _, e := range l.edge[c] {
					if e >= 0 && st[e] == unknown {
						st[e] = set
					}
				}
				changed = true
			}
		}

		// Walk every path segment from one of its ends. A link joining a
		// segment's two ends closes it, which is only allowed if the loop
		// would then cover every trace cell.
		seen := make([]bool, len(l.trace))
		for c, isTrace := range l.trace {
			if !isTrace || seen[c] || l.degree(st, c) != 1 {
				continue
			}
			end, length := l.walk(st, c, seen)
			for side, e := range l.edge[c] {
				if e >= 0 && st[e] == unknown && l.neighbor(c, side) == end {
					if length < l.n {
						st[e] = off
					} else {
						st[e] = on
					}
					changed = true
				}
			}
		}
		// Any on-link cell not on an open segment is on a closed loop.
		for c, isTrace := range l.trace {
			if isTrace && !seen[c] && l.degree(st, c) == 2 {
				_, length := l.walk(st, c, seen)
				if length < l.n {
					return false, false
				}
				return true, true
			}
		}
		if !changed {
			return true, false
		}
	}
}

func (l *loop) degree(st state, c int) int {
	d := 0
	for _, e := range l.edge[c] {
		if e >= 0 && st[e] == on {
			d++
		}
	}
	return d
}

// walk follows on-links from c, marking cells seen, and returns the last cell
// reached and the number of cells visited (stops back at c for a closed loop).
func (l *loop) walk(st state, c int, seen []bool) (end, length int) {
	prev, cur := -1, c
	for {
		seen[cur] = true
		length++
		next := -1
		for side, e := range l.edge[cur] {
			if e >= 0 && st[e] == on {
				if nb := l.neighbor(cur, side); nb != prev {
					next = nb
					break
				}
			}
		}
		if next < 0 || next == c {
			return cur, length
		}
		prev, cur = cur, next
	}
}

// solve runs propagation, then branches on an unknown link at a path end.
func (l *loop) solve(st state) state {
	ok, solved := l.propagate(st)
	if !ok {
		return nil
	}
	if solved {
		return st
	}
	branch := -1
	for c, isTrace := range l.trace {
		if isTrace && l.degree(st, c) == 1 {
			for _, e := range l.edge[c] {
				if e >= 0 && st[e] == unknown {
					branch = e
					break
				}
			}
		}
		if branch >= 0 {
			break
		}
	}
	if branch < 0 {
		for e, v := range st {
			if v == unknown {
				branch = e
				break
			}
		}
	}
	if branch < 0 {
		return nil
	}
	for _, v := range []int8{on, off} {
		try := append(state(nil), st...)
		try[branch] = v
		if res := l.solve(try); res != nil {
			return res
		}
	}
	return nil
}

// repair returns the fully repaired board.
func repair(grid []string) []string {
	l, st := newLoop(grid)
	st = l.solve(st)
	if st == nil {
		panic("no single loop fits the board")
	}
	out := make([]string, l.h)
	for y := range l.h {
		row := []byte(grid[y])
		for x := range l.w {
			c := y*l.w + x
			if !l.trace[c] {
				continue
			}
			dirs := 0
			for side, e := range l.edge[c] {
				if e >= 0 && st[e] == on {
					dirs |= sideBits[side]
				}
			}
			for _, sh := range shapes {
				if sh.dirs == dirs {
					row[x] = sh.ch
				}
			}
		}
		out[y] = string(row)
	}
	return out
}

// space: O(h*w) per search level
// time:  propagation is O(h*w) per pass; branching is rarely needed
func p2(data string) int {
	grid := repair(strings.Fields(data))
	return printTime(grid, deduce(grid))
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
