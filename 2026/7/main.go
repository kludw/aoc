// https://adventofcode.com/2026/day/7
package main

import (
	"fmt"
	"math/big"
	"os"
	"regexp"
	"strings"
)

// Coordinates are exact fractions, since a midpoint can land on a half.
type pt struct{ x, y *big.Rat }

func num(s string) *big.Rat {
	r, ok := new(big.Rat).SetString(s)
	if !ok {
		panic(fmt.Sprintf("bad number %q", s))
	}
	return r
}

var (
	reAt      = regexp.MustCompile(`^([A-Z]+) is at ([-+]?\d+),([-+]?\d+)$`)
	reFrom    = regexp.MustCompile(`^([A-Z]+) is ([-+]?\d+),([-+]?\d+) from ([A-Z]+)$`)
	reBetween = regexp.MustCompile(`^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$`)
)

// locator resolves a location's coordinates on demand, memoizing results so
// only the instructions actually needed are ever evaluated. A name may have
// several instructions; any that lead to an undefined name or a cycle are
// dead ends, and the ones that do resolve must agree.
type locator struct {
	rules    map[string][]func() (pt, bool)
	known    map[string]*pt // nil entry: tried and unresolvable
	visiting map[string]bool
}

func newLocator(data string) *locator {
	l := &locator{rules: map[string][]func() (pt, bool){}, known: map[string]*pt{}, visiting: map[string]bool{}}
	for line := range strings.Lines(data) {
		line = strings.TrimSpace(line)
		if line == "" {
			continue
		}
		var name string
		var rule func() (pt, bool)
		if m := reAt.FindStringSubmatch(line); m != nil {
			name, rule = m[1], func() (pt, bool) { return pt{num(m[2]), num(m[3])}, true }
		} else if m := reFrom.FindStringSubmatch(line); m != nil {
			name, rule = m[1], func() (pt, bool) {
				o, ok := l.get(m[4])
				if !ok {
					return pt{}, false
				}
				return pt{new(big.Rat).Add(o.x, num(m[2])), new(big.Rat).Add(o.y, num(m[3]))}, true
			}
		} else if m := reBetween.FindStringSubmatch(line); m != nil {
			name, rule = m[1], func() (pt, bool) {
				a, ok1 := l.get(m[2])
				b, ok2 := l.get(m[3])
				if !ok1 || !ok2 {
					return pt{}, false
				}
				half := big.NewRat(1, 2)
				x := new(big.Rat).Add(a.x, b.x)
				y := new(big.Rat).Add(a.y, b.y)
				return pt{x.Mul(x, half), y.Mul(y, half)}, true
			}
		} else {
			panic(fmt.Sprintf("unrecognised line %q", line))
		}
		l.rules[name] = append(l.rules[name], rule)
	}
	return l
}

func (l *locator) get(name string) (pt, bool) {
	if p, ok := l.known[name]; ok {
		if p == nil {
			return pt{}, false
		}
		return *p, true
	}
	if l.visiting[name] {
		return pt{}, false // cycle: this route is a dead end
	}
	l.visiting[name] = true
	defer delete(l.visiting, name)

	var found *pt
	for _, rule := range l.rules[name] {
		p, ok := rule()
		if !ok {
			continue
		}
		if found == nil {
			found = &p
		} else if found.x.Cmp(p.x) != 0 || found.y.Cmp(p.y) != 0 {
			panic(fmt.Sprintf("%s has conflicting locations", name))
		}
	}
	l.known[name] = found
	if found == nil {
		return pt{}, false
	}
	return *found, true
}

func format(p pt) string {
	if !p.x.IsInt() || !p.y.IsInt() {
		panic(fmt.Sprintf("non-integer location %s,%s", p.x.RatString(), p.y.RatString()))
	}
	return p.x.RatString() + "," + p.y.RatString()
}

// space: O(n)
// time:  O(n) for n instructions
func p1(data string) string {
	p, ok := newLocator(data).get("SHOVEL")
	if !ok {
		panic("SHOVEL cannot be located")
	}
	return format(p)
}

// linear is one equation sum(coef[name] * name) = rhs, for one axis.
type linear struct {
	coef map[string]*big.Rat
	rhs  *big.Rat
}

func (e linear) addScaled(o linear, k *big.Rat) {
	for n, c := range o.coef {
		t := new(big.Rat).Mul(c, k)
		if cur, ok := e.coef[n]; ok {
			cur.Add(cur, t)
			if cur.Sign() == 0 {
				delete(e.coef, n)
			}
		} else if t.Sign() != 0 {
			e.coef[n] = t
		}
	}
	e.rhs.Add(e.rhs, new(big.Rat).Mul(o.rhs, k))
}

// solveAxis treats every instruction as a simultaneous linear equation on one
// axis (duplicates included) and runs incremental Gauss-Jordan elimination,
// returning the value of each name the system pins down uniquely.
func solveAxis(data string, axis int) map[string]*big.Rat {
	var eqs []linear
	eq := func(rhs *big.Rat, terms ...any) {
		e := linear{map[string]*big.Rat{}, rhs}
		for i := 0; i < len(terms); i += 2 {
			e.addScaled(linear{map[string]*big.Rat{terms[i].(string): big.NewRat(1, 1)}, new(big.Rat)}, big.NewRat(int64(terms[i+1].(int)), 1))
		}
		eqs = append(eqs, e)
	}
	for line := range strings.Lines(data) {
		line = strings.TrimSpace(line)
		if m := reAt.FindStringSubmatch(line); m != nil {
			eq(num(m[2+axis]), m[1], 1) // A = v
		} else if m := reFrom.FindStringSubmatch(line); m != nil {
			eq(num(m[2+axis]), m[1], 1, m[4], -1) // A - B = d
		} else if m := reBetween.FindStringSubmatch(line); m != nil {
			eq(new(big.Rat), m[1], 2, m[2], -1, m[3], -1) // 2A - B - C = 0
		}
	}

	pivots := map[string]linear{} // pivot name -> row with coefficient 1, free of other pivots
	for _, e := range eqs {
		for n := range e.coef {
			if row, ok := pivots[n]; ok {
				if c, ok := e.coef[n]; ok {
					e.addScaled(row, new(big.Rat).Neg(c))
				}
			}
		}
		var p string
		for n := range e.coef {
			p = n
			break
		}
		if p == "" {
			if e.rhs.Sign() != 0 {
				panic("instructions are inconsistent")
			}
			continue
		}
		inv := new(big.Rat).Inv(e.coef[p])
		norm := linear{map[string]*big.Rat{}, new(big.Rat)}
		norm.addScaled(e, inv)
		for _, row := range pivots {
			if c, ok := row.coef[p]; ok {
				row.addScaled(norm, new(big.Rat).Neg(c))
			}
		}
		pivots[p] = norm
	}

	known := map[string]*big.Rat{}
	for n, row := range pivots {
		if len(row.coef) == 1 {
			known[n] = row.rhs
		}
	}
	return known
}

// The buried barrel is under the location named X. Its only instruction hangs
// off a never-defined name, so it can't be followed forward; it is pinned down
// only by solving all the instructions together as one linear system.
// space: O(n^2) worst case for the elimination rows
// time:  O(n^3) worst case
func p2(data string) string {
	xs, ys := solveAxis(data, 0), solveAxis(data, 1)
	x, okx := xs["X"]
	y, oky := ys["X"]
	if !okx || !oky {
		panic("X is not uniquely determined")
	}
	return format(pt{x, y})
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
