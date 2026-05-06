#!/usr/bin/env bash
# https://adventofcode.com/2025/day/6
set -euo pipefail

# space: O(W)
# time:  O(W * R)
p1() {
    local data="$1"
    awk '
    { rows[NR] = $0; nrows = NR }
    END {
        # Find max width
        W = 0
        for (i = 1; i <= nrows; i++) if (length(rows[i]) > W) W = length(rows[i])
        # Pad all rows to W
        for (i = 1; i <= nrows; i++) {
            while (length(rows[i]) < W) rows[i] = rows[i] " "
        }
        # Iterate columns, group non-separator cols into problems
        in_prob = 0
        prob_start = 0
        total = 0
        for (c = 1; c <= W + 1; c++) {
            is_sep = 1
            if (c <= W) {
                for (i = 1; i <= nrows; i++) {
                    if (substr(rows[i], c, 1) != " ") { is_sep = 0; break }
                }
            }
            if (is_sep) {
                if (in_prob) {
                    # Process problem from prob_start to c-1
                    # Get operator from last row
                    op = ""
                    for (k = prob_start; k <= c - 1; k++) {
                        ch = substr(rows[nrows], k, 1)
                        if (ch == "+" || ch == "*") { op = ch; break }
                    }
                    # Get numbers from rows 1..nrows-1
                    if (op == "+") result = 0; else result = 1
                    found = 0
                    for (i = 1; i < nrows; i++) {
                        s = substr(rows[i], prob_start, c - prob_start)
                        gsub(/ /, "", s)
                        if (s != "") {
                            n = s + 0
                            if (op == "+") result += n; else result *= n
                            found = 1
                        }
                    }
                    if (found) total += result
                    in_prob = 0
                }
            } else {
                if (!in_prob) { prob_start = c; in_prob = 1 }
            }
        }
        printf "%.0f\n", total
    }
    ' <<< "$data"
}

# space: O(W)
# time:  O(W * R)
p2() {
    local data="$1"
    awk '
    { rows[NR] = $0; nrows = NR }
    END {
        W = 0
        for (i = 1; i <= nrows; i++) if (length(rows[i]) > W) W = length(rows[i])
        for (i = 1; i <= nrows; i++) {
            while (length(rows[i]) < W) rows[i] = rows[i] " "
        }
        in_prob = 0
        prob_start = 0
        total = 0
        for (c = 1; c <= W + 1; c++) {
            is_sep = 1
            if (c <= W) {
                for (i = 1; i <= nrows; i++) {
                    if (substr(rows[i], c, 1) != " ") { is_sep = 0; break }
                }
            }
            if (is_sep) {
                if (in_prob) {
                    op = ""
                    for (k = prob_start; k <= c - 1; k++) {
                        ch = substr(rows[nrows], k, 1)
                        if (ch == "+" || ch == "*") { op = ch; break }
                    }
                    if (op == "+") result = 0; else result = 1
                    found = 0
                    # Each column within [prob_start, c-1] is one number.
                    for (k = prob_start; k <= c - 1; k++) {
                        s = ""
                        for (i = 1; i < nrows; i++) {
                            ch = substr(rows[i], k, 1)
                            if (ch != " ") s = s ch
                        }
                        if (s != "") {
                            n = s + 0
                            if (op == "+") result += n; else result *= n
                            found = 1
                        }
                    }
                    if (found) total += result
                    in_prob = 0
                }
            } else {
                if (!in_prob) { prob_start = c; in_prob = 1 }
            }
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
