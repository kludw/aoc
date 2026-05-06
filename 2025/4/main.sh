#!/usr/bin/env bash
# https://adventofcode.com/2025/day/4
set -euo pipefail

# space: O(R*C)
# time:  O(R*C)
p1() {
    local data="$1"
    awk '
    { grid[NR] = $0; rows = NR; cols = length($0) }
    END {
        count = 0
        for (r = 1; r <= rows; r++) {
            for (c = 1; c <= cols; c++) {
                if (substr(grid[r], c, 1) != "@") continue
                neighbors = 0
                for (dr = -1; dr <= 1; dr++) {
                    for (dc = -1; dc <= 1; dc++) {
                        if (dr == 0 && dc == 0) continue
                        nr = r + dr; nc = c + dc
                        if (nr < 1 || nr > rows || nc < 1 || nc > cols) continue
                        if (substr(grid[nr], nc, 1) == "@") neighbors++
                    }
                }
                if (neighbors < 4) count++
            }
        }
        print count
    }
    ' <<< "$data"
}

# space: O(R*C)
# time:  O(rounds * R*C)
p2() {
    local data="$1"
    awk '
    { grid[NR] = $0; rows = NR; cols = length($0) }
    END {
        # Convert to 2D array
        for (r = 1; r <= rows; r++) {
            for (c = 1; c <= cols; c++) {
                g[r,c] = substr(grid[r], c, 1)
            }
        }
        total = 0
        while (1) {
            removed_this = 0
            # Find cells to remove
            for (r = 1; r <= rows; r++) {
                for (c = 1; c <= cols; c++) {
                    if (g[r,c] != "@") continue
                    n = 0
                    for (dr = -1; dr <= 1; dr++) {
                        for (dc = -1; dc <= 1; dc++) {
                            if (dr == 0 && dc == 0) continue
                            if (g[r+dr,c+dc] == "@") n++
                        }
                    }
                    if (n < 4) to_remove[r,c] = 1
                }
            }
            for (k in to_remove) {
                g[k] = "."
                removed_this++
            }
            delete to_remove
            if (removed_this == 0) break
            total += removed_this
        }
        print total
    }
    ' <<< "$data"
}

main() {
    local data
    data="$(cat input.txt)"
    echo "1: $(p1 "$data")"
    echo "2: $(p2 "$data")"
}

main
