#!/usr/bin/env bash
# https://adventofcode.com/2025/day/12
set -euo pipefail

# space: O(N)
# time:  O(N)
p1() {
    local data="$1"
    python3 -c '
import re, sys
data = sys.stdin.read()
sections = data.strip().split("\n\n")
shapes = []
for s in sections[:6]:
    lines = s.split("\n")
    n = sum(1 for line in lines[1:] for ch in line if ch == "#")
    shapes.append(n)
fits = 0
for line in data.strip().split("\n"):
    m = re.match(r"(\d+)x(\d+): (.*)", line)
    if not m:
        continue
    w, h = int(m.group(1)), int(m.group(2))
    counts = list(map(int, m.group(3).split()))
    area = w * h
    used = sum(counts[i] * shapes[i] for i in range(6))
    if used <= area:
        fits += 1
print(fits)
' <<< "$data"
}

# space: O(...)
# time:  O(...)
p2() {
    local data="$1"
    echo 0
}

main() {
    local data
    data="$(cat input.txt)"
    echo "1: $(p1 "$data")"
    echo "2: $(p2 "$data")"
}

main
