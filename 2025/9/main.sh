#!/usr/bin/env bash
# https://adventofcode.com/2025/day/9
set -euo pipefail

# space: O(N)
# time:  O(N^2)
p1() {
    local data="$1"
    awk -F, '
    { x[NR] = $1 + 0; y[NR] = $2 + 0; n = NR }
    END {
        best = 0
        for (i = 1; i <= n; i++) {
            for (j = i + 1; j <= n; j++) {
                dx = x[i] - x[j]; if (dx < 0) dx = -dx
                dy = y[i] - y[j]; if (dy < 0) dy = -dy
                a = (dx + 1) * (dy + 1)
                if (a > best) best = a
            }
        }
        print best
    }
    ' <<< "$data"
}

# space: O(N^2)
# time:  O(N^2)
p2() {
    local data="$1"
    awk -F, '
    { rx[NR] = $1 + 0; ry[NR] = $2 + 0; n = NR }
    END {
        # Collect distinct x and y
        for (i = 1; i <= n; i++) { xs[rx[i]] = 1; ys[ry[i]] = 1 }
        nx = 0
        for (x in xs) { nx++; X[nx] = x + 0 }
        for (i = 1; i <= nx; i++) for (j = i+1; j <= nx; j++) {
            if (X[i] > X[j]) { t = X[i]; X[i] = X[j]; X[j] = t }
        }
        for (i = 1; i <= nx; i++) xidx[X[i]] = i
        ny = 0
        for (y in ys) { ny++; Y[ny] = y + 0 }
        for (i = 1; i <= ny; i++) for (j = i+1; j <= ny; j++) {
            if (Y[i] > Y[j]) { t = Y[i]; Y[i] = Y[j]; Y[j] = t }
        }
        for (j = 1; j <= ny; j++) yidx[Y[j]] = j

        # Build vertical edges
        ne = 0
        for (i = 1; i <= n; i++) {
            nxt = (i % n) + 1
            if (rx[i] == rx[nxt]) {
                ne++
                ex[ne] = rx[i]
                if (ry[i] < ry[nxt]) { ey1[ne] = ry[i]; ey2[ne] = ry[nxt] }
                else { ey1[ne] = ry[nxt]; ey2[ne] = ry[i] }
            }
        }

        # For each y-strip, find inside cells
        for (j = 1; j < ny; j++) {
            ya = Y[j]; yb = Y[j+1]
            sk = 0
            for (e = 1; e <= ne; e++) {
                if (ey1[e] <= ya && ey2[e] >= yb) {
                    sk++; sxs[sk] = ex[e]
                }
            }
            for (a = 1; a <= sk; a++) for (b = a+1; b <= sk; b++) {
                if (sxs[a] > sxs[b]) { t = sxs[a]; sxs[a] = sxs[b]; sxs[b] = t }
            }
            for (k = 1; k < sk; k += 2) {
                x_lo = sxs[k]; x_hi = sxs[k+1]
                i_lo = xidx[x_lo]; i_hi = xidx[x_hi]
                for (ii = i_lo; ii < i_hi; ii++) inside[ii, j] = 1
            }
        }

        # 2D prefix sum on outside
        for (i = 1; i < nx; i++) {
            for (j = 1; j < ny; j++) {
                cur = (inside[i, j] ? 0 : 1)
                ps[i, j] = cur \
                    + (i > 1 ? ps[i-1, j] : 0) \
                    + (j > 1 ? ps[i, j-1] : 0) \
                    - (i > 1 && j > 1 ? ps[i-1, j-1] : 0)
            }
        }

        best = 0
        for (a = 1; a <= n; a++) {
            for (b = a + 1; b <= n; b++) {
                x1 = rx[a] < rx[b] ? rx[a] : rx[b]
                x2 = rx[a] > rx[b] ? rx[a] : rx[b]
                y1 = ry[a] < ry[b] ? ry[a] : ry[b]
                y2 = ry[a] > ry[b] ? ry[a] : ry[b]
                i1 = xidx[x1]; i2 = xidx[x2]
                j1 = yidx[y1]; j2 = yidx[y2]
                if (i1 == i2 || j1 == j2) continue
                i_lo = i1; i_hi = i2 - 1
                j_lo = j1; j_hi = j2 - 1
                cnt = ps[i_hi, j_hi] \
                    - (i_lo > 1 ? ps[i_lo-1, j_hi] : 0) \
                    - (j_lo > 1 ? ps[i_hi, j_lo-1] : 0) \
                    + (i_lo > 1 && j_lo > 1 ? ps[i_lo-1, j_lo-1] : 0)
                if (cnt == 0) {
                    area = (x2 - x1 + 1) * (y2 - y1 + 1)
                    if (area > best) best = area
                }
            }
        }
        printf "%.0f\n", best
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
