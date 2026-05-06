#!/usr/bin/env bash
# https://adventofcode.com/2025/day/2
set -euo pipefail

# space: O(1)
# time:  O(R * D) where R is number of ranges, D = max digit count
p1() {
    local data="$1"
    awk '
    function range_sum(lo, hi,    total, d, half, i, mult, n_min, n_max, n_lo, n_hi, count, sum_n) {
        total = 0
        for (d = 2; d <= 18; d += 2) {
            half = d / 2
            mult = 1
            for (i = 0; i < half; i++) mult *= 10
            n_min = (half == 1) ? 1 : mult / 10
            n_max = mult - 1
            mult = mult + 1
            n_lo = int((lo + mult - 1) / mult)
            n_hi = int(hi / mult)
            if (n_lo < n_min) n_lo = n_min
            if (n_hi > n_max) n_hi = n_max
            if (n_lo <= n_hi) {
                count = n_hi - n_lo + 1
                sum_n = (n_lo + n_hi) * count / 2
                total += sum_n * mult
            }
        }
        return total
    }
    {
        n = split($0, ranges, ",")
        total = 0
        for (i = 1; i <= n; i++) {
            split(ranges[i], parts, "-")
            total += range_sum(parts[1] + 0, parts[2] + 0)
        }
        printf "%.0f\n", total
    }
    ' <<< "$data"
}

# space: O(invalid IDs per range)
# time:  O(R * sum of N ranges)
p2() {
    local data="$1"
    awk '
    function range_sum(lo, hi,    total, d, u, k, i, j, base, mult, pw, n_min, n_max, n_lo, n_hi, n, val, seen) {
        delete seen
        total = 0
        for (d = 2; d <= 11; d++) {
            for (u = 1; u <= int(d/2); u++) {
                if (d % u != 0) continue
                k = d / u
                base = 1
                for (i = 0; i < u; i++) base *= 10
                mult = 0; pw = 1
                for (j = 0; j < k; j++) { mult += pw; pw *= base }
                n_min = (u == 1) ? 1 : base / 10
                n_max = base - 1
                n_lo = int((lo + mult - 1) / mult)
                n_hi = int(hi / mult)
                if (n_lo < n_min) n_lo = n_min
                if (n_hi > n_max) n_hi = n_max
                for (n = n_lo; n <= n_hi; n++) {
                    val = n * mult
                    if (!(val in seen)) {
                        seen[val] = 1
                        total += val
                    }
                }
            }
        }
        return total
    }
    {
        n = split($0, ranges, ",")
        total = 0
        for (i = 1; i <= n; i++) {
            split(ranges[i], parts, "-")
            total += range_sum(parts[1] + 0, parts[2] + 0)
        }
        printf "%.0f\n", total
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
