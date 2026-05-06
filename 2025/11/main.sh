#!/usr/bin/env bash
# https://adventofcode.com/2025/day/11
set -euo pipefail

# space: O(V + E)
# time:  O(V + E)
p1() {
    local data="$1"
    awk '
    {
        # parse "node: out1 out2 ..."
        sub(/:/, "", $1)
        node = $1
        for (i = 2; i <= NF; i++) {
            adj[node, ++count[node]] = $i
        }
        nodes[node] = 1
    }
    function paths(node,    s, i) {
        if (node == "out") return 1
        if (node in memo) return memo[node]
        s = 0
        for (i = 1; i <= count[node]; i++) s += paths(adj[node, i])
        memo[node] = s
        return s
    }
    END {
        printf "%.0f\n", paths("you")
    }
    ' <<< "$data"
}

# space: O(V + E)
# time:  O(V + E)
p2() {
    local data="$1"
    awk '
    {
        sub(/:/, "", $1)
        node = $1
        for (i = 2; i <= NF; i++) {
            adj[node, ++count[node]] = $i
        }
    }
    function paths(node, tgt,    s, i, key) {
        if (node == tgt) return 1
        key = node SUBSEP tgt
        if (key in memo) return memo[key]
        s = 0
        for (i = 1; i <= count[node]; i++) s += paths(adj[node, i], tgt)
        memo[key] = s
        return s
    }
    END {
        a = paths("svr", "dac") * paths("dac", "fft") * paths("fft", "out")
        b = paths("svr", "fft") * paths("fft", "dac") * paths("dac", "out")
        printf "%.0f\n", a + b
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
