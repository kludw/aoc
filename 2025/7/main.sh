#!/usr/bin/env bash
# https://adventofcode.com/2025/day/7
set -euo pipefail

# space: O(W)
# time:  O(R*W)
p1() {
    local data="$1"
    awk '
    { grid[NR] = $0; nrows = NR }
    END {
        ncols = length(grid[1])
        # find S
        Sr = 0; Sc = 0
        for (r = 1; r <= nrows; r++) {
            p = index(grid[r], "S")
            if (p > 0) { Sr = r; Sc = p; break }
        }
        # initial beams at column Sc, entering row Sr+1
        delete beams
        beams[Sc] = 1
        splits = 0
        for (r = Sr + 1; r <= nrows; r++) {
            # process beams in row r with cascading splits
            delete visited
            delete queue
            qt = 0
            for (c in beams) {
                if (!(c in visited)) {
                    visited[c] = 1
                    qt++; queue[qt] = c
                }
            }
            delete new_beams
            qh = 1
            while (qh <= qt) {
                c = queue[qh++] + 0
                if (c < 1 || c > ncols) continue
                ch = substr(grid[r], c, 1)
                if (ch == "^") {
                    splits++
                    if (!((c-1) in visited)) { visited[c-1] = 1; qt++; queue[qt] = c-1 }
                    if (!((c+1) in visited)) { visited[c+1] = 1; qt++; queue[qt] = c+1 }
                } else {
                    new_beams[c] = 1
                }
            }
            delete beams
            for (c in new_beams) beams[c] = 1
        }
        print splits
    }
    ' <<< "$data"
}

# space: O(W)
# time:  O(R*W)
p2() {
    local data="$1"
    awk '
    { grid[NR] = $0; nrows = NR }
    END {
        ncols = length(grid[1])
        Sr = 0; Sc = 0
        for (r = 1; r <= nrows; r++) {
            p = index(grid[r], "S")
            if (p > 0) { Sr = r; Sc = p; break }
        }
        delete carry
        carry[Sc] = 1
        total_exited = 0
        for (r = Sr + 1; r <= nrows; r++) {
            # Distribute splitter weights within row (no cascading since no adjacent splitters).
            # Need to handle multiple splitters: process all in one pass since no cascade.
            delete to_distribute
            for (c in carry) {
                cn = c + 0
                if (substr(grid[r], cn, 1) == "^" && carry[cn] > 0) {
                    to_distribute[cn] = carry[cn]
                }
            }
            for (c in to_distribute) {
                cn = c + 0
                w = to_distribute[cn]
                carry[cn] = 0
                lc = cn - 1
                rc = cn + 1
                if (lc < 1 || lc > ncols) total_exited += w
                else carry[lc] = (lc in carry ? carry[lc] : 0) + w
                if (rc < 1 || rc > ncols) total_exited += w
                else carry[rc] = (rc in carry ? carry[rc] : 0) + w
            }
            # Carry forward only non-splitter cells.
            delete next_carry
            for (c in carry) {
                cn = c + 0
                if (carry[cn] > 0 && substr(grid[r], cn, 1) != "^") {
                    next_carry[cn] = carry[cn]
                }
            }
            delete carry
            for (c in next_carry) carry[c] = next_carry[c]
        }
        # Beams that exit at bottom
        for (c in carry) total_exited += carry[c]
        printf "%.0f\n", total_exited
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
