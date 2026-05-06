#!/usr/bin/env bash
# https://adventofcode.com/2025/day/8
set -euo pipefail

# Compute all pairwise distances, sort, then process the top K pairs via union-find.
# Outputs three largest component sizes multiplied.
solve() {
    local data="$1"
    local k="$2"
    local n
    n=$(printf '%s\n' "$data" | wc -l)
    awk -F, -v OFS=' ' '
    { x[NR] = $1; y[NR] = $2; z[NR] = $3 }
    END {
        n = NR
        for (i = 1; i <= n; i++) {
            for (j = i + 1; j <= n; j++) {
                dx = x[i] - x[j]; dy = y[i] - y[j]; dz = z[i] - z[j]
                printf "%.0f %d %d\n", (dx*dx + dy*dy + dz*dz), i, j
            }
        }
    }
    ' <<< "$data" | sort -n -k1,1 | head -n "$k" | awk -v n="$n" '
    function find(x,    r, p) {
        r = x
        while (parent[r] != r) r = parent[r]
        while (x != r) { p = parent[x]; parent[x] = r; x = p }
        return r
    }
    BEGIN {
        for (i = 1; i <= n; i++) { parent[i] = i; size[i] = 1 }
    }
    {
        i = $2; j = $3
        pi = find(i); pj = find(j)
        if (pi != pj) {
            if (size[pi] < size[pj]) { t = pi; pi = pj; pj = t }
            parent[pj] = pi
            size[pi] += size[pj]
        }
    }
    END {
        m = 0
        for (i = 1; i <= n; i++) {
            if (parent[i] == i) { m++; sz[m] = size[i] }
        }
        # sort descending (insertion sort, only need top 3)
        for (i = 1; i <= m; i++) for (j = i+1; j <= m; j++) {
            if (sz[i] < sz[j]) { t = sz[i]; sz[i] = sz[j]; sz[j] = t }
        }
        printf "%.0f\n", sz[1] * sz[2] * sz[3]
    }
    '
}

# space: O(N^2)
# time:  O(N^2 log N)
p1() {
    solve "$1" 1000
}

# space: O(N^2)
# time:  O(N^2 log N)
p2() {
    local data="$1"
    local n
    n=$(printf '%s\n' "$data" | wc -l)
    awk -F, '
    { x[NR] = $1; y[NR] = $2; z[NR] = $3 }
    END {
        n = NR
        for (i = 1; i <= n; i++) {
            for (j = i + 1; j <= n; j++) {
                dx = x[i] - x[j]; dy = y[i] - y[j]; dz = z[i] - z[j]
                printf "%.0f %d %d\n", (dx*dx + dy*dy + dz*dz), i, j
            }
        }
    }
    ' <<< "$data" | sort -n -k1,1 | awk -v n="$n" -v data="$data" '
    function find(x,    r, p) {
        r = x
        while (parent[r] != r) r = parent[r]
        while (x != r) { p = parent[x]; parent[x] = r; x = p }
        return r
    }
    BEGIN {
        # Read coordinates
        nl = split(data, lines, "\n")
        for (i = 1; i <= nl; i++) {
            split(lines[i], a, ",")
            xc[i] = a[1] + 0
        }
        for (i = 1; i <= n; i++) { parent[i] = i; size[i] = 1 }
        components = n
        last_i = 0; last_j = 0
    }
    {
        if (components == 1) next
        i = $2; j = $3
        pi = find(i); pj = find(j)
        if (pi != pj) {
            if (size[pi] < size[pj]) { t = pi; pi = pj; pj = t }
            parent[pj] = pi
            size[pi] += size[pj]
            components--
            last_i = i; last_j = j
        }
    }
    END {
        printf "%.0f\n", xc[last_i] * xc[last_j]
    }
    '
}

main() {
    local data
    data="$(cat input.txt)"
    echo "1: $(p1 "$data")"
    echo "2: $(p2 "$data")"
}

main
