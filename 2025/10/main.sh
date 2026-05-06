#!/usr/bin/env bash
# https://adventofcode.com/2025/day/10
set -euo pipefail

# For each line, find min subset of button masks whose XOR equals target.
# Brute force over 2^B subsets with B up to ~13.
solve_min() {
    awk '
    function popcount(x,    c) { c = 0; while (x > 0) { c += x % 2; x = int(x/2) } return c }
    {
        # Parse target between [ and ]
        ts = match($0, /\[[^]]*\]/)
        if (ts == 0) next
        tlen = RLENGTH - 2
        tstr = substr($0, ts+1, tlen)
        target = 0
        for (i = 1; i <= tlen; i++) {
            if (substr(tstr, i, 1) == "#") target += 2^(i-1)
        }
        # Parse buttons in (...)
        nb = 0
        rest = $0
        while (match(rest, /\([^)]*\)/) > 0) {
            grp = substr(rest, RSTART+1, RLENGTH-2)
            rest = substr(rest, RSTART + RLENGTH)
            mask = 0
            n = split(grp, parts, ",")
            for (i = 1; i <= n; i++) {
                idx = parts[i] + 0
                mask += 2^idx
            }
            nb++
            buttons[nb] = mask
        }
        # Try all 2^nb subsets
        best = -1
        total = 2^nb
        for (s = 0; s < total; s++) {
            x = 0
            for (b = 0; b < nb; b++) {
                if (int(s / (2^b)) % 2 == 1) {
                    x = bitxor(x, buttons[b+1])
                }
            }
            if (x == target) {
                pc = popcount(s)
                if (best == -1 || pc < best) best = pc
            }
        }
        if (best == -1) best = 0
        sum += best
    }
    function bitxor(a, b,    r, p) {
        r = 0; p = 1
        while (a > 0 || b > 0) {
            if ((a % 2) != (b % 2)) r += p
            a = int(a/2); b = int(b/2); p *= 2
        }
        return r
    }
    END { print sum }
    '
}

# space: O(L)
# time:  O(N * 2^B)
p1() {
    local data="$1"
    solve_min <<< "$data"
}

# space: O(L)
# time:  O(N * exponential search with pruning)
p2() {
    local data="$1"
    python3 -c '
import sys, re
from scipy.optimize import milp, LinearConstraint, Bounds
import numpy as np

def solve_line(buttons, target):
    L = len(target)
    B = len(buttons)
    A = np.zeros((L, B))
    for j, b in enumerate(buttons):
        for i in b:
            A[i, j] = 1
    c = np.ones(B)
    integrality = np.ones(B)
    bounds = Bounds(lb=0, ub=np.inf)
    constraints = LinearConstraint(A, lb=target, ub=target)
    res = milp(c, constraints=constraints, integrality=integrality, bounds=bounds)
    return int(round(res.fun))

total = 0
for line in sys.stdin:
    line = line.strip()
    if not line:
        continue
    m = re.search(r"\{([^}]+)\}", line)
    target = list(map(int, m.group(1).split(",")))
    buttons = []
    for grp in re.findall(r"\(([^)]+)\)", line):
        buttons.append(list(map(int, grp.split(","))))
    total += solve_line(buttons, target)
print(total)
' <<< "$data"
}

main() {
    local data
    data="$(cat input.txt)"
    echo "1: $(p1 "$data")"
    echo "2: $(p2 "$data")"
}

main
