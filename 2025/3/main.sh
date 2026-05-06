#!/usr/bin/env bash
# https://adventofcode.com/2025/day/3
set -euo pipefail

# space: O(L)
# time:  O(N * L)
p1() {
    local data="$1"
    awk '
    {
        n = length($0)
        # Suffix max
        m = 0
        for (i = n; i >= 1; i--) {
            d = substr($0, i, 1) + 0
            sufmax[i] = (d > m ? d : m)
            m = sufmax[i]
        }
        best = 0
        for (i = 1; i <= n - 1; i++) {
            d = substr($0, i, 1) + 0
            v = d * 10 + sufmax[i+1]
            if (v > best) best = v
        }
        total += best
    }
    END { print total }
    ' <<< "$data"
}

# space: O(L)
# time:  O(N * L)
p2() {
    local data="$1"
    awk '
    function pick_max(s, k,    n, stack, top, skips, i, c, result) {
        n = length(s)
        skips = n - k
        top = 0
        for (i = 1; i <= n; i++) {
            c = substr(s, i, 1)
            while (top > 0 && stack[top] < c && skips > 0) {
                top--
                skips--
            }
            top++
            stack[top] = c
        }
        result = ""
        for (i = 1; i <= k; i++) result = result stack[i]
        return result
    }
    {
        v = pick_max($0, 12) + 0
        total += v
    }
    END { printf "%.0f\n", total }
    ' <<< "$data"
}

main() {
    local data
    data="$(cat input.txt)"
    echo "1: $(p1 "$data")"
    echo "2: $(p2 "$data")"
}

main
