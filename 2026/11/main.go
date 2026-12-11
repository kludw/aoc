// https://adventofcode.com/2026/day/11
package main

import (
	"fmt"
	"math/big"
	"os"
	"regexp"
	"slices"
	"strings"
)

type instr struct {
	sub    bool     // acc = X - acc (otherwise acc = acc + X)
	x      *big.Int // operand
	cond   byte     // 0 (always), '<' or '>'
	thresh *big.Int
}

var reInstr = regexp.MustCompile(`^acc = (?:acc \+ (-?\d+)|(-?\d+) - acc)(?: if acc ([<>]) (-?\d+))?$`)

func bigNum(s string) *big.Int {
	n, ok := new(big.Int).SetString(s, 10)
	if !ok {
		panic(fmt.Sprintf("bad number %q", s))
	}
	return n
}

func parse(data string) []instr {
	var prog []instr
	for line := range strings.Lines(data) {
		line = strings.TrimSpace(line)
		if line == "" {
			continue
		}
		m := reInstr.FindStringSubmatch(line)
		if m == nil {
			panic(fmt.Sprintf("bad instruction %q", line))
		}
		in := instr{}
		if m[1] != "" {
			in.x = bigNum(m[1])
		} else {
			in.sub, in.x = true, bigNum(m[2])
		}
		if m[3] != "" {
			in.cond, in.thresh = m[3][0], bigNum(m[4])
		}
		prog = append(prog, in)
	}
	return prog
}

func run(prog []instr, start *big.Int) *big.Int {
	acc := new(big.Int).Set(start)
	for _, in := range prog {
		switch in.cond {
		case '<':
			if acc.Cmp(in.thresh) >= 0 {
				continue
			}
		case '>':
			if acc.Cmp(in.thresh) <= 0 {
				continue
			}
		}
		if in.sub {
			acc.Sub(in.x, acc)
		} else {
			acc.Add(acc, in.x)
		}
	}
	return acc
}

// space: O(n)
// time:  O(n) for n instructions
func p1(data string) *big.Int {
	return run(parse(data), big.NewInt(2026))
}

// span is the integer interval [lo, hi].
type span struct{ lo, hi *big.Int }

func one() *big.Int { return big.NewInt(1) }

// normalize sorts spans and merges any that overlap or touch.
func normalize(spans []span) []span {
	slices.SortFunc(spans, func(a, b span) int { return a.lo.Cmp(b.lo) })
	var out []span
	for _, s := range spans {
		if n := len(out); n > 0 && s.lo.Cmp(new(big.Int).Add(out[n-1].hi, one())) <= 0 {
			if s.hi.Cmp(out[n-1].hi) > 0 {
				out[n-1].hi = s.hi
			}
			continue
		}
		out = append(out, s)
	}
	return out
}

// condSpan is the acc range where an instruction runs, as [lo, hi] with nil
// meaning unbounded.
func condSpan(in instr) (lo, hi *big.Int) {
	switch in.cond {
	case '<':
		return nil, new(big.Int).Sub(in.thresh, one())
	case '>':
		return new(big.Int).Add(in.thresh, one()), nil
	}
	return nil, nil
}

// clip intersects s with [lo, hi] (nil = unbounded), reporting if non-empty.
func clip(s span, lo, hi *big.Int) (span, bool) {
	r := span{s.lo, s.hi}
	if lo != nil && lo.Cmp(r.lo) > 0 {
		r.lo = lo
	}
	if hi != nil && hi.Cmp(r.hi) < 0 {
		r.hi = hi
	}
	return r, r.lo.Cmp(r.hi) <= 0
}

// preimages works backwards from {target}: before each instruction, acc a
// leads into the set V if either the instruction runs on a and its result is
// in V, or it doesn't run and a is already in V. Both operations are
// bijections on the integers, so each step maps intervals to intervals.
func preimages(prog []instr, target *big.Int) []span {
	set := []span{{new(big.Int).Set(target), new(big.Int).Set(target)}}
	for i := len(prog) - 1; i >= 0; i-- {
		in := prog[i]
		clo, chi := condSpan(in)
		var prev []span
		for _, v := range set {
			// Ran: invert the operation, then keep where the condition held.
			var inv span
			if in.sub { // result = X - a  =>  a = X - result
				inv = span{new(big.Int).Sub(in.x, v.hi), new(big.Int).Sub(in.x, v.lo)}
			} else { // result = a + X  =>  a = result - X
				inv = span{new(big.Int).Sub(v.lo, in.x), new(big.Int).Sub(v.hi, in.x)}
			}
			if r, ok := clip(inv, clo, chi); ok {
				prev = append(prev, r)
			}
			// Skipped: a itself, where the condition failed.
			if in.cond == '<' { // failed means a >= thresh
				if r, ok := clip(v, in.thresh, nil); ok {
					prev = append(prev, r)
				}
			} else if in.cond == '>' { // failed means a <= thresh
				if r, ok := clip(v, nil, in.thresh); ok {
					prev = append(prev, r)
				}
			}
		}
		set = normalize(prev)
	}
	return set
}

// space/time: O(n * spans), spans merged after every step
func p2(data string) *big.Int {
	count := new(big.Int)
	for _, s := range preimages(parse(data), big.NewInt(2026)) {
		count.Add(count, new(big.Int).Sub(s.hi, s.lo))
		count.Add(count, one())
	}
	return count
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
