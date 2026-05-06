#!/usr/bin/env bash
# https://adventofcode.com/2025/day/5
set -euo pipefail

# space: O(R)
# time:  O((R + Q) log R)
p1() {
    local data="$1"
    awk '
    BEGIN { phase = 0; nr = 0 }
    /^$/ { phase = 1; next }
    phase == 0 {
        split($0, p, "-")
        lo[++nr] = p[1] + 0
        hi[nr] = p[2] + 0
    }
    phase == 1 {
        ids[++nq] = $0 + 0
    }
    END {
        # Merge ranges: sort by lo, then merge overlapping/adjacent.
        # Build sorted index using insertion sort.
        for (i = 1; i <= nr; i++) ord[i] = i
        # bubble sort by lo (small N)
        for (i = 1; i <= nr; i++) {
            for (j = i + 1; j <= nr; j++) {
                if (lo[ord[i]] > lo[ord[j]]) { t = ord[i]; ord[i] = ord[j]; ord[j] = t }
            }
        }
        m = 0
        for (k = 1; k <= nr; k++) {
            i = ord[k]
            if (m > 0 && lo[i] <= mhi[m] + 1) {
                if (hi[i] > mhi[m]) mhi[m] = hi[i]
            } else {
                m++
                mlo[m] = lo[i]
                mhi[m] = hi[i]
            }
        }
        # For each query, binary search.
        count = 0
        for (q = 1; q <= nq; q++) {
            v = ids[q]
            l = 1; r = m; found = 0
            while (l <= r) {
                mid = int((l + r) / 2)
                if (mlo[mid] <= v && v <= mhi[mid]) { found = 1; break }
                if (v < mlo[mid]) r = mid - 1
                else l = mid + 1
            }
            if (found) count++
        }
        print count
    }
    ' <<< "$data"
}

# space: O(R)
# time:  O(R^2)
p2() {
    local data="$1"
    awk '
    BEGIN { phase = 0; nr = 0 }
    /^$/ { exit }
    {
        split($0, p, "-")
        lo[++nr] = p[1] + 0
        hi[nr] = p[2] + 0
    }
    END {
        for (i = 1; i <= nr; i++) ord[i] = i
        for (i = 1; i <= nr; i++) {
            for (j = i + 1; j <= nr; j++) {
                if (lo[ord[i]] > lo[ord[j]]) { t = ord[i]; ord[i] = ord[j]; ord[j] = t }
            }
        }
        m = 0
        for (k = 1; k <= nr; k++) {
            i = ord[k]
            if (m > 0 && lo[i] <= mhi[m] + 1) {
                if (hi[i] > mhi[m]) mhi[m] = hi[i]
            } else {
                m++
                mlo[m] = lo[i]
                mhi[m] = hi[i]
            }
        }
        total = 0
        for (k = 1; k <= m; k++) total += mhi[k] - mlo[k] + 1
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
